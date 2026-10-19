"""A copy of a memory card image with every single-player level of Toy Commander open, for test runs:

    python tools/unlock_save.py [--bosses-done] SOURCE_IMAGE DEST_IMAGE

SOURCE_IMAGE is a card the game saved on (vmu_save_A1.bin: the port's card file and the emulator's are the same
format, sdk/bu_vmu.c). It is only read; DEST_IMAGE must not exist yet. In each progress file ("TOY_COMM." + the
player's name, decomp/readable/include/sys/s22_save.h ProgressSave):
- progress[0..6] (g_progressFlags, groups 1..7): levels 1..7 open (2 bits each, LEVEL_STATE_OPEN, s22.h);
- progress[7] (group 8): levels 1 and 2 open, the only ones Progress_GetLevelState lets group 8 have;
- progress_mask (g_progressMask): bits 0..7 (the house map's eight houses) and 0x100 (its ninth entry, the one
  Cheat_SetProgressBits opens).
With --bosses-done, level 7 (the boss) of groups 1..7 is also DONE (one at PAR stays so): the Cellar's
aire08Boss gives the player the vehicles of the bosses beaten (Progress_IsBonusLevelDone), and fails at once with
none.
Levels already done keep their state. The VMS header's CRC is set again when the file had one (the game leaves 0).
"""
import pathlib
import struct
import sys

BLOCK = 512
ROOT_BLOCK = 255
FAT_END = 0xfffa
DIR_ENTRY = 32
DIR_TYPE_DATA = 0x33
NAME_PREFIX = b"TOY_COMM."
SETTINGS_NAME = b"TOY_COMM.___"

VMS_HEADER = 0x80                 # then icon_count bitmaps of ICON_BYTES
ICON_BYTES = 0x200
PROGRESS_SIZE = 0x180
PROGRESS_FLAGS = 0xcc             # u16 progress[8]
PROGRESS_MASK = 0xdc
PROGRESS_VERSION = 0xe3
SAVE_PROGRESS_VERSION = 1

STATE_BITS = 2
STATE_MASK = 3
STATE_OPEN = 1
STATE_DONE = 2
BOSS_LEVEL = 7                    # LEVEL_BONUS_NUMBER
GROUP_LEVELS = 7
GROUP8_LEVELS = 2
MASK_ALL = 0x1ff


def vms_crc(data):
    n = 0
    for c in data:
        n ^= c << 8
        for _ in range(8):
            n = ((n << 1) ^ 0x1021) if n & 0x8000 else n << 1
    return n & 0xffff


def open_levels(word, count):
    """Every level 1..count at least open; a done one keeps its state."""
    for i in range(count):
        shift = STATE_BITS * i
        if (word >> shift) & STATE_MASK == 0:
            word |= STATE_OPEN << shift
    return word


def chain(image, fat, first):
    blocks = []
    b = first
    while b != FAT_END:
        if b >= len(fat) or b in blocks:
            raise SystemExit(f"broken block chain from {first}")
        blocks.append(b)
        b = fat[b]
    return blocks


def boss_done(word):
    """Level 7 at least DONE."""
    shift = STATE_BITS * (BOSS_LEVEL - 1)
    if (word >> shift) & STATE_MASK < STATE_DONE:
        word = word & ~(STATE_MASK << shift) | STATE_DONE << shift
    return word


def unlock_file(image, blocks, bosses):
    data = bytearray(b"".join(image[b * BLOCK:(b + 1) * BLOCK] for b in blocks))
    icons, _, eyecatch, crc, size = struct.unpack_from("<HHHHI", data, 0x40)
    if eyecatch != 0 or size != PROGRESS_SIZE:
        raise SystemExit(f"not a progress file: eyecatch {eyecatch}, size {size}")
    at = VMS_HEADER + icons * ICON_BYTES
    if data[at + PROGRESS_VERSION] != SAVE_PROGRESS_VERSION:
        raise SystemExit(f"progress version {data[at + PROGRESS_VERSION]}, expected {SAVE_PROGRESS_VERSION}")
    flags = list(struct.unpack_from("<8H", data, at + PROGRESS_FLAGS))
    before = list(flags)
    for g in range(7):
        flags[g] = open_levels(flags[g], GROUP_LEVELS)
        if bosses:
            flags[g] = boss_done(flags[g])
    flags[7] = open_levels(flags[7], GROUP8_LEVELS)
    struct.pack_into("<8H", data, at + PROGRESS_FLAGS, *flags)
    mask = struct.unpack_from("<H", data, at + PROGRESS_MASK)[0]
    struct.pack_into("<H", data, at + PROGRESS_MASK, mask | MASK_ALL)
    if crc:
        struct.pack_into("<H", data, 0x46, 0)
        struct.pack_into("<H", data, 0x46, vms_crc(data[:at + size]))
    for i, b in enumerate(blocks):
        image[b * BLOCK:(b + 1) * BLOCK] = data[i * BLOCK:(i + 1) * BLOCK]
    print(f"  progress {' '.join(f'{w:04x}' for w in before)} -> {' '.join(f'{w:04x}' for w in flags)}; "
          f"mask {mask:04x} -> {mask | MASK_ALL:04x}")


def main(argv):
    bosses = "--bosses-done" in argv
    argv = [a for a in argv if a != "--bosses-done"]
    if len(argv) != 2:
        raise SystemExit(__doc__)
    src, dest = pathlib.Path(argv[0]), pathlib.Path(argv[1])
    if dest.exists():
        raise SystemExit(f"{dest} exists; this tool never overwrites a card")
    image = bytearray(src.read_bytes())
    if len(image) != 256 * BLOCK:
        raise SystemExit(f"{src}: {len(image)} bytes, not a 128 KB card image")
    fat_block, _, dir_block, dir_count = struct.unpack_from("<HHHH", image, ROOT_BLOCK * BLOCK + 0x46)
    fat = struct.unpack_from("<256H", image, fat_block * BLOCK)
    done = 0
    for b in range(dir_block, dir_block - dir_count, -1):
        for e in range(BLOCK // DIR_ENTRY):
            entry = image[b * BLOCK + e * DIR_ENTRY:b * BLOCK + (e + 1) * DIR_ENTRY]
            name = bytes(entry[4:16])
            if entry[0] != DIR_TYPE_DATA or not name.startswith(NAME_PREFIX) or name == SETTINGS_NAME:
                continue
            print(name.decode("ascii", "replace"))
            unlock_file(image, chain(image, fat, struct.unpack_from("<H", entry, 2)[0]), bosses)
            done += 1
    if not done:
        raise SystemExit(f"{src}: no Toy Commander progress file")
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_bytes(image)
    print(f"{done} progress file(s) unlocked: {dest}")


if __name__ == "__main__":
    main(sys.argv[1:])
