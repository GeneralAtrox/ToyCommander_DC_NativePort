"""Make a fresh isolated VMFS card from Toy Commander VMI/VMS pairs.
Nearest existing: port/sdk/vmu_flash.c formats cards at runtime without a VMI importer.
"""
import argparse
from binascii import crc_hqx
from datetime import datetime
from pathlib import Path
from struct import pack_into, unpack_from

BLOCK = 512
FREE, END = 0xfffc, 0xfffa


def timestamp(t):
    values = (t.year // 100, t.year % 100, t.month, t.day, t.hour,
              t.minute, t.second, (t.weekday() + 1) % 7)
    return bytes(v // 10 * 16 + v % 10 for v in values)


def read_pair(vmi):
    meta = vmi.read_bytes()
    if len(meta) != 108:
        raise ValueError(f"{vmi}: expected 108-byte VMI")
    name = meta[88:100]
    mode, _, size = unpack_from("<HHI", meta, 100)
    t = datetime(*unpack_from("<H5B", meta, 68))
    expected = vmi.with_suffix(".VMS")
    file = next((p for p in vmi.parent.iterdir() if p.name.lower() == expected.name.lower()), None)
    if file is None:
        raise ValueError(f"{vmi}: missing {expected.name}")
    data = bytearray(file.read_bytes())
    system = name == b"TOY_COMM.___"
    if (not name.startswith(b"TOY_COMM.") or not all(33 <= c <= 126 for c in name)
            or mode & ~1 or size != len(data) or size != (4096 if system else 1024)):
        raise ValueError(f"{vmi}: invalid name, mode or size")
    icons, _, eye, crc, length = unpack_from("<4HI", data, 64)
    # These two retail save types each have one icon. Only the system file has an eyecatch.
    if (icons, eye, length) != ((1, 3, 1408) if system else (1, 0, 384)):
        raise ValueError(f"{file}: invalid VMS layout")
    # Internet exports can clear the VMS checksum. Restore only that field on the copy.
    pack_into("<H", data, 70, 0)
    actual = crc_hqx(data, 0)
    if crc not in (0, actual):
        raise ValueError(f"{file}: incorrect CRC")
    pack_into("<H", data, 70, actual)
    return name, timestamp(t), 0xff if mode & 1 else 0, data


def pack(files):
    card = bytearray(256 * BLOCK)
    root = 255 * BLOCK
    card[root:root+16] = b"\x55" * 16
    card[root+48:root+56] = timestamp(datetime(2000, 1, 1))
    pack_into("<12H", card, root+64, 255, 0, 255, 254, 1, 253, 13, 0, 200, 31, 0, 128)
    fat = [FREE] * 256
    fat[254:] = [END, END]
    fat[241:254] = [END, *range(241, 253)]
    names = set()
    top = 200
    for i, path in enumerate(files):
        name, time, copy, data = read_pair(path)
        blocks = len(data) // BLOCK
        if name in names or blocks > top:
            raise ValueError(f"{path}: duplicate filename or card full")
        names.add(name)
        entry = (253 - i // 16) * BLOCK + (i % 16) * 32
        pack_into("<BBH12s8sH", card, entry, 0x33, copy, top-1, name, time, blocks)
        for k in range(blocks):
            top -= 1
            fat[top] = END if k == blocks - 1 else top - 1
            card[top*BLOCK:(top+1)*BLOCK] = data[k*BLOCK:(k+1)*BLOCK]
    pack_into("<256H", card, 254 * BLOCK, *fat)
    return card


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("inputs", type=Path, nargs="+")
    args = parser.parse_args()
    try:
        image = pack(args.inputs)
        with args.output.open("xb") as out:
            out.write(image)
    except (OSError, ValueError) as error:
        parser.error(str(error))
