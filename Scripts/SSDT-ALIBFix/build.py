#!/usr/bin/env python3
"""Deterministic ACPI 6.4 AML compiler & validator for SSDT-ALIBFix.aml (Rev 3)."""
import hashlib, os, struct

def pkg_len(payload_len):
    if payload_len + 1 <= 0x3F:
        return bytes([payload_len + 1])
    total = payload_len + 2
    if total <= 0xFFF:
        return bytes([0x40 | (total & 0x0F), (total >> 4) & 0xFF])
    raise ValueError(f"PkgLength too large: {payload_len}")

def aml_if(cond, body):
    inner = cond + body
    return b"\xA0" + pkg_len(len(inner)) + inner

def aml_method(name4, argc, serialized, body):
    flags = (argc & 7) | ((1 if serialized else 0) << 3)
    inner = name4.encode("ascii") + bytes([flags]) + body
    return b"\x14" + pkg_len(len(inner)) + inner

def aml_scope(path_bytes, body):
    inner = path_bytes + body
    return b"\x10" + pkg_len(len(inner)) + inner

def build_ssdt():
    # Path encodings matching Rev 2 byte-for-byte:
    #   \_SB_       -> 5c 5f 53 42 5f
    #   \_SB_.XLIB  -> 5c 2e 5f 53 42 5f 58 4c 49 42
    p_sb   = b"\x5C_SB_"
    p_xlib = b"\x5C\x2E_SB_XLIB"

    # If (Zero) { External (\_SB_.XLIB, MethodObj, 2) }
    ext_block = aml_if(b"\x00", b"\x15" + p_xlib + b"\x08\x02")

    # If (_OSI ("Darwin")) { If (LNotEqual (Arg0, 0x0C)) { Return (Zero) } }
    #   LNotEqual(a, b) = LNot(LEqual(a, b)) = 0x92 0x93 a b
    #   Arg0 = 0x68, BytePrefix 0x0C = 0x0A 0x0C
    not_eq_0c = b"\x92\x93\x68\x0A\x0C"
    if_not_0c = aml_if(not_eq_0c, b"\xA4\x00")
    if_darwin = aml_if(b"_OSI\x0DDarwin\x00", if_not_0c)

    # If (CondRefOf (\_SB_.XLIB, NullName)) { Return (\_SB_.XLIB (Arg0, Arg1)) }
    #   CondRefOf = 0x5B 0x12 <SuperName> 0x00
    #   Arg0 = 0x68, Arg1 = 0x69
    if_xlib = aml_if(b"\x5B\x12" + p_xlib + b"\x00", b"\xA4" + p_xlib + b"\x68\x69")

    # Return (Zero)
    ret_zero = b"\xA4\x00"

    m_alib = aml_method("ALIB", 2, False, if_darwin + if_xlib + ret_zero)
    scope_sb = aml_scope(p_sb, m_alib)
    aml_body = ext_block + scope_sb

    total_len = 36 + len(aml_body)
    hdr_wo_csum = struct.pack(
        "<4sIBB6s8sI4sI",
        b"SSDT",
        total_len,
        2,              # Revision 2
        0,              # Checksum placeholder
        b"NULMTH",      # OEMID (matches Rev 2)
        b"ALIBFIX ",    # OEMTableID (matches Rev 2)
        0x00000003,     # OEMRevision = Rev 3
        b"INTL",        # CreatorID
        0x20241212      # CreatorRevision
    )
    csum = (-sum(hdr_wo_csum + aml_body)) & 0xFF
    hdr = hdr_wo_csum[:9] + bytes([csum]) + hdr_wo_csum[10:]
    table = hdr + aml_body
    assert len(table) == total_len and (sum(table) & 0xFF) == 0
    return table

if __name__ == "__main__":
    out_dir = os.path.dirname(os.path.abspath(__file__))
    out_path = os.path.join(out_dir, "SSDT-ALIBFix.aml")
    data = build_ssdt()
    with open(out_path, "wb") as f:
        f.write(data)
    sha = hashlib.sha256(data).hexdigest()
    print(f"Built {out_path}: {len(data)} bytes, checksum_sum={sum(data)&0xFF}, SHA-256={sha}")
