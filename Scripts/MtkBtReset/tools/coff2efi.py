#!/usr/bin/env python3
"""
coff2efi.py — Minimal, strict x86_64 COFF (.obj) to UEFI PE32+ (.efi) Boot Service Driver linker.

Designed for freestanding single-translation-unit UEFI drivers compiled with:
  clang -target x86_64-unknown-windows -ffreestanding -fno-stack-protector \
        -mno-red-zone -mno-stack-arg-probe -fno-asynchronous-unwind-tables -O2 -c

Produces a standard PE32+ EFI Boot Service Driver (Subsystem=11, Machine=0x8664,
SectionAlignment=0x1000, FileAlignment=0x1000) with full .reloc base relocations
and verified PE checksum. Fails hard on any undefined symbol or unsupported relocation.
"""

import struct
import sys

IMAGE_FILE_MACHINE_AMD64 = 0x8664

# Section characteristics
IMAGE_SCN_CNT_CODE               = 0x00000020
IMAGE_SCN_CNT_INITIALIZED_DATA   = 0x00000040
IMAGE_SCN_CNT_UNINITIALIZED_DATA = 0x00000080
IMAGE_SCN_LNK_REMOVE             = 0x00000800
IMAGE_SCN_MEM_DISCARDABLE        = 0x02000000
IMAGE_SCN_MEM_EXECUTE            = 0x20000000
IMAGE_SCN_MEM_READ               = 0x40000000
IMAGE_SCN_MEM_WRITE              = 0x80000000

# AMD64 COFF relocations
IMAGE_REL_AMD64_ABSOLUTE = 0x0000
IMAGE_REL_AMD64_ADDR64   = 0x0001
IMAGE_REL_AMD64_ADDR32NB = 0x0003
IMAGE_REL_AMD64_REL32    = 0x0004
IMAGE_REL_AMD64_REL32_1  = 0x0005
IMAGE_REL_AMD64_REL32_2  = 0x0006
IMAGE_REL_AMD64_REL32_3  = 0x0007
IMAGE_REL_AMD64_REL32_4  = 0x0008
IMAGE_REL_AMD64_REL32_5  = 0x0009

IMAGE_REL_BASED_DIR64    = 10

SECTION_ALIGN = 0x1000
FILE_ALIGN    = 0x1000


def align_up(val, align):
    return (val + align - 1) & ~(align - 1)


def read_coff_name(raw8, strtab):
    if raw8[:4] == b"\x00\x00\x00\x00":
        off = struct.unpack_from("<I", raw8, 4)[0]
        end = strtab.index(b"\x00", off)
        return strtab[off:end].decode("ascii", "replace")
    return raw8.rstrip(b"\x00").decode("ascii", "replace")


def pe_checksum(data: bytes, checksum_offset: int) -> int:
    # Standard Microsoft PE checksum (16-bit carry-folded sum + len)
    buf = bytearray(data)
    struct.pack_into("<I", buf, checksum_offset, 0)
    if len(buf) & 1:
        buf.append(0)
    acc = 0
    for i in range(0, len(buf), 2):
        acc += buf[i] | (buf[i + 1] << 8)
        acc = (acc & 0xFFFF) + (acc >> 16)
    acc = (acc & 0xFFFF) + (acc >> 16)
    return (acc + len(data)) & 0xFFFFFFFF


def link_coff_to_efi(obj_path: str, out_path: str, entry_symbol: str = "EfiMain", subsystem: int = 11):
    raw = open(obj_path, "rb").read()
    mach, nsec, ts, sym_off, nsym, opt_sz, chars = struct.unpack_from("<HHIIIHH", raw, 0)
    if mach != IMAGE_FILE_MACHINE_AMD64:
        raise RuntimeError(f"Unsupported COFF machine: 0x{mach:x}")
    if opt_sz != 0:
        raise RuntimeError(f"Unexpected COFF optional header size: {opt_sz}")

    strtab_off = sym_off + nsym * 18
    strtab_sz = struct.unpack_from("<I", raw, strtab_off)[0]
    strtab = raw[strtab_off:strtab_off + strtab_sz]

    # Parse input sections (1-based index in COFF)
    in_secs = []
    sec_hdr_off = 20
    for i in range(nsec):
        name8, vsz, vaddr, rsz, rptr, relptr, lnptr, nrel, nln, flags = struct.unpack_from(
            "<8sIIIIIIHHI", raw, sec_hdr_off + i * 40
        )
        name = read_coff_name(name8, strtab)
        data = bytearray(raw[rptr:rptr + rsz]) if (rptr and rsz) else bytearray(rsz)
        rels = []
        if nrel:
            # Handle extended reloc count if needed
            for j in range(nrel):
                rv, symidx, rtype = struct.unpack_from("<IIH", raw, relptr + j * 10)
                rels.append((rv, symidx, rtype))
        in_secs.append({
            "index": i + 1,
            "name": name,
            "size": rsz,
            "data": data,
            "rels": rels,
            "flags": flags,
        })

    # Parse COFF symbol table
    syms = {}
    i = 0
    while i < nsym:
        off = sym_off + i * 18
        name8 = raw[off:off + 8]
        val, secnum, stype, sclass, naux = struct.unpack_from("<IhHBB", raw, off + 8)
        name = read_coff_name(name8, strtab)
        syms[i] = {
            "idx": i,
            "name": name,
            "value": val,
            "secnum": secnum,
            "type": stype,
            "sclass": sclass,
        }
        i += 1 + naux

    # Classify input sections into output buckets: .text, .rdata, .data (includes .bss)
    buckets = {
        ".text":  {"flags": IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ, "items": []},
        ".rdata": {"flags": IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_READ, "items": []},
        ".data":  {"flags": IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_READ | IMAGE_SCN_MEM_WRITE, "items": []},
    }
    drop_prefixes = (".drectve", ".pdata", ".xdata", ".debug", ".llvm_addrsig", ".comment", ".note")

    for s in in_secs:
        name = s["name"]
        flags = s["flags"]
        if (flags & (IMAGE_SCN_LNK_REMOVE | IMAGE_SCN_MEM_DISCARDABLE)) or name.startswith(drop_prefixes):
            continue
        if flags & IMAGE_SCN_CNT_CODE or name.startswith(".text"):
            buckets[".text"]["items"].append(s)
        elif (flags & IMAGE_SCN_MEM_WRITE) or (flags & IMAGE_SCN_CNT_UNINITIALIZED_DATA) or name.startswith((".data", ".bss")):
            buckets[".data"]["items"].append(s)
        else:
            buckets[".rdata"]["items"].append(s)

    # Layout output sections at page-aligned RVAs
    cur_rva = SECTION_ALIGN
    out_secs = []
    sec_map = {}  # COFF 1-based secnum -> (out_sec_rva, offset_in_out_sec)

    for bname in (".text", ".rdata", ".data"):
        items = buckets[bname]["items"]
        if not items:
            continue
        blob = bytearray()
        for s in items:
            # Align each sub-section to 16 bytes
            pad = align_up(len(blob), 16) - len(blob)
            if pad:
                blob.extend(b"\x00" * pad)
            sec_map[s["index"]] = (cur_rva, len(blob))
            if s["flags"] & IMAGE_SCN_CNT_UNINITIALIZED_DATA:
                blob.extend(b"\x00" * s["size"])
            else:
                blob.extend(s["data"])
        vsize = len(blob)
        rsize = align_up(max(vsize, 1), FILE_ALIGN)
        out_secs.append({
            "name": bname,
            "rva": cur_rva,
            "vsize": vsize,
            "rsize": rsize,
            "data": blob,
            "flags": buckets[bname]["flags"],
        })
        cur_rva = align_up(cur_rva + max(vsize, 1), SECTION_ALIGN)

    # Resolve symbol RVAs
    def resolve_sym_rva(sym):
        secnum = sym["secnum"]
        if secnum <= 0:
            raise RuntimeError(f"Undefined or absolute external symbol: '{sym['name']}' (secnum={secnum}, sclass={sym['sclass']})")
        if secnum not in sec_map:
            raise RuntimeError(f"Symbol '{sym['name']}' references dropped section #{secnum}")
        base_rva, sub_off = sec_map[secnum]
        return base_rva + sub_off + sym["value"]

    # Locate entry point
    entry_rva = None
    for sym in syms.values():
        if sym["name"] == entry_symbol and sym["secnum"] > 0:
            entry_rva = resolve_sym_rva(sym)
            break
    if entry_rva is None:
        raise RuntimeError(f"Entry symbol '{entry_symbol}' not found in {obj_path}")

    # Apply COFF relocations and collect PE base relocations (DIR64)
    out_sec_by_rva = {os_sec["rva"]: os_sec for os_sec in out_secs}
    base_relocs = []

    for s in in_secs:
        if s["index"] not in sec_map:
            continue
        base_rva, sub_off = sec_map[s["index"]]
        os_sec = out_sec_by_rva[base_rva]
        buf = os_sec["data"]
        for rel_off, symidx, rtype in s["rels"]:
            if rtype == IMAGE_REL_AMD64_ABSOLUTE:
                continue
            sym = syms[symidx]
            target_rva = resolve_sym_rva(sym)
            patch_off = sub_off + rel_off
            patch_rva = base_rva + patch_off

            if rtype == IMAGE_REL_AMD64_ADDR64:
                addend = struct.unpack_from("<q", buf, patch_off)[0]
                struct.pack_into("<Q", buf, patch_off, (target_rva + addend) & 0xFFFFFFFFFFFFFFFF)
                base_relocs.append(patch_rva)
            elif rtype == IMAGE_REL_AMD64_ADDR32NB:
                addend = struct.unpack_from("<i", buf, patch_off)[0]
                struct.pack_into("<I", buf, patch_off, (target_rva + addend) & 0xFFFFFFFF)
            elif IMAGE_REL_AMD64_REL32 <= rtype <= IMAGE_REL_AMD64_REL32_5:
                extra = rtype - IMAGE_REL_AMD64_REL32
                addend = struct.unpack_from("<i", buf, patch_off)[0]
                disp = target_rva + addend - (patch_rva + 4 + extra)
                if not (-0x80000000 <= disp <= 0x7FFFFFFF):
                    raise RuntimeError(f"REL32 overflow for {sym['name']}: {disp}")
                struct.pack_into("<i", buf, patch_off, disp)
            else:
                raise RuntimeError(f"Unsupported AMD64 relocation type {rtype} at {s['name']}+0x{rel_off:x} -> {sym['name']}")

    # Build .reloc section (always emit at least a valid empty/minimal block so UEFI relocator is happy)
    reloc_blob = bytearray()
    if base_relocs:
        pages = {}
        for rva in sorted(set(base_relocs)):
            page = rva & ~0xFFF
            pages.setdefault(page, []).append(rva & 0xFFF)
        for page in sorted(pages.keys()):
            entries = [(IMAGE_REL_BASED_DIR64 << 12) | off for off in pages[page]]
            if len(entries) & 1:
                entries.append(0)  # pad to 32-bit boundary
            blk_sz = 8 + len(entries) * 2
            reloc_blob.extend(struct.pack("<II", page, blk_sz))
            for e in entries:
                reloc_blob.extend(struct.pack("<H", e))
    else:
        # Minimal valid 12-byte dummy block (1 ABSOLUTE entry)
        reloc_blob.extend(struct.pack("<IIHH", SECTION_ALIGN, 12, 0, 0))

    reloc_rva = cur_rva
    reloc_vsize = len(reloc_blob)
    reloc_rsize = align_up(reloc_vsize, FILE_ALIGN)
    out_secs.append({
        "name": ".reloc",
        "rva": reloc_rva,
        "vsize": reloc_vsize,
        "rsize": reloc_rsize,
        "data": reloc_blob,
        "flags": IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_DISCARDABLE | IMAGE_SCN_MEM_READ,
    })
    size_of_image = align_up(reloc_rva + reloc_vsize, SECTION_ALIGN)

    # Assemble PE32+ headers
    dos_stub = bytearray(0x80)
    dos_stub[0:2] = b"MZ"
    struct.pack_into("<I", dos_stub, 0x3C, 0x80)  # e_lfanew = 0x80

    size_of_code = sum(s["rsize"] for s in out_secs if s["flags"] & IMAGE_SCN_CNT_CODE)
    size_of_init = sum(s["rsize"] for s in out_secs if s["flags"] & IMAGE_SCN_CNT_INITIALIZED_DATA)
    base_of_code = out_secs[0]["rva"]

    opt_hdr = bytearray(240)
    struct.pack_into("<H", opt_hdr, 0, 0x020B)         # Magic: PE32+
    struct.pack_into("<BB", opt_hdr, 2, 14, 0)         # Linker version
    struct.pack_into("<I", opt_hdr, 4, size_of_code)
    struct.pack_into("<I", opt_hdr, 8, size_of_init)
    struct.pack_into("<I", opt_hdr, 12, 0)             # SizeOfUninitializedData
    struct.pack_into("<I", opt_hdr, 16, entry_rva)
    struct.pack_into("<I", opt_hdr, 20, base_of_code)
    struct.pack_into("<Q", opt_hdr, 24, 0)             # ImageBase = 0 (like EDK2 GenFw)
    struct.pack_into("<I", opt_hdr, 32, SECTION_ALIGN)
    struct.pack_into("<I", opt_hdr, 36, FILE_ALIGN)
    struct.pack_into("<I", opt_hdr, 56, size_of_image)
    struct.pack_into("<I", opt_hdr, 60, FILE_ALIGN)    # SizeOfHeaders
    struct.pack_into("<H", opt_hdr, 68, subsystem)     # 11 = EFI_BOOT_SERVICE_DRIVER
    struct.pack_into("<H", opt_hdr, 70, 0x0000)        # DllCharacteristics
    struct.pack_into("<I", opt_hdr, 108, 16)           # NumberOfRvaAndSizes
    # DataDirectory[5] = Base Relocation Table (offset 112 + 5*8 = 152)
    struct.pack_into("<II", opt_hdr, 112 + 5 * 8, reloc_rva, reloc_vsize)

    # COFF file header (Characteristics = 0x002E matching OpenCore ResetNvramEntry.efi)
    coff_hdr = struct.pack(
        "<4sHHIIIHH",
        b"PE\x00\x00",
        IMAGE_FILE_MACHINE_AMD64,
        len(out_secs),
        0,
        0,
        0,
        len(opt_hdr),
        0x002E,
    )

    sec_hdrs = bytearray()
    cur_file_off = FILE_ALIGN
    for s in out_secs:
        name_b = s["name"].encode("ascii")[:8].ljust(8, b"\x00")
        sec_hdrs.extend(struct.pack(
            "<8sIIIIIIHHI",
            name_b,
            s["vsize"],
            s["rva"],
            s["rsize"],
            cur_file_off,
            0, 0, 0, 0,
            s["flags"],
        ))
        s["file_off"] = cur_file_off
        cur_file_off += s["rsize"]

    hdr_total = dos_stub + coff_hdr + opt_hdr + sec_hdrs
    if len(hdr_total) > FILE_ALIGN:
        raise RuntimeError(f"PE headers exceed {FILE_ALIGN} bytes")

    image = bytearray(hdr_total.ljust(FILE_ALIGN, b"\x00"))
    for s in out_secs:
        assert len(image) == s["file_off"]
        image.extend(s["data"].ljust(s["rsize"], b"\x00"))

    checksum_off = 0x80 + 24 + 64
    csum = pe_checksum(image, checksum_off)
    struct.pack_into("<I", image, checksum_off, csum)

    with open(out_path, "wb") as f:
        f.write(image)

    # Self-verify emitted PE32+
    verify_pe(out_path)
    print(f"OK: {out_path} ({len(image)} bytes, entry=0x{entry_rva:x}, relocs={len(base_relocs)}, csum=0x{csum:08x})")
    for s in out_secs:
        print(f"  {s['name']:8s} va=0x{s['rva']:04x} vsz=0x{s['vsize']:04x} raw=0x{s['file_off']:04x} rsz=0x{s['rsize']:04x} flags=0x{s['flags']:08x}")


def verify_pe(path: str):
    b = open(path, "rb").read()
    assert b[:2] == b"MZ", "Missing MZ"
    pe_off = struct.unpack_from("<I", b, 0x3C)[0]
    sig, mach, nsec, _, _, _, optsz, chars = struct.unpack_from("<4sHHIIIHH", b, pe_off)
    assert sig == b"PE\x00\x00", "Missing PE signature"
    assert mach == IMAGE_FILE_MACHINE_AMD64, "Wrong machine"
    magic = struct.unpack_from("<H", b, pe_off + 24)[0]
    assert magic == 0x020B, "Not PE32+"
    subsys = struct.unpack_from("<H", b, pe_off + 24 + 68)[0]
    assert subsys == 11, f"Unexpected subsystem {subsys}"
    stored_csum = struct.unpack_from("<I", b, pe_off + 24 + 64)[0]
    calc_csum = pe_checksum(b, pe_off + 24 + 64)
    assert stored_csum == calc_csum, f"Checksum mismatch {stored_csum:#x} != {calc_csum:#x}"


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print(f"Usage: {sys.argv[0]} <input.obj> <output.efi> [EntrySymbol]")
        sys.exit(2)
    entry = sys.argv[3] if len(sys.argv) > 3 else "EfiMain"
    link_coff_to_efi(sys.argv[1], sys.argv[2], entry)
