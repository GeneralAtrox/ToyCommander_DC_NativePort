"""Glyph outlines from a TrueType (glyf) font, standard library only: cmap format 4, loca, glyf simple glyphs.
outline(path, char) -> (contours as [('M', x, y), ('C', ...), ...] in font units, y up; units_per_em; advance)."""
import struct


class Font:
    def __init__(self, path):
        self.d = open(path, "rb").read()
        n = struct.unpack(">H", self.d[4:6])[0]
        self.t = {}
        for i in range(n):
            tag, _, off, ln = struct.unpack(">4sIII", self.d[12 + 16 * i:28 + 16 * i])
            self.t[tag.decode("latin-1")] = (off, ln)
        h = self.t["head"][0]
        self.upem = struct.unpack(">H", self.d[h + 18:h + 20])[0]
        self.loc_long = struct.unpack(">h", self.d[h + 50:h + 52])[0] == 1
        self.num = struct.unpack(">H", self.d[self.t["maxp"][0] + 4:self.t["maxp"][0] + 6])[0]
        hh = self.t["hhea"][0]
        self.n_hm = struct.unpack(">H", self.d[hh + 34:hh + 36])[0]

    def gid(self, ch):
        c = self.t["cmap"][0]
        n = struct.unpack(">H", self.d[c + 2:c + 4])[0]
        for i in range(n):
            pid, eid, off = struct.unpack(">HHI", self.d[c + 4 + 8 * i:c + 12 + 8 * i])
            s = c + off
            if struct.unpack(">H", self.d[s:s + 2])[0] != 4 or (pid, eid) not in ((3, 1), (0, 3), (0, 4), (3, 0)):
                continue
            seg = struct.unpack(">H", self.d[s + 6:s + 8])[0] // 2
            arr = lambda k: [struct.unpack(">H", self.d[s + 14 + k * 2 * seg + 2 * (k > 0) + 2 * j:][:2])[0]
                             for j in range(seg)]
            ends, starts = arr(0), arr(1)
            deltas, ro_base = arr(2), s + 16 + 6 * seg
            ros = [struct.unpack(">H", self.d[ro_base + 2 * j:ro_base + 2 * j + 2])[0] for j in range(seg)]
            code = ord(ch) if pid == 3 and eid != 0 else ord(ch)
            for j in range(seg):
                if starts[j] <= code <= ends[j]:
                    if ros[j] == 0:
                        return (code + deltas[j]) & 0xFFFF
                    a = ro_base + 2 * j + ros[j] + 2 * (code - starts[j])
                    g = struct.unpack(">H", self.d[a:a + 2])[0]
                    return (g + deltas[j]) & 0xFFFF if g else 0
        raise KeyError(ch)

    def advance(self, g):
        m = self.t["hmtx"][0]
        g = min(g, self.n_hm - 1)
        return struct.unpack(">H", self.d[m + 4 * g:m + 4 * g + 2])[0]

    def glyph(self, g):
        lo = self.t["loca"][0]
        if self.loc_long:
            a, b = struct.unpack(">II", self.d[lo + 4 * g:lo + 4 * g + 8])
        else:
            a, b = (2 * v for v in struct.unpack(">HH", self.d[lo + 2 * g:lo + 2 * g + 4]))
        s = self.t["glyf"][0] + a
        nc = struct.unpack(">h", self.d[s:s + 2])[0]
        assert nc >= 0, "composite glyph"
        ends = struct.unpack(">%dH" % nc, self.d[s + 10:s + 10 + 2 * nc])
        p = s + 10 + 2 * nc
        il = struct.unpack(">H", self.d[p:p + 2])[0]
        p += 2 + il
        npts = ends[-1] + 1
        flags = []
        while len(flags) < npts:
            f = self.d[p]
            p += 1
            flags.append(f)
            if f & 8:
                flags += [f] * self.d[p]
                p += 1
        coords = []
        for short, same in ((2, 16), (4, 32)):
            v, out = 0, []
            for f in flags:
                if f & short:
                    dv = self.d[p]
                    p += 1
                    v += dv if f & same else -dv
                elif not f & same:
                    v += struct.unpack(">h", self.d[p:p + 2])[0]
                    p += 2
                out.append(v)
            coords.append(out)
        pts = list(zip(coords[0], coords[1], [f & 1 for f in flags]))
        out, st = [], 0
        for e in ends:
            out.append(pts[st:e + 1])
            st = e + 1
        return out


def _cubics(contour):
    """A quadratic TrueType contour as path commands with exact cubics."""
    n = len(contour)
    k0 = next((i for i, p in enumerate(contour) if p[2]), None)
    if k0 is None:  # all off-curve: start at a midpoint
        a, b = contour[0], contour[1]
        start = ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2)
        seq = contour[1:] + contour[:1]
    else:
        start = contour[k0][:2]
        seq = contour[k0 + 1:] + contour[:k0]
    seq = seq + [(start[0], start[1], 1)]
    cmds = [("M", *start)]
    cur, ctrl = start, None
    for x, y, on in seq:
        if on:
            if ctrl is None:
                cmds.append(("L", x, y))
            else:
                cmds.append(_q2c(cur, ctrl, (x, y)))
                ctrl = None
            cur = (x, y)
        else:
            if ctrl is not None:
                mid = ((ctrl[0] + x) / 2, (ctrl[1] + y) / 2)
                cmds.append(_q2c(cur, ctrl, mid))
                cur = mid
            ctrl = (x, y)
    return cmds


def _q2c(p0, q, p2):
    c1 = (p0[0] + 2 / 3 * (q[0] - p0[0]), p0[1] + 2 / 3 * (q[1] - p0[1]))
    c2 = (p2[0] + 2 / 3 * (q[0] - p2[0]), p2[1] + 2 / 3 * (q[1] - p2[1]))
    return ("C", *c1, *c2, *p2)


def outline(font, ch):
    g = font.gid(ch)
    return [_cubics(c) for c in font.glyph(g) if len(c) > 1], font.advance(g)
