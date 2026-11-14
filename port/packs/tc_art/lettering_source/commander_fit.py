# COMMANDER as live text in Stencil (STENCIL.TTF; spritevec fonts ranked it first, 0.53 texels at 0.35x, allowed 1.66).
# The art places each letter by hand (slightly turned, hand spaced), so each glyph gets its own placement: centre,
# size, width and turn fitted by overlap with the art's white letters. The glyph outlines themselves are the face's
# own (TrueType quadratics as exact cubics), only moved, scaled and turned. Also measures the black ring round the
# letters. Writes commander.json (glyph paths in the art's pixel space). py -3.12 -I commander_fit.py PACK_DIR OUT
import sys, pathlib, json, math
import numpy as np
from PIL import Image, ImageDraw, ImageChops
from scipy import ndimage
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import ttfglyph  # noqa: E402
try:
    import psutil
    psutil.Process().nice(psutil.BELOW_NORMAL_PRIORITY_CLASS)
except Exception:
    pass
PACK, OUT = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
FONT = "C:/Windows/Fonts/STENCIL.TTF"
TEXT = "COMMANDER"
TURN0 = 3.0          # degrees the word rises to the right (prep_fonts.py levelled it by this)
STRETCH0 = 0.93      # the font search's width
UP = 2               # supersampling for overlap scores
a = np.asarray(Image.open(PACK / "lettering_source/user_logo_crisp.png").convert("RGB")).astype(np.float32)
WHITE = np.clip((a[..., 2] - 30) / 218, 0, 1)
RED = np.clip((a[..., 0] - a[..., 1]) / 240, 0, 1)
lab, n = ndimage.label(WHITE > 0.5)
objs = ndimage.find_objects(lab)
keep = [i + 1 for i, o in enumerate(objs) if o[1].start > 250 and o[1].stop < 1560 and (o[0].stop - o[0].start) < 200
        and o[0].start > 330 and o[0].stop < 640 and (lab[o] == i + 1).sum() > 300]
PIECES = np.isin(lab, keep)
ART = np.where(ndimage.binary_dilation(PIECES, iterations=3), WHITE, 0)
ART2 = ndimage.zoom(ART, UP, order=1) > 0.5
font = ttfglyph.Font(FONT)
glyphs = [ttfglyph.outline(font, ch) for ch in TEXT]


def bbox(cs):
    p = np.array([c[1:][i:i + 2] for cs_ in cs for c in cs_ for i in range(0, len(c) - 1, 2)], float)
    return p.min(0), p.max(0)


def place(cs, p):
    """Font units -> art px: centre (cx, cy), size s (px per unit), width st, turn th (degrees, rising right)."""
    cx, cy, s, st, th = p
    (x0, y0), (x1, y1) = bbox(cs)
    u0, v0 = (x0 + x1) / 2, (y0 + y1) / 2
    t = math.radians(th)
    c, sn = math.cos(t), math.sin(t)

    def f(u, v):
        du, dv = (u - u0) * s * st, -(v - v0) * s
        return cx + c * du + sn * dv, cy - sn * du + c * dv
    out = []
    for cont in cs:
        cc = []
        for cmd in cont:
            v = list(cmd[1:])
            for i in range(0, len(v), 2):
                v[i], v[i + 1] = f(v[i], v[i + 1])
            cc.append((cmd[0], *v))
        out.append(cc)
    return out


def poly(cont, k=1.0):
    pts = []
    for cmd in cont:
        if cmd[0] == "C" and pts:
            p0 = np.array(pts[-1])
            p1, p2, p3 = (np.array(cmd[i:i + 2]) for i in (1, 3, 5))
            for t in np.linspace(0, 1, 9)[1:]:
                u = 1 - t
                pts.append(tuple(u ** 3 * p0 + 3 * u * u * t * p1 + 3 * u * t * t * p2 + t ** 3 * p3))
        else:
            pts.append(tuple(cmd[-2:]))
    return [(x * k, y * k) for x, y in pts]


def mask(cs, box):
    x0, y0, x1, y1 = box
    im = Image.new("1", ((x1 - x0) * UP, (y1 - y0) * UP), 0)
    for cont in cs:
        one = Image.new("1", im.size, 0)
        ImageDraw.Draw(one).polygon([(x * UP - x0 * UP, y * UP - y0 * UP) for x, y in poly(cont)], fill=1)
        im = ImageChops.logical_xor(im, one)
    return np.asarray(im)


# the starting layout: the word's advances, scaled to the art's letters, turned by TURN0
ys, xs = np.nonzero(PIECES)
cap = bbox(glyphs[0][0])[1][1] - bbox(glyphs[0][0])[0][1]
s0 = 157.0 / cap
adv = [g[1] for g in glyphs]
widths = [bbox(g[0])[1][0] - bbox(g[0])[0][0] for g in glyphs]
word = sum(adv[:-1]) + widths[-1]
track = (1247.0 / (s0 * STRETCH0) - word) / (len(TEXT) - 1)
centre = np.array([(xs.min() + xs.max()) / 2, (ys.min() + ys.max()) / 2])
t0 = math.radians(TURN0)
d = np.array([math.cos(t0), -math.sin(t0)])
x = 0.0
params = []
for i, g in enumerate(glyphs):
    lo, hi = bbox(g[0])
    mid = x + (lo[0] + hi[0]) / 2 - (word + track * (len(TEXT) - 1)) / 2
    params.append([*(centre + d * mid * s0 * STRETCH0), s0, STRETCH0, TURN0])
    x += adv[i] + track


def window(i):
    p = poly(place(glyphs[i][0], params[i])[0])
    xy = np.array([q for c in place(glyphs[i][0], params[i]) for q in poly(c)])
    return (int(xy[:, 0].min()) - 20, int(xy[:, 1].min()) - 20, int(xy[:, 0].max()) + 21, int(xy[:, 1].max()) + 21)


def score(i, p):
    box = window(i)
    m = mask(place(glyphs[i][0], p), box)
    for j in (i - 1, i + 1):
        if 0 <= j < len(glyphs):
            m = m | mask(place(glyphs[j][0], params[j]), box)
    A = ART2[box[1] * UP:box[3] * UP, box[0] * UP:box[2] * UP]
    return (m & A).sum() / max(1, (m | A).sum())


for rnd in range(3):
    for i in range(len(glyphs)):
        best = list(params[i])
        bs = score(i, best)
        for step in (4.0, 1.0, 0.25, 0.08):
            moved = True
            while moved:
                moved = False
                for k, dlt in ((0, step), (1, step), (2, best[2] * step / 200), (3, step / 200), (4, step / 4)):
                    for sg in (-1, 1):
                        q = list(best)
                        q[k] += sg * dlt
                        sc = score(i, q)
                        if sc > bs:
                            best, bs, moved = q, sc, True
        params[i] = best
    print("round", rnd, "IoU per letter", [round(score(i, params[i]), 4) for i in range(len(glyphs))])

# edge error: each glyph outline point's distance to the art's half-coverage edge (art px)
edge2 = ART2 ^ ndimage.binary_erosion(ART2)
dist = ndimage.distance_transform_edt(~edge2) / UP
errs = []
for i in range(len(glyphs)):
    pts = np.array([q for c in place(glyphs[i][0], params[i]) for q in poly(c)])
    e = ndimage.map_coordinates(dist, [pts[:, 1] * UP, pts[:, 0] * UP], order=1)
    errs.append((float(e.mean()), float(np.percentile(e, 95))))
# the black ring: from the letters' edge out to the nearest red, camo or other white (its most common width)
other = ((RED > 0.5) | (a.max(2) > 45)) & ~ndimage.binary_dilation(PIECES, iterations=2)
dd = ndimage.distance_transform_edt(~other)
le = PIECES ^ ndimage.binary_erosion(PIECES)
h, e = np.histogram(dd[le], bins=np.arange(0, 60, 0.5))
ring = float(e[np.argmax(h[4:]) + 4] + 0.25)
units = 1.0 / font.upem
json.dump({"font": "Stencil (STENCIL.TTF)", "text": TEXT, "units_per_em": font.upem, "ring_width": ring,
           "letters": [{"char": ch, "centre": [p[0], p[1]], "px_per_unit": p[2], "em_px": p[2] * font.upem,
                        "width": p[3], "turn_deg": p[4], "edge_error_mean": er[0], "edge_error_p95": er[1],
                        "paths": place(g[0], p)} for ch, g, p, er in zip(TEXT, glyphs, params, errs)]},
          open(OUT / "commander.json", "w"))
for ch, p, er in zip(TEXT, params, errs):
    print("%s centre (%.1f, %.1f) em %.1f px width %.3f turn %.2f deg; edge error mean %.2f px, 95%% %.2f px"
          % (ch, p[0], p[1], p[2] * font.upem, p[3], p[4], *er))
print("ring width %.2f art px" % ring)
