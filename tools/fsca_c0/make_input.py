"""Writes the fixed input file for fsca_c0: the FSCA datapath parameters, the 17 hardware C0 words, the true-sine
magnitudes in fixed point and the reference sin table.

    python make_input.py C0_FILE OUT_FILE [--span N]

C0_FILE holds the 17 hardware C0 words (nodes 0..16) as decimal integers. Keep C0_FILE and OUT_FILE outside the
tracked tree: ToyCommander/fsca_c0_data/ is git-ignored. No hardware-derived numbers belong in tools/.

The ROM's L, E and Q words come from their formulas. The reference table is this datapath's own round-to-nearest output
with the C0 words from C0_FILE; with the hardware C0 words it equals the hardware sin table on every entry (hardware
gives +0 at sin[0x8000]). Pure integer datapath; only the true-sine column and the ROM formulas use floating point."""
import math
import sys

N_ANG = 65536
K = 1 << 19
KC = 0x648340
E = [0, 3, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0]


def arr(rec, mul):
    """Truncated Booth radix-4 multiply of the 24-bit receiver by mul, low 16 bits of each partial row dropped."""
    lo = rec & 0x3ffff
    slo = lo - (0x40000 if lo & 0x20000 else 0)
    total = (rec - slo) * mul
    bits = lo << 1
    m15 = 0
    p16 = 0
    for k in range(9):
        d = (bits & 1) + ((bits >> 1) & 1) - 2 * ((bits >> 2) & 1)
        bits >>= 2
        mag = abs(d) * mul
        row = (~mag if d < 0 else mag) * (1 << (2 * k))
        total += (row >> 16) * 65536
        if k < 3:
            m15 += (row >> 15) & 1
        if k >= 6:
            p16 ^= (row >> 16) & 1
    if m15 >= 2:
        total += 65536
    if p16:
        total -= 65536
    return total


def sm(p, u):
    """Sign-magnitude shift: truncates toward zero."""
    return (p >> u) if p >= 0 else -((~p) >> u)


def internal(a, c0, lw, qw):
    """Signed fixed-point output of the datapath for angle a, in units of 2^-26."""
    node = ((a + 512) >> 10) & 63
    r = node & 15
    quad = node >> 4
    t = ((a + 512) & 1023) - 512
    swap = quad & 1
    m = 16 - r if swap else r
    x = 16 - m
    dx = t * 8192
    sq = (arr(dx, dx) + K) >> 23
    t1 = sm(arr(lw[x], dx) + K, 23 + E[x])
    a3 = (arr(sq, dx) + K) >> 23
    t3 = sm(arr(qw[x] * 32, a3) + K, 26)
    i1 = (arr(KC, dx) + K) >> 23
    j = (arr(dx, i1) + K) >> 23
    t2 = sm(arr(lw[m], j) + K, 27 + E[m])
    v = c0[m] + ((t3 - t1) if swap else (t1 - t3)) - t2
    return -v if quad & 2 else v


def to_float(v):
    """float32 bits of v * 2^-26, round to nearest even."""
    sign = 1 if v < 0 else 0
    mag = abs(v)
    if not mag:
        return 0
    p = mag.bit_length() - 1
    sh = p - 23
    if sh <= 0:
        q = mag << (-sh)
    else:
        rem = mag & ((1 << sh) - 1)
        half = 1 << (sh - 1)
        q = mag >> sh
        q += (rem > half) or (rem == half and (q & 1))
        if q >> 24:
            q >>= 1
            p += 1
    return (sign << 31) | ((127 - 26 + p) << 23) | (q & 0x7fffff)


def main():
    args = sys.argv[1:]
    span = 4096
    if "--span" in args:
        i = args.index("--span")
        span = int(args[i + 1])
        del args[i:i + 2]
    if len(args) != 2:
        sys.exit(__doc__)
    with open(args[0], encoding="ascii") as f:
        c0 = [int(w) for w in f.read().split()]
    if len(c0) != 17:
        sys.exit("C0_FILE must hold 17 words")
    s = [math.sin(m * math.pi / 32) for m in range(17)]
    lw = [0] + [round(s[m] * math.pi / 2 * 2 ** (22 + E[m])) for m in range(1, 17)]
    qw = [0] + [round(s[m] * 4 * math.pi ** 3 / 3 * 64) for m in range(1, 17)]
    base = [round(s[m] * 2 ** 26) for m in range(17)]
    xsin = [round(abs(math.sin(math.pi * a / 32768)) * 2 ** 34) for a in range(N_ANG)]
    table = [to_float(internal(a, c0, lw, qw)) for a in range(N_ANG)]
    with open(args[1], "w", encoding="ascii", newline="\n") as f:
        f.write("fsca_c0_input 1\n")
        f.write("K %d\nKC %d\nspan %d\n" % (K, KC, span))
        for name, words in (("E", E), ("L", lw), ("Q", qw), ("C0", c0), ("base", base)):
            f.write(name + " " + " ".join(str(w) for w in words) + "\n")
        f.write("xsin\n")
        for i in range(0, N_ANG, 8):
            f.write(" ".join(str(w) for w in xsin[i:i + 8]) + "\n")
        f.write("table\n")
        for i in range(0, N_ANG, 8):
            f.write(" ".join("%08x" % w for w in table[i:i + 8]) + "\n")
        f.write("end\n")
    print("wrote", args[1])


if __name__ == "__main__":
    main()
