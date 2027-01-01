#!/usr/bin/env python3
"""Deterministic ACPI 6.4 AML compiler & validator for SSDT-TPDD-Fix.aml."""
import hashlib, os, struct, sys

def pkg_len(payload_len):
    """Encode ACPI AML PkgLength (includes the PkgLength encoding bytes themselves)."""
    # 1 byte: max total = 63 (0x3F) -> payload <= 62
    if payload_len + 1 <= 0x3F:
        return bytes([payload_len + 1])
    # 2 bytes: max total = 0xFFF (4095) -> payload <= 4093
    total = payload_len + 2
    if total <= 0xFFF:
        return bytes([0x40 | (total & 0x0F), (total >> 4) & 0xFF])
    # 3 bytes: max total = 0xFFFFF
    total = payload_len + 3
    if total <= 0xFFFFF:
        return bytes([0x80 | (total & 0x0F), (total >> 4) & 0xFF, (total >> 12) & 0xFF])
    raise ValueError(f"PkgLength too large: {payload_len}")

def name_seg(s):
    assert len(s) == 4 and all(c.isupper() or c.isdigit() or c == '_' for c in s), f"Bad NameSeg: {s}"
    return s.encode("ascii")

def name_path(path):
    """Encode ACPI NameString (e.g. '\\TPTY', '\\_SB_.I2CA', '\\_SB_.I2CA.RSET', 'RSTD')."""
    out = bytearray()
    while path.startswith("\\"):
        out.append(0x5C)
        path = path[1:]
    while path.startswith("^"):
        out.append(0x5E)
        path = path[1:]
    segs = [p.ljust(4, "_") for p in path.split(".")]
    if len(segs) == 1:
        out += name_seg(segs[0])
    elif len(segs) == 2:
        out.append(0x2E)
        out += name_seg(segs[0]) + name_seg(segs[1])
    else:
        out.append(0x2F)
        out.append(len(segs))
        for s in segs:
            out += name_seg(s)
    return bytes(out)

def aml_int(val):
    if val == 0: return b"\x00"
    if val == 1: return b"\x01"
    if val <= 0xFF: return bytes([0x0A, val])
    if val <= 0xFFFF: return b"\x0B" + struct.pack("<H", val)
    return b"\x0C" + struct.pack("<I", val)

def aml_str(s):
    return b"\x0D" + s.encode("ascii") + b"\x00"

def aml_buf(raw):
    body = aml_int(len(raw)) + raw
    return b"\x11" + pkg_len(len(body)) + body

def aml_name(nm, val_bytes):
    return b"\x08" + name_path(nm) + val_bytes

def aml_if(cond_bytes, body_bytes):
    inner = cond_bytes + body_bytes
    return b"\xA0" + pkg_len(len(inner)) + inner

def aml_return(expr_bytes):
    return b"\xA4" + expr_bytes

def aml_eq(a, b):
    return b"\x93" + a + b

def aml_store(src, dst):
    return b"\x70" + src + dst

def aml_cond_ref_of(target_name):
    # ExtOp 0x5B 0x12 <SuperName> <NullName(0x00)>
    return b"\x5B\x12" + name_path(target_name) + b"\x00"

def aml_external(path, obj_type, arg_cnt=0):
    return b"\x15" + name_path(path) + bytes([obj_type, arg_cnt])

def aml_method(nm, argc, serialized, body_bytes):
    flags = (argc & 7) | ((1 if serialized else 0) << 3)
    inner = name_path(nm) + bytes([flags]) + body_bytes
    return b"\x14" + pkg_len(len(inner)) + inner

def aml_device(nm, body_bytes):
    inner = name_path(nm) + body_bytes
    return b"\x5B\x82" + pkg_len(len(inner)) + inner

def aml_scope(path, body_bytes):
    inner = name_path(path) + body_bytes
    return b"\x10" + pkg_len(len(inner)) + inner

def build_ssdt():
    # 1. Standard ACPICA If (Zero) { External (...) } header block
    ext_block = aml_if(
        b"\x00",
        aml_external("\\TPTY", 0x05, 0x00) +           # FieldUnitObj
        aml_external("\\_SB_.I2CA", 0x06, 0x00) +      # DeviceObj
        aml_external("\\_SB_.I2CA.RSET", 0x08, 0x00) + # MethodObj, 0 args
        aml_external("\\_SB_.I2CA._PS0", 0x08, 0x00)   # MethodObj, 0 args
    )

    # 2. Method (_STA, 0, NotSerialized)
    sta_reset_block = aml_if(
        aml_eq(name_path("RSTD"), aml_int(0)),
        aml_store(aml_int(1), name_path("RSTD")) +
        aml_if(aml_cond_ref_of("\\_SB_.I2CA.RSET"), name_path("\\_SB_.I2CA.RSET")) +
        aml_if(aml_cond_ref_of("\\_SB_.I2CA._PS0"), name_path("\\_SB_.I2CA._PS0"))
    )
    sta_tpty_block = aml_if(
        aml_eq(name_path("\\TPTY"), aml_int(0)),
        sta_reset_block + aml_return(aml_int(0x0F))
    )
    sta_darwin_block = aml_if(
        name_path("_OSI") + aml_str("Darwin"),
        sta_tpty_block
    )
    m_sta = aml_method("_STA", 0, False, sta_darwin_block + aml_return(aml_int(0)))

    # 3. Method (_CRS, 0, NotSerialized) — byte-exact OEM SYNA2BA6 descriptors from DSDT.aml
    #    SBFS (I2cSerialBusV2 @ 0x2C, 400kHz, \_SB.I2CA) without EndTag + SBFI (GpioInt Pin 0x12, \_SB.GPIO) with EndTag
    sbfs_no_end = bytes.fromhex("8e1900010001020000010600801a06002c005c5f53422e4932434100")
    sbfi_with_end = bytes.fromhex("8c2000010001001200010000000017000019002300000012005c5f53422e4750494f007900")
    crs_raw = sbfs_no_end + sbfi_with_end
    assert len(crs_raw) == 0x41, f"Unexpected CRS length: {len(crs_raw)}"
    m_crs = aml_method("_CRS", 0, False, aml_return(aml_buf(crs_raw)))

    # 4. Method (_DSM, 4, Serialized) — byte-exact HID-over-I2C UUID + reg 0x20 for SYNA2BA6
    #    Arg0=0x68, Arg1=0x69, Arg2=0x6A
    hid_uuid = bytes.fromhex("f7f6df3c67425545ad05b30a3d8938de")
    dsm_body = (
        aml_if(
            aml_eq(b"\x68", aml_buf(hid_uuid)),
            aml_if(
                aml_eq(b"\x6A", aml_int(0)),
                aml_if(
                    aml_eq(b"\x69", aml_int(1)),
                    aml_return(aml_buf(b"\x03"))
                )
            ) +
            aml_if(
                aml_eq(b"\x6A", aml_int(1)),
                aml_return(aml_int(0x20))
            )
        ) +
        aml_return(aml_buf(b"\x00"))
    )
    m_dsm = aml_method("_DSM", 4, True, dsm_body)

    # 5. Device (TPDF) inside Scope (\_SB.I2CA)
    dev_tpdf = aml_device(
        "TPDF",
        aml_name("_HID", aml_str("SYNA2BA6")) +
        aml_name("_CID", aml_str("PNP0C50")) +
        aml_name("_SUB", aml_str("SYNA0001")) +
        aml_name("RSTD", aml_int(0)) +
        m_sta + m_crs + m_dsm
    )
    scope_i2ca = aml_scope("\\_SB_.I2CA", dev_tpdf)

    aml_body = ext_block + scope_i2ca
    total_len = 36 + len(aml_body)

    # ACPI DESCRIPTION_HEADER (36 bytes)
    hdr_wo_csum = struct.pack(
        "<4sIBB6s8sI4sI",
        b"SSDT",
        total_len,
        2,              # Revision 2
        0,              # Checksum placeholder
        b"ZPSS  ",      # OEMID (6B)
        b"TPDDFIX ",    # OEMTableID (8B)
        0x00001000,     # OEMRevision
        b"INTL",        # CreatorID
        0x20241212      # CreatorRevision
    )
    csum = (-sum(hdr_wo_csum + aml_body)) & 0xFF
    hdr = hdr_wo_csum[:9] + bytes([csum]) + hdr_wo_csum[10:]
    table = hdr + aml_body
    assert len(table) == total_len
    assert (sum(table) & 0xFF) == 0
    return table

if __name__ == "__main__":
    out_dir = os.path.dirname(os.path.abspath(__file__))
    out_path = os.path.join(out_dir, "SSDT-TPDD-Fix.aml")
    data = build_ssdt()
    with open(out_path, "wb") as f:
        f.write(data)
    sha = hashlib.sha256(data).hexdigest()
    print(f"Built {out_path}: {len(data)} bytes, checksum_sum={sum(data)&0xFF}, SHA-256={sha}")
