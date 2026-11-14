# Toy Commander's "toy COMMANDER" title logo as vector art, rendered into the lettering pack's two logo textures
# (82e70d572281b2b6: logo rows 56..322 of 512 at 8x = 4096; f80aad94a6763834: rows 58..198 of 256 at 8x = 2048).
# Replaces place_user_logo.py's raster enlargement, whose edges showed stair-steps (the user, 11-13: "I can still see
# jaggies").
#
# Source: the user's crisp raster lettering_source/user_logo_crisp.png (1767x890, the art the user chose), registered to
# the original textures exactly as place_user_logo.py does (x/y scale and offset fitted on the non-black parts).
# Every edge is exact geometry (straight lines and true circular arcs, spritevec.arcfit) fitted to the art's
# half-coverage edges:
#   - COMMANDER: live text in Stencil (spritevec fonts matched it, 0.53 texels, allowed 1.66): the face's own glyph
#     outlines, each letter placed on the art by commander_fit.py (commander.json); its black ring is the glyphs
#     grown by the art's ring width, fitted as exact geometry.
#   - toy's white outline, the stars (white) and toy's letters (red): their half-coverage edges. spritevec fonts
#     refused "toy" (best Impact, 12.37 texels, allowed 2.88): stylised lettering, so exact geometry.
#   - camouflage bars: the camo region's edge, exact geometry; only the camo pattern inside is traced
#     (spritevec.refine.smooth), clipped by the bar geometry so no traced edge shows.
#   - the outer black outline (the transparency edge): the art has no outer edge (its outline is its black backdrop),
#     so it is the original's transparency edge registered into the art, its signed distance smoothed over EDGE_SIGMA
#     art px and kept at least half the measured outline width from the coloured parts, then fitted as exact geometry.
#   - everything else inside is black, as in the art.
# Needs commander.json (from commander_fit.py) in OUT_DIR; ttfglyph.py reads the font for commander_fit.py.
# Rendered with 8x8 supersampled coverage per pixel, colours blended in sRGB like the pack's other images, straight
# (not premultiplied) alpha with black RGB at the edge as the current pack stores it. The TM and everything below the
# logo rows are copied unchanged from the current pack images.
#
#   py -3.12 -I build_logo_vector.py PACK_DIR ORIGINALS_DIR OUT_DIR [BASE_DIR]
# PACK_DIR holds the current 82e7/f80a PNGs and lettering_source/user_logo_crisp.png; ORIGINALS_DIR the decoded
# originals (title_texture_512.png, logo_texture_256.png); OUT_DIR gets the PNGs, logo.svg and geometry CSVs.
import sys, pathlib, math, json
import numpy as np
from PIL import Image
from scipy import ndimage
sys.path.insert(0, "C:/Projects/Phangrade/Tools/sprite-vectoriser")
from spritevec import contour, arcfit, refine, geometry  # noqa: E402
try:
    import psutil
    psutil.Process().nice(psutil.BELOW_NORMAL_PRIORITY_CLASS)
except Exception:
    pass

PACK, ORIG, OUT = (pathlib.Path(a) for a in sys.argv[1:4])
# the images whose TM and rows below the logo are kept (default: the pack's own; rebuilding over this script's own
# output is the same, as the logo never reaches the TM's box or those rows)
BASE = pathlib.Path(sys.argv[4]) if len(sys.argv) > 4 else PACK
S = 8                 # pack scale over the original textures
SS = 8                # supersamples per pixel side
FLAT = 1.5            # output px: longest chord when flattening curves for coverage
# arcfit, in art pixels (the art is about 2.3 output px per pixel): its edge noise is about half a pixel
arcfit.TOL, arcfit.SIGMA, arcfit.ARC_TOL, arcfit.MIN_LINE = 0.45, 1.2, 0.35, 6.0
arcfit.SNAP = 0.0     # no snapping: COMMANDER, the bars and the hand-drawn edges are all at small turns
MIN_AREA = 25.0       # art px^2: smaller loops are noise
CAMO_SIGMA = 1.5      # art px: smoothing of the traced camo pattern

USER = np.asarray(Image.open(PACK / "lettering_source/user_logo_crisp.png").convert("RGB")).astype(np.float32)
# the art's white dash right of the "y" (where the original has its TM) painted black, as place_user_logo.py does
_lab, _ = ndimage.label(USER.sum(2) > 150)
_tm = ((375 - 0.81) / 0.2877 - 20, (249 - 62.73) / 0.2865 - 20, (399 - 0.81) / 0.2877 + 30, (263 - 62.73) / 0.2865 + 20)
_ids = [i + 1 for i, o in enumerate(ndimage.find_objects(_lab)) if o[1].start >= _tm[0] and o[0].start >= _tm[1]
        and o[1].stop <= _tm[2] and o[0].stop <= _tm[3]]
assert len(_ids) == 1, _ids
USER[ndimage.binary_dilation(_lab == _ids[0], iterations=4)] = 0


# ---- registration (place_user_logo.py's, unchanged) ----
def main_mask(alpha_bool):
    lab, n = ndimage.label(ndimage.binary_closing(alpha_bool, iterations=2))
    sizes = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
    keep = np.isin(lab, [i + 1 for i, s in enumerate(sizes) if s >= 0.05 * sizes.max()])
    return ndimage.binary_fill_holes(keep)


def tm_box(orig_rgba, rows):
    m = np.zeros(orig_rgba.shape[:2], bool)
    m[rows[0]:rows[1]] = orig_rgba[rows[0]:rows[1], :, 3] > 0
    lab, n = ndimage.label(m)
    sizes = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
    small = [i + 1 for i in np.argsort(sizes)[::-1][1:] if sizes[i] >= 20]
    assert len(small) == 1, sizes
    ys, xs = np.nonzero(lab == small[0])
    return xs.min() - 1, ys.min() - 1, xs.max() + 2, ys.max() + 2


def fit(orig_rgba, rows):
    o = orig_rgba[rows[0]:rows[1]].astype(np.float32)
    om = (o[..., 3] > 128) & (o[..., :3].sum(2) > 150)
    um = USER.sum(2) > 150
    lab, n = ndimage.label(um)
    sizes = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
    ys, xs = np.nonzero(np.isin(lab, [i + 1 for i, s in enumerate(sizes) if s >= 0.002 * um.size]))
    oys, oxs = np.nonzero(main_mask(o[..., 3] > 128) & om)
    sx = (oxs.max() - oxs.min()) / (xs.max() - xs.min())
    sy = (oys.max() - oys.min()) / (ys.max() - ys.min())
    tx, ty = oxs.min() - xs.min() * sx, oys.min() - ys.min() * sy + rows[0]
    up = 4
    H, Wd = (rows[1] - rows[0]) * up, orig_rgba.shape[1] * up
    omu = np.asarray(Image.fromarray(om.astype(np.uint8) * 255).resize((Wd, H), Image.BILINEAR)) > 127
    uim = Image.fromarray(um.astype(np.uint8) * 255)

    def score(p):
        sx, sy, tx, ty = p
        a = (1 / (sx * up), 0, -(tx * up) / (sx * up), 0, 1 / (sy * up), -((ty - rows[0]) * up) / (sy * up))
        w = np.asarray(uim.transform((Wd, H), Image.AFFINE, a, Image.BILINEAR)) > 127
        return (w & omu).sum() / max(1, (w | omu).sum())
    best = (sx, sy, tx, ty)
    bs = score(best)
    for step in (0.02, 0.008, 0.003, 0.001):
        moved = True
        while moved:
            moved = False
            for i, d in ((0, step * best[0]), (1, step * best[1]), (2, step * 40), (3, step * 40)):
                for sgn in (-1, 1):
                    p = list(best)
                    p[i] += sgn * d
                    s = score(p)
                    if s > bs:
                        best, bs = tuple(p), s
                        moved = True
    return best, bs


# ---- the art's layers as coverage fields (art px) ----
R, G, B = USER[..., 0], USER[..., 1], USER[..., 2]
WHITE = np.clip((B - 30) / 218, 0, 1)                      # white's blue is high; red, black and camo's are low
RED = np.clip((R - G) / 240, 0, 1)                         # red alone has red well above green
core = lambda f: f > 0.97
# COMMANDER: live text in Stencil (commander_fit.py's commander.json: the face's glyph outlines, each letter placed on
# the art); its letters are taken out of the art's white layer, and its black ring is the glyphs grown by the art's
# ring width
_lab, _ = ndimage.label(WHITE > 0.5)
_keep = [i + 1 for i, o in enumerate(ndimage.find_objects(_lab)) if o[1].start > 250 and o[1].stop < 1560
         and (o[0].stop - o[0].start) < 200 and o[0].start > 330 and o[0].stop < 640 and (_lab[o] == i + 1).sum() > 300]
PIECES = np.isin(_lab, _keep)
CMD = json.load(open(OUT / "commander.json"))
for _L in CMD["letters"]:   # commander_fit.py works in pixel-index coordinates; here pixel centres are at +0.5
    _L["paths"] = [[[c[0]] + [v + 0.5 for v in c[1:]] for c in cont] for cont in _L["paths"]]
    _L["centre"] = [v + 0.5 for v in _L["centre"]]
WHITE_NC = np.where(ndimage.binary_dilation(PIECES, iterations=3), 0, WHITE)


def flat(mask):
    return np.median(USER[mask], 0)


C_WHITE, C_RED = flat(core(WHITE)), flat(core(RED))
C_BLACK = flat((USER.max(2) < 40) & ~ndimage.binary_dilation(USER.max(2) >= 40, iterations=3))
camo_px = (G - B > 15) & (USER.max(2) > 45) & (RED < 0.3)   # camo alone has green well above blue
# camo's three colours: dark green, green, yellow (yellow has high red, green has mid green)
yel = camo_px & (R > 110)
grn = camo_px & ~yel & (G > 88)
drk = camo_px & ~yel & ~grn
C_YEL, C_GRN, C_DRK = flat(ndimage.binary_erosion(yel, iterations=3)), flat(ndimage.binary_erosion(grn, iterations=3)), \
    flat(ndimage.binary_erosion(drk, iterations=3))
# camo coverage against the black outline: each pixel as t * (one of the three camo colours) over black; the colour
# that explains it best gives its coverage t (so the edges between the camo's own colours are not edges of the bars)
_cs = np.stack([C_DRK, C_GRN, C_YEL]) - C_BLACK
_p = USER - C_BLACK
_t = np.clip(np.einsum('hwc,kc->hwk', _p, _cs) / (_cs * _cs).sum(1), 0, 1.2)
_res = np.linalg.norm(_p[..., None, :] - _t[..., None] * _cs, axis=-1)
_best = np.take_along_axis(_t, _res.argmin(-1)[..., None], -1)[..., 0]
CAMO = np.where(ndimage.binary_dilation(camo_px, iterations=3) & (WHITE < 0.5) & (RED < 0.5), np.clip(_best, 0, 1), 0)
del _p, _t, _res, _best
# camo pattern fields, extended past the bars with the nearest camo texel so the clip, not the trace, makes the edge
inner = ndimage.binary_erosion(camo_px, iterations=1)
_, (iy, ix) = ndimage.distance_transform_edt(~inner, return_indices=True)
GRN_F = np.clip((G - C_DRK[1]) / (C_GRN[1] - C_DRK[1]), 0, 1)[iy, ix]
YEL_F = np.clip((R - C_GRN[0]) / (C_YEL[0] - C_GRN[0]), 0, 1)[iy, ix]


def loops(field, pad=3):
    """Exact-geometry loops of a coverage field: [(commands, arcs, line endpoints)] in art px (pixel centres at
    whole numbers + 0.5, i.e. continuous coordinates)."""
    shapes = contour.nest(contour.marching(np.pad(field, pad)), min_area=MIN_AREA)
    pcs = [arcfit.loop_pieces(c - pad + 0.5) for o, hs in shapes for c in [o] + hs]
    arcfit.align(pcs, gap=0.3)
    out = []
    for lp in pcs:
        cmds, arcs = arcfit.contour(lp)
        out.append((cmds, arcs))
    return out


def traced(field, pad=3):
    shapes = contour.nest(contour.marching(np.pad(field, pad)), min_area=MIN_AREA)
    return [geometry.from_points(refine.smooth(c - pad + 0.5, sigma=CAMO_SIGMA, tol=0.05)) for o, hs in shapes
            for c in [o] + hs]


def logo_alpha(orig, rows):
    """The original's alpha of the logo alone: its rows, its main piece, without the TM (main_mask's closing joins
    the TM to the logo, so the TM's own texels, grown by one, are taken out)."""
    a = orig[..., 3].astype(np.float32) / 255
    lr = np.zeros_like(a, bool)
    lr[rows[0]:rows[1]] = True
    lab, n = ndimage.label(lr & (orig[..., 3] > 0))
    sizes = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
    small = np.isin(lab, [i + 1 for i in np.argsort(sizes)[::-1][1:]])
    return np.where(main_mask(orig[..., 3] > 128) & lr & ~ndimage.binary_dilation(small), a, 0).astype(np.float32)


def parts():
    """The coloured parts (white, red and camo pieces, each its own label) whose growth makes the outer outline."""
    union = (np.maximum(np.maximum(WHITE, RED), CAMO) > 0.5)
    lab, n = ndimage.label(union)
    return lab, n


def outline_widths(orig, rows, fitp):
    """The original's black outline width per part, in art px: for each point of the original's transparency edge,
    its distance to the nearest coloured part, given to that part (median per part; parts the edge never reaches
    get the 25th percentile of all)."""
    sx, sy, tx, ty = fitp
    am = logo_alpha(orig, rows)
    pts = np.vstack(contour.marching(np.pad(am, 2))) - 2
    ux, uy = (pts[:, 0] - tx) / sx, (pts[:, 1] - ty) / sy
    lab, n = parts()
    dist, (iy, ix) = ndimage.distance_transform_edt(lab == 0, return_indices=True)
    yi, xi = np.clip(np.round(uy).astype(int), 0, lab.shape[0] - 1), np.clip(np.round(ux).astype(int), 0, lab.shape[1] - 1)
    d = ndimage.map_coordinates(dist, [uy, ux], order=1)
    owner = lab[iy[yi, xi], ix[yi, xi]]
    base = float(np.percentile(d, 25))
    widths = {}
    for k in range(1, n + 1):
        dk = d[owner == k]
        widths[k] = (float(np.median(dk)), float(np.percentile(dk, 10)), float(np.percentile(dk, 90)), len(dk))             if len(dk) >= 40 else (base, None, None, len(dk))
    return lab, widths, (ux, uy, d)


EDGE_SIGMA = 5.0     # art px (about 1.4 original texels): the original edge's hand-drawn texel bumps smoothed away
OUTER_FIT = (1.0, 2.5, 0.5, 10.0)   # arcfit TOL, SIGMA, ARC_TOL, MIN_LINE (art px) for the outer edge
MARGIN = 12          # art px: the outer edge is worked out this far past the art's sides
WIDTH_MIN = 0.5      # of the median outline width: the least black outline kept round the coloured parts


def silhouette(orig, rows, fitp, edge):
    """The outer edge: the original's transparency edge, registered into the art's space, its signed distance
    smoothed over EDGE_SIGMA (the texel bumps go, the shape stays), and never closer to the coloured parts than
    WIDTH_MIN of the original's outline width; then fitted as exact lines and arcs."""
    sx, sy, tx, ty = fitp
    up = 4
    h, w = USER.shape[:2]
    am = logo_alpha(orig, rows)
    # (past the texture's border its edge texels carry on, so the border cuts the edge as it cuts the original)
    # 4x art pixel o -> texture texel index o * s / 4 - 0.375 s + t (pixel centres as fit() maps them)
    # the grid reaches MARGIN art px past the art's sides, since the original's logo runs to the texture's sides
    big = ndimage.affine_transform(am, np.diag([sy / up, sx / up]),
                                   offset=(ty - 0.375 * sy, tx - (0.375 + MARGIN) * sx),
                                   output_shape=(h * up, (w + 2 * MARGIN) * up), order=1, mode="nearest") > 0.5
    sd = (ndimage.distance_transform_edt(big).astype(np.float32) - ndimage.distance_transform_edt(~big)
          .astype(np.float32)) / up
    del big
    sd = ndimage.gaussian_filter(sd, EDGE_SIGMA * up)
    union = np.maximum(np.maximum(WHITE, RED), CAMO)
    u = ndimage.binary_fill_holes(ndimage.zoom(np.pad(union, ((0, 0), (MARGIN, MARGIN))), up, order=1) > 0.5)
    du = (ndimage.distance_transform_edt(~u) / up).astype(np.float32)
    del u
    wmin = WIDTH_MIN * float(np.median(edge[2]))
    print("outer edge: smoothed over %.1f art px, at least %.1f art px of black outline" % (EDGE_SIGMA, wmin))
    f = np.clip(np.maximum(sd, wmin - du) + 0.5, 0, 1)
    del sd, du
    m = f >= 0.5
    f[ndimage.binary_fill_holes(m) & ~m] = 1
    shapes = contour.nest(contour.marching(np.pad(f, 3)), min_area=MIN_AREA * up * up)
    # the original's edge is hand-drawn at 512: fitted with looser tolerances than the crisp art's edges, so its
    # near-straight runs are single lines and its waves under a third of an original texel go
    keep = arcfit.TOL, arcfit.SIGMA, arcfit.ARC_TOL, arcfit.MIN_LINE
    arcfit.TOL, arcfit.SIGMA, arcfit.ARC_TOL, arcfit.MIN_LINE = OUTER_FIT
    pcs = [arcfit.loop_pieces((c - 3 + 0.5) / up - np.array([MARGIN, 0])) for o, hs in shapes for c in [o] + hs]
    out = [arcfit.contour(lp) for lp in pcs]
    arcfit.TOL, arcfit.SIGMA, arcfit.ARC_TOL, arcfit.MIN_LINE = keep
    return out


def ring(width):
    """COMMANDER's black ring: the Stencil glyphs grown by `width` art px (an offset of the face's outlines)."""
    from PIL import ImageDraw, ImageChops
    up = 4
    h, w = USER.shape[:2]
    im = Image.new("1", (w * up, h * up), 0)
    for L in CMD["letters"]:
        for cont in L["paths"]:
            one = Image.new("1", im.size, 0)
            ImageDraw.Draw(one).polygon([tuple(q) for q in (flatten(cont) * up - 0.5).tolist()], fill=1)
            im = ImageChops.logical_xor(im, one)
    m = np.asarray(im)
    ys, xs = np.nonzero(m)
    y0, y1, x0, x1 = ys.min() - 4 * up * int(width + 2), ys.max() + 4 * up * int(width + 2),         xs.min() - 4 * up * int(width + 2), xs.max() + 4 * up * int(width + 2)
    y0, x0 = max(0, y0), max(0, x0)
    sub = m[y0:y1, x0:x1]
    f = np.clip(width - ndimage.distance_transform_edt(~sub).astype(np.float32) / up + 0.5, 0, 1)
    shapes = contour.nest(contour.marching(np.pad(f, 3)), min_area=MIN_AREA * up * up)
    pcs = [arcfit.loop_pieces((c - 3 + np.array([x0, y0]) + 0.5) / up) for o, hs in shapes for c in [o] + hs]
    return [arcfit.contour(lp) for lp in pcs]


# ---- rendering ----
def to_out(cmds, fitp, k):
    """Art px (continuous) -> output px (continuous): through the texture's texel indices, as fit() maps them."""
    sx, sy, tx, ty = fitp
    out = []
    for c in cmds:
        v = list(c[1:])
        for i in range(0, len(v), 2):
            v[i] = ((v[i] - 0.5) * sx + tx + 0.5) * k
            v[i + 1] = ((v[i + 1] - 0.5) * sy + ty + 0.5) * k
        out.append((c[0], *v))
    return out


def flatten(cmds):
    pts = []
    for c in cmds:
        if c[0] == 'C' and pts:
            p0 = np.array(pts[-1])
            p1, p2, p3 = (np.array(c[i:i + 2]) for i in (1, 3, 5))
            n = max(4, int(math.ceil((np.hypot(*(p1 - p0)) + np.hypot(*(p2 - p1)) + np.hypot(*(p3 - p2))) / FLAT)))
            t = np.linspace(0, 1, n + 1)[1:, None]
            u = 1 - t
            pts += list(u ** 3 * p0 + 3 * u * u * t * p1 + 3 * u * t * t * p2 + t ** 3 * p3)
        else:
            pts.append(np.array(c[-2:], float))
    return np.array(pts)


def rasterise(paths, size):
    """Even-odd coverage of closed paths (output px), SS x SS samples per pixel."""
    W = H = size
    e = []
    for cmds in paths:
        p = flatten(cmds)
        e.append(np.c_[p, np.roll(p, -1, 0)])
    e = np.vstack(e)
    e = e[e[:, 1] != e[:, 3]]
    x0, y0, x1, y1 = e.T
    lo, hi = np.minimum(y0, y1), np.maximum(y0, y1)
    order = np.argsort(lo)
    x0, y0, x1, y1, lo, hi = (v[order] for v in (x0, y0, x1, y1, lo, hi))
    out = np.zeros((H, W), np.float32)
    centres = (np.arange(W * SS) + 0.5) / SS
    r0, r1 = max(0, int(lo.min())), min(H, int(hi.max()) + 1)
    for r in range(r0, r1):
        n = np.searchsorted(lo, r + 1)
        sel = np.nonzero(hi[:n] > r)[0]
        if not len(sel):
            continue
        acc = np.zeros(W * SS, np.float32)
        for s in range(SS):
            y = r + (s + 0.5) / SS
            h = sel[(y0[sel] <= y) != (y1[sel] <= y)]
            if not len(h):
                continue
            xs = np.sort(x0[h] + (y - y0[h]) / (y1[h] - y0[h]) * (x1[h] - x0[h]))
            acc += np.searchsorted(xs, centres) % 2
        out[r] = acc.reshape(W, SS).mean(1) / SS
    return out


def render(layers, fitp, size):
    """layers: dict of art-px paths. Returns uint8 RGBA (straight alpha)."""
    k = size / (512 if size == 4096 else 256)
    cov = lambda name: rasterise([to_out(c, fitp, k) for c in layers[name]], size)
    rgb = np.empty((size, size, 3), np.float32)
    rgb[:] = C_BLACK
    g, y = cov("camo_green"), cov("camo_yellow")
    camo = C_DRK + (C_GRN - C_DRK) * g[..., None]
    del g
    camo += (C_YEL - camo) * y[..., None]
    del y
    c = cov("camo")[..., None]
    rgb += (camo - rgb) * c
    del camo, c
    for name, col in (("white", C_WHITE), ("red", C_RED), ("ring", C_BLACK), ("commander", C_WHITE)):
        c = cov(name)[..., None]
        rgb += (col - rgb) * c
        del c
    a = cov("silhouette")
    rgb[a <= 0] = 0
    return np.dstack([np.clip(rgb + 0.5, 0, 255), np.clip(a * 255 + 0.5, 0, 255)]).astype(np.uint8)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    orig_t = np.asarray(Image.open(ORIG / "title_texture_512.png").convert("RGBA"))
    orig_s = np.asarray(Image.open(ORIG / "logo_texture_256.png").convert("RGBA"))
    ft, iou_t = fit(orig_t, (56, 322))
    fs, iou_s = fit(orig_s, (58, 198))
    print("fit title sx %.5f sy %.5f tx %.3f ty %.3f IoU %.4f" % (*ft, iou_t))
    print("fit small sx %.5f sy %.5f tx %.3f ty %.3f IoU %.4f" % (*fs, iou_s))
    lab, widths, dall = outline_widths(orig_t, (56, 322), ft)
    for k, (w, p10, p90, npts) in widths.items():
        if npts:
            sl = ndimage.find_objects(lab)[k - 1]
            print("part %2d box x %4d..%4d y %3d..%3d: outline %.1f art px (10%%..90%% %s..%s, %d edge points)" % (
                k, sl[1].start, sl[1].stop, sl[0].start, sl[0].stop, w, p10 and round(p10, 1), p90 and round(p90, 1), npts))
    print("colours black %s white %s red %s camo dark %s green %s yellow %s" % tuple(
        np.round(c).astype(int).tolist() for c in (C_BLACK, C_WHITE, C_RED, C_DRK, C_GRN, C_YEL)))
    geo = {"white": loops(WHITE_NC), "ring": ring(CMD["ring_width"]), "red": loops(RED), "camo": loops(CAMO), "silhouette": silhouette(orig_t, (56, 322), ft, dall)}
    layers = {n: [c for c, _ in v] for n, v in geo.items()}
    layers["camo_green"], layers["camo_yellow"] = traced(GRN_F), traced(YEL_F)
    layers["commander"] = [[tuple(c) for c in cont] for L in CMD["letters"] for cont in L["paths"]]
    for n, v in geo.items():
        nl = sum(1 for c, _ in v for cmd in c if cmd[0] == 'L')
        print("%-10s %3d loops, %4d lines, %4d arcs" % (n, len(v), nl, sum(len(a) for _, a in v)))
    json.dump({"fit_title": ft, "fit_small": fs, "outline_widths": {int(k): v[0] for k, v in widths.items()},
               "colours": {n: np.round(c, 1).tolist() for n, c in (("black", C_BLACK), ("white", C_WHITE),
                           ("red", C_RED), ("camo_dark", C_DRK), ("camo_green", C_GRN), ("camo_yellow", C_YEL))},
               "geometry": {n: [{"path": geometry.path_string([c]),
                                 "arcs": [[float(a[0][0]), float(a[0][1]), float(a[1])] for a in arcs]}
                                for c, arcs in v] for n, v in geo.items()}},
              open(OUT / "geometry.json", "w"), indent=0)
    write_svg(layers)
    for name, orig, fitp, size, rows in (("82e70d572281b2b6", orig_t, ft, 4096, (56, 322)),
                                         ("f80aad94a6763834", orig_s, fs, 2048, (58, 198))):
        new = render(layers, fitp, size)
        cur = np.asarray(Image.open(BASE / (name + ".png")).convert("RGBA")).copy()
        n0 = orig.shape[0]
        r1 = rows[1] * size // n0
        x0, y0, x1, y1 = (int(round(c * size / n0)) for c in tm_box(orig, rows))
        hit = int((new[y0:y1, x0:x1, 3] > 0).sum())
        tm = cur[y0:y1, x0:x1].copy()
        cur[:r1] = new[:r1]
        # the TM: the current pack's vector TM pixels, over the new logo (the logo does not reach its box: %d px)
        t = Image.fromarray(cur[y0:y1, x0:x1])
        t.alpha_composite(Image.fromarray(tm))
        cur[y0:y1, x0:x1] = np.asarray(t)
        Image.fromarray(cur).save(OUT / (name + ".png"), optimize=True)
        print(name, "written; logo texels in the TM box", hit)


def write_svg(layers):
    ps = lambda name: geometry.path_string(layers[name])
    letters = chr(10).join("     %s: centre (%.2f, %.2f) art px, em %.2f px, width %.4f, turn %.3f deg" % (
        L["char"], *L["centre"], L["em_px"], L["width"], L["turn_deg"]) for L in CMD["letters"])
    glyphs = chr(10).join('<path id="letter_%d_%s" d="%s"/>' % (i, L["char"], geometry.path_string(
        [[tuple(c) for c in cont] for cont in L["paths"]])) for i, L in enumerate(CMD["letters"]))
    h, w = USER.shape[:2]
    svg = f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}">
<!-- Toy Commander "toy COMMANDER" logo, exact geometry (lines and circular arcs as cubics) in the user's crisp art's
     pixel space; build_logo_vector.py maps it into the two textures with geometry.json's fits. Only the camo pattern
     (camo_green, camo_yellow) is traced, clipped by the camo bars' geometry. -->
<defs><clipPath id="camo"><path clip-rule="evenodd" d="{ps("camo")}"/></clipPath></defs>
<path id="silhouette" fill="{hexc(C_BLACK)}" fill-rule="evenodd" d="{ps("silhouette")}"/>
<g clip-path="url(#camo)"><rect width="{w}" height="{h}" fill="{hexc(C_DRK)}"/>
<path id="camo_green" fill="{hexc(C_GRN)}" fill-rule="evenodd" d="{ps("camo_green")}"/>
<path id="camo_yellow" fill="{hexc(C_YEL)}" fill-rule="evenodd" d="{ps("camo_yellow")}"/></g>
<path id="white" fill="{hexc(C_WHITE)}" fill-rule="evenodd" d="{ps("white")}"/>
<path id="red" fill="{hexc(C_RED)}" fill-rule="evenodd" d="{ps("red")}"/>
<path id="commander_ring" fill="{hexc(C_BLACK)}" fill-rule="evenodd" d="{ps("ring")}"/>
<!-- COMMANDER: live text, Stencil (STENCIL.TTF) glyph outlines, each letter placed on the art (commander.json):
{letters} -->
<g id="COMMANDER" fill="{hexc(C_WHITE)}" fill-rule="evenodd" font-family="Stencil">
{glyphs}
</g>
</svg>
'''
    (OUT / "logo.svg").write_text(svg, encoding="utf-8")


def hexc(c):
    return "#%02x%02x%02x" % tuple(int(round(v)) for v in c)


if __name__ == "__main__":
    main()
