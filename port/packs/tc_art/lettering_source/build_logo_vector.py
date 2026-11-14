# Toy Commander's "toy COMMANDER" title logo as vector art, rendered into the lettering pack's two logo textures
# (82e70d572281b2b6: logo rows 56..322 of 512 at 8x = 4096; f80aad94a6763834: rows 58..198 of 256 at 8x = 2048).
# Replaces place_user_logo.py's raster enlargement, whose edges showed stair-steps (the user, 11-13: "I can still see
# jaggies").
#
# Source: the user's crisp raster lettering_source/user_logo_crisp.png (1767x890, the art the user chose), registered to
# the original textures exactly as place_user_logo.py does (x/y scale and offset fitted on the non-black parts).
# Every edge is block geometry (blockfit.py): each straight run one line end to end, each corner one circular arc
# tangent to both lines (every join tangent-continuous) or a sharp corner where the art is sharp, curved runs a few
# arcs meeting tangent, fitted to the art's half-coverage edges:
#   - COMMANDER: live text in Stencil (spritevec fonts matched it, 0.53 texels, allowed 1.66): the face's own glyph
#     outlines, each letter placed on the art by commander_fit.py (commander.json); its black ring is the glyphs
#     grown by the art's ring width.
#   - toy's white outline and toy's letters (red). spritevec fonts refused "toy" (best Impact, 12.37 texels, allowed
#     2.88): stylised lettering, so block geometry. The stars: ten straight edges each.
#   - black offsets: each star's ring (lines parallel to its ten edges, each at the art's own distance) and the black
#     between the toy and the camo (the toy's white outline grown by the art's width), painted over the bars.
#   - camouflage bars: the camo's outer edge, running on under those offsets; only the camo pattern inside is traced
#     (spritevec.refine.smooth), clipped by the bars so no traced edge shows.
#   - the outer black outline (the transparency edge): the art has no outer edge (its outline is its black backdrop),
#     so it is the toy's outline and the bars grown by the original's own outline widths wherever the original's
#     registered edge is within FOLLOW of that, the original's edge (smoothed over EDGE_SIGMA) elsewhere.
#   - everything else inside is black, as in the art.
# Every build checks itself (geometry.json "check"; elements.py writes review/joins.md): each join's change of
# tangent angle, lines and arcs per element, and each edge's error against the art.
# Needs commander.json (from commander_fit.py) in OUT_DIR; ttfglyph.py reads the font for commander_fit.py.
# Rendered with 8x8 supersampled coverage per pixel, colours blended in sRGB like the pack's other images, straight
# (not premultiplied) alpha with black RGB at the edge as the current pack stores it. The TM and everything below the
# logo rows are copied unchanged from the current pack images.
#
#   py -3.12 -I build_logo_vector.py PACK_DIR ORIGINALS_DIR OUT_DIR [BASE_DIR]
# PACK_DIR holds the current 82e7/f80a PNGs and lettering_source/user_logo_crisp.png; ORIGINALS_DIR the decoded
# originals (title_texture_512.png, logo_texture_256.png); OUT_DIR gets the PNGs, logo.svg and geometry CSVs.
import sys, os, pathlib, math, json
import numpy as np
from PIL import Image
from scipy import ndimage
sys.path.insert(0, "C:/Projects/Phangrade/Tools/sprite-vectoriser")
from spritevec import contour, arcfit, refine, geometry  # noqa: E402
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import blockfit as bf  # noqa: E402
from PIL import ImageDraw, ImageChops  # noqa: E402
from scipy.optimize import minimize  # noqa: E402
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


def edge_loops(field, pad=3, up=1, shift=(0.0, 0.0), min_area=MIN_AREA):
    """[(outer, [holes])] of a coverage field's half-coverage edge, in art px (pixel centres at whole + 0.5); a field
    on an `up` times finer grid whose first sample sits `shift` (in its own samples) from the art's origin."""
    shapes = contour.nest(contour.marching(np.pad(field, pad)), min_area=min_area * up * up)
    f = lambda c: (c - pad + np.asarray(shift, float) + 0.5) / up
    return [(f(o), [f(h) for h in hs]) for o, hs in shapes]


def traced(field, pad=3):
    shapes = contour.nest(contour.marching(np.pad(field, pad)), min_area=MIN_AREA)
    return [geometry.from_points(refine.smooth(c - pad + 0.5, sigma=CAMO_SIGMA, tol=0.05)) for o, hs in shapes
            for c in [o] + hs]


def mask_of(shapes, h, w, up=2, shift=(0.0, 0.0)):
    """Even-odd fill of block shapes on an up-times grid (shift: art px added before scaling)."""
    im = Image.new("1", (w * up, h * up), 0)
    for s in shapes:
        one = Image.new("1", im.size, 0)
        pts = (bf.sample(s, 0.5 / up) + np.asarray(shift, float)) * up - 0.5
        ImageDraw.Draw(one).polygon([tuple(p) for p in pts.tolist()], fill=1)
        im = ImageChops.logical_xor(im, one)
    return np.asarray(im)


def el(name, shape, ref_pts=None, ref="the art's edge", err=None, derived=False):
    """One element: its shape, and its edge error against a reference edge (art px)."""
    if err is None and ref_pts is not None and len(ref_pts):
        err = bf.error(shape, ref_pts)
    return {"name": name, "shape": shape, "err": err, "ref": ref, "derived": derived}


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
MARGIN = 12          # art px: the outer edge is worked out this far past the art's sides
ROUND_ERR = 0.8      # art px: the bars' and the outer edge's fit tolerance (their curves are long and gentle)
OUTER_SHARP_MIN = 45.0   # degrees: the outer edge's corners turning less than this are arcs
WIDTH_MIN = 0.5      # of the median outline width: the least black outline kept round the coloured parts
SPUR_OPEN = 2.0      # art px: the outer edge's opening radius (takes off spurs thinner than twice this)
FOLLOW_OUT = (2.0, 4.0)   # art px: the same where the original's black reaches past the offset (tighter, so a step in the original stays one step)
FOLLOW = (6.0, 10.0)  # art px: the outer edge is the offset of the shapes inside where the original's edge is within
                     # the first of the offset, the original's own edge past the second, blended between


def silhouette(orig, rows, fitp, groups, edge):
    """The outer edge. groups: [(name, [shapes])] the outline surrounds (toy's white outline, the camo bars,
    COMMANDER's ring). Each gets the original's own outline width (the median distance from the original's
    registered edge to it, over the edge points nearest it), and their union grown by those widths is the edge
    wherever the original's edge (registered, smoothed over EDGE_SIGMA) lies within FOLLOW[0] of it; elsewhere the
    original's edge. Then fitted as lines and arcs (blockfit)."""
    sx, sy, tx, ty = fitp
    up = 2
    h, w = USER.shape[:2]
    am = logo_alpha(orig, rows)
    # up-grid sample o -> art index (o - (up - 1) / 2) / up -> texel index = art index * s + t
    off = -(up - 1) / 2 / up
    bigf = ndimage.affine_transform(am, np.diag([sy / up, sx / up]), offset=(ty + off * sy, tx + (off - MARGIN) * sx),
                                    output_shape=(h * up, (w + 2 * MARGIN) * up), order=1, mode="nearest")
    big = bigf > 0.5
    sd_o = (ndimage.distance_transform_edt(big).astype(np.float32) - ndimage.distance_transform_edt(~big)
            .astype(np.float32)) / up
    del big
    sd_o = ndimage.gaussian_filter(sd_o, EDGE_SIGMA * up)
    raw_edge = np.vstack([o for o, hs in edge_loops(bigf, up=up)]) - np.array([MARGIN, 0])
    del bigf
    dists, widths = [], {}
    for name, shapes in groups:
        if isinstance(shapes, np.ndarray):
            m = np.repeat(np.repeat(np.pad(shapes, ((0, 0), (MARGIN, MARGIN))), up, 0), up, 1)
        else:
            m = mask_of(shapes, h, w + 2 * MARGIN, up, (MARGIN, 0))
        dists.append((ndimage.distance_transform_edt(~m) / up).astype(np.float32))
    at = lambda f, P: ndimage.map_coordinates(f, [P[:, 1] * up - 0.5, (P[:, 0] + MARGIN) * up - 0.5], order=1)
    dd = np.stack([at(d, raw_edge) for d in dists])
    owner = dd.argmin(0)
    for k, (name, _) in enumerate(groups):
        sel = dd[k][owner == k]
        widths[name] = float(np.median(sel)) if len(sel) > 40 else float(np.median(dd.min(0)))
    sd_f = np.max(np.stack([widths[g[0]] - d for g, d in zip(groups, dists)]), 0)
    du = np.min(np.stack(dists), 0)
    del dists
    dif = sd_o - sd_f                              # > 0: the original's black reaches past the offset
    lo = np.where(dif > 0, FOLLOW_OUT[0], FOLLOW[0])
    hi = np.where(dif > 0, FOLLOW_OUT[1], FOLLOW[1])
    wt = np.clip((hi - np.abs(dif)) / (hi - lo), 0, 1)
    del dif, lo, hi
    wt = ndimage.gaussian_filter(wt, 4 * up)
    sd = wt * sd_f + (1 - wt) * sd_o
    wmin = WIDTH_MIN * float(np.median(edge[2]))
    sd = np.maximum(sd, wmin - du)
    f = np.clip(sd + 0.5, 0, 1)
    m = f >= 0.5
    f[ndimage.binary_fill_holes(m) & ~m] = 1
    # no spurs: where the blend leaves a point thinner than 2 * SPUR_OPEN (where the offset and the original's edge
    # cross at a step), an opening takes it off; the black round the shapes inside is never touched
    r = int(round(SPUR_OPEN * up))
    disk = np.hypot(*np.mgrid[-r:r + 1, -r:r + 1]) <= r
    m = f >= 0.5
    cut = m & ~ndimage.binary_opening(m, disk) & (du > wmin + 1)
    print("outer edge: opening took off %d samples" % int(cut.sum()))
    f[cut] = 0
    out, follow = [], []
    for o, hs in edge_loops(f, up=up):
        for k, c in enumerate([o] + hs):
            c = c - np.array([MARGIN, 0])
            keep = bf.SHARP_MIN, bf.SPLIT_ERR    # the outer edge is rounded: sharp only at real corners, and held
            bf.SHARP_MIN, bf.SPLIT_ERR = OUTER_SHARP_MIN, ROUND_ERR   # closer so its long curves stay arcs
            s, e = bf.fit_loop(c, 1.0)
            bf.SHARP_MIN, bf.SPLIT_ERR = keep
            follow.append(at(wt, bf.sample(s, 1.0)))
            out.append(el("outer black outline" + ("" if k == 0 else " (hole %d)" % k), s, err=e,
                          ref="the outer edge it fits (offset of the shapes inside, or the registered original)"))
            out[-1]["err_orig"] = bf.error(s, raw_edge)
    fo = float((np.concatenate(follow) > 0.5).mean())
    print("outer edge: widths %s art px; %.0f%% of it follows the offset of the shapes inside; at least %.1f art px"
          % ({k: round(v, 1) for k, v in widths.items()}, 100 * fo, wmin))
    return out, widths, fo


def ring_field(width):
    """COMMANDER's black ring's edges: the Stencil glyphs grown by `width` art px (on a 4x grid)."""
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
    pad = up * int(width + 6)
    y0, x0 = max(0, ys.min() - pad), max(0, xs.min() - pad)
    sub = m[y0:ys.max() + pad, x0:xs.max() + pad]
    f = np.clip(width - ndimage.distance_transform_edt(~sub).astype(np.float32) / up + 0.5, 0, 1)
    return edge_loops(f, up=up, shift=(x0, y0))


def shifted(shape, dx, dy):
    return {"lines": [(c + np.array([dx, dy]), d) for c, d in shape["lines"]], "radii": shape["radii"],
            "sharp": shape["sharp"]}


def offset_field(shape, wd, up=3):
    """The shape grown by wd art px, from its exact distance field (no self-crossings at concave runs), fitted."""
    pts = bf.sample(shape, 1.0)
    x0, y0 = (int(math.floor(v - wd - 6)) for v in pts.min(0))
    x1, y1 = (int(math.ceil(v + wd + 6)) for v in pts.max(0))
    m = mask_of([shape], y1 - y0, x1 - x0, up, (-x0, -y0))
    f = np.clip(wd - ndimage.distance_transform_edt(~m).astype(np.float32) / up + 0.5, 0, 1)
    del m
    o = max((c for c, hs in edge_loops(f, up=up, shift=(x0 * up, y0 * up))), key=lambda c: abs(contour.area(c)))
    return bf.fit_loop(o, 1.0)[0]


def star_ring(shape, ref, w0):
    """A star's black ring: lines parallel to the star's ten edges, each moved out by its own distance (the median
    distance of the art's camo edge beside the middle half of that edge: the art draws the ring a little heavier on
    one side), joined like the star (one arc per corner, fitted to the art's corner, tangent to both lines, or sharp)."""
    lines = shape["lines"]
    n = len(lines)
    X, th, L = bf.corners(lines, [c for c, _ in lines])
    out_n = -1.0 if sum(th) > 0 else 1.0
    ws, nl = [], []
    for k in range(n):
        c, d = lines[k]
        nrm = bf.perp(d) * out_n
        t = (ref - X[k]) @ d
        sd = (ref - c) @ nrm
        sel = (t > 0.25 * L[k]) & (t < 0.75 * L[k]) & (sd > 0.4 * w0) & (sd < 2.0 * w0)
        wk = float(np.median(sd[sel])) if sel.sum() > 5 else w0
        ws.append(wk)
        nl.append((c + nrm * wk, d))
    X2, th2, L2 = bf.corners(nl, [c for c, _ in nl])
    radii = []
    for k in range(n):
        reach = 0.5 * min(max(L2[k - 1], 0), max(L2[k], 0))
        win = ref[np.hypot(*(ref - X2[k]).T) < max(reach, 3.0)]
        r = bf.corner_radius(win, X2[k], nl[k - 1][1], nl[k][1], th2[k], max(L2[k - 1], 0), max(L2[k], 0)) \
            if len(win) > 5 else (shape["radii"][k] + (ws[k - 1] + ws[k]) / 2 if (th2[k] > 0) == (sum(th2) > 0) else 0.0)
        radii.append(r)
    radii = bf.settle(nl, radii, None, X2, th2, L2)
    return {"lines": nl, "radii": radii, "sharp": [r == 0 for r in radii]}, ws


def build_geometry(orig_t, ft, dall):
    h, w = USER.shape[:2]
    L = {}
    # white: toy's outline (outer and inner edges), the stars (ten straight edges each), any other piece
    wl = edge_loops(WHITE_NC)
    toy_i = int(np.argmax([abs(contour.area(o)) for o, _ in wl]))
    L["white"], stars, toy = [], [], None
    for i, (o, hs) in enumerate(wl):
        x0, x1 = o[:, 0].min(), o[:, 0].max()
        cx = (x0 + x1) / 2
        star = i != toy_i and x1 - x0 < 260 and (cx < 300 or cx > 1500)
        nm = "toy's white outline" if i == toy_i else ("star, left" if cx < 884 else "star, right") if star \
            else "white piece at x %.0f..%.0f" % (x0, x1)
        s, e = bf.fit_loop(o, 1.0, 10 if star else None)
        L["white"].append(el(nm + (" (outer edge)" if i == toy_i else ""), s, err=e))
        if star:
            stars.append(L["white"][-1])
        if i == toy_i:
            toy = L["white"][-1]
        for j, hh in enumerate(hs):
            s, e = bf.fit_loop(hh, 1.0)
            L["white"].append(el(nm + " (inner edge %d)" % (j + 1), s, err=e))
    # red: toy's letters
    L["red"] = []
    for o, hs in edge_loops(RED):
        cx = (o[:, 0].min() + o[:, 0].max()) / 2
        part = "t" if cx < 650 else "o" if cx < 950 else "y"
        for j, c in enumerate([o] + hs):
            s, e = bf.fit_loop(c, 1.0)
            L["red"].append(el("toy's red '%s'%s" % (part, "" if j == 0 else " (inner edge %d)" % j), s, err=e))
    # COMMANDER's ring: the Stencil glyphs grown by the art's ring width, fitted (reference: that grown edge)
    L["ring"] = []
    for o, hs in ring_field(CMD["ring_width"]):
        for j, c in enumerate([o] + hs):
            s, e = bf.fit_loop(c, 1.0)
            L["ring"].append(el("COMMANDER's black ring" + ("" if j == 0 else " (inner edge %d)" % j), s, err=e,
                                ref="the Stencil glyphs grown by %.2f art px" % CMD["ring_width"]))
    ring_s = [e_["shape"] for e_ in L["ring"]]
    # black between the stars / toy and the camo: exact offsets of the star and toy shapes by the art's widths
    camo_m = CAMO > 0.5
    camo_e = np.vstack([c for o, hs in edge_loops(CAMO) for c in [o] + hs])
    dc = ndimage.distance_transform_edt(~camo_m)
    at = lambda P: ndimage.map_coordinates(dc, [P[:, 1] - 0.5, P[:, 0] - 0.5], order=1) - 0.5
    ds = np.concatenate([at(bf.sample(st["shape"], 0.5)) for st in stars])
    w_star = float(np.median(ds[ds < 40]))
    dt = at(bf.sample(toy["shape"], 0.5))
    w_toy = float(np.median(dt[dt < 30]))
    print("black between: stars and camo %.2f art px, toy's outline and camo %.2f art px" % (w_star, w_toy))
    L["cover"] = []
    # each star's black ring: the star grown by w and moved by (dx, dy) (the art draws it a little heavier on one
    # side), w, dx and dy fitted to the art's camo edge round the star
    for st in stars:
        ref = camo_e[bf.error(st["shape"], camo_e) < w_star + 8]
        off, ws = star_ring(st["shape"], ref, w_star)
        ref = camo_e[bf.error(off, camo_e) < 6]
        L["cover"].append(el(st["name"] + ": its black ring (its ten edges moved out by %.1f..%.1f)" % (min(ws), max(ws)),
                             off, ref, "the art's camo edge round the star", derived=True))
        print("%s ring: edges moved out by %s art px" % (st["name"], [round(v, 1) for v in ws]))
    # the toy's black toward the camo: its white outline grown by w_toy (the exact distance offset, fitted)
    toy_off = offset_field(toy["shape"], w_toy)
    star_zone = np.min([bf.error(c["shape"], camo_e) for c in L["cover"]], 0) < 6
    ring_zone = np.min([bf.error(s_, camo_e) for s_ in ring_s], 0) < 6
    ref_t = camo_e[(bf.error(toy_off, camo_e) < 4) & ~star_zone & ~ring_zone]
    L["cover"].append(el("toy's black outline toward the camo (the white outline grown by %.2f)" % w_toy, toy_off,
                         ref_t, "the art's camo edge along the toy", derived=True))
    # the camo bars: the camo's outer edge, carried on under the black that covers it (so that black, not the bar,
    # makes the edge there), holes filled, as smooth fields so the hidden part stays simple
    cover_m = mask_of([c["shape"] for c in L["cover"]] + ring_s, h, w, 2)
    cover_a = cover_m.reshape(h, 2, w, 2).mean((1, 3)) > 0.5
    del cover_m
    ext = np.minimum(np.clip(100.5 - ndimage.distance_transform_edt(~camo_m), 0, 1),
                     np.clip(ndimage.distance_transform_edt(cover_a) - 3, 0, 1))
    bar = np.maximum(CAMO, ndimage.gaussian_filter(ext.astype(np.float32), 1.5) * (ext > 0))
    m = bar >= 0.5
    lab, _ = ndimage.label(m)
    m &= np.isin(lab, np.unique(lab[ndimage.binary_erosion(camo_m, iterations=2)]))
    # fill only the holes the black covers (an inlet round a star); a hole the art shows as black (the mouth of
    # COMMANDER's C, closed off by its ring) stays a hole, its edge inside the ring
    hl, nh = ndimage.label(ndimage.binary_fill_holes(m) & ~m)
    shown = ndimage.sum(~cover_a & ~camo_m & (WHITE < 0.5) & (RED < 0.5), hl, range(1, nh + 1)) if nh else []   # art black left showing
    area = ndimage.sum(np.ones_like(m), hl, range(1, nh + 1)) if nh else []
    hole = [k for k in range(nh) if shown[k] >= 20 and shown[k] > 0.5 * area[k]]   # mostly art black left showing
    m |= np.isin(hl, [k + 1 for k in range(nh) if k not in hole])
    print("camo bar holes: %d, kept as holes %d: %s" % (nh, len(hole), [(int(shown[k]), int(area[k])) for k in hole]))
    bar = np.where(m, np.maximum(bar, ndimage.binary_erosion(m) * 1.0), np.minimum(bar, 0.49))
    vis = ndimage.distance_transform_edt(~cover_a)
    filled = ndimage.binary_fill_holes(camo_m)
    raw_bar = np.vstack([o for o, hs in edge_loops(np.where(filled & ~camo_m, 1.0, CAMO))])
    raw_bar = raw_bar[ndimage.map_coordinates(vis, [raw_bar[:, 1] - 0.5, raw_bar[:, 0] - 0.5], order=0) > 3]
    L["camo"] = []
    for o, hs in edge_loops(bar):
        keep, bf.SPLIT_ERR = bf.SPLIT_ERR, ROUND_ERR
        s_, e = bf.fit_loop(o, 1.0)
        bf.SPLIT_ERR = keep
        cx = (o[:, 0].min() + o[:, 0].max()) / 2
        L["camo"].append(el("camo bar, %s (outer edge)" % ("left" if cx < 884 else "right"), s_,
                            raw_bar[bf.error(s_, raw_bar) < 6], "the art's camo edge where it shows"))
        for hole in hs:
            keep, bf.SPLIT_ERR = bf.SPLIT_ERR, ROUND_ERR
            sh, e = bf.fit_loop(hole, 1.0)
            bf.SPLIT_ERR = keep
            L["camo"].append(el("camo bar, %s: hole at x %d..%d (under black)" % (
                "left" if cx < 884 else "right", hole[:, 0].min(), hole[:, 0].max()), sh, hole, "its own edge (hidden by the black ring)"))
    # the outer black outline round the toy and the bars
    # (the bars as the art draws them: the fitted bar shapes run on under the black, which the outline must not see)
    blab, nb = ndimage.label(filled)
    bars = sorted(((ndimage.find_objects(blab)[k][1].start, k + 1) for k in range(nb)
                   if (blab == k + 1).sum() > 2000))
    groups = [("toy", [toy["shape"]])]
    for x, k in bars:
        o = max((c for c, hs in edge_loops(np.where(blab == k, np.maximum(CAMO, ~camo_m), 0))),
                key=lambda c: abs(contour.area(c)))
        groups.append(("camo bar, " + ("left" if x < 884 else "right"), [bf.fit_loop(o, 1.0)[0]]))
    if os.environ.get("LOGO_SIL_DUMP"):          # the outer edge's inputs, for trying its settings alone
        import pickle
        pickle.dump((orig_t, ft, groups, dall), open(os.environ["LOGO_SIL_DUMP"], "wb"))
    L["silhouette"], widths, follow = silhouette(orig_t, (56, 322), ft, groups, dall)
    return L, {"w_star": w_star, "w_toy": w_toy, "outline_widths": widths, "follow": follow}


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
    for name, col in (("cover", C_BLACK), ("white", C_WHITE), ("red", C_RED), ("ring", C_BLACK),
                      ("commander", C_WHITE)):
        c = cov(name)[..., None]
        rgb += (col - rgb) * c
        del c
    a = cov("silhouette")
    rgb[a <= 0] = 0
    return np.dstack([np.clip(rgb + 0.5, 0, 255), np.clip(a * 255 + 0.5, 0, 255)]).astype(np.uint8)


def check(e, sx):
    """The automatic check of one element: lines, arcs and sharp corners; every join's change of tangent angle
    (any over 2 degrees that is not a sharp corner is a fault); edge error against its reference."""
    s = e["shape"]
    nl, na, nc = bf.counts(s)
    j = bf.joins(s)
    smooth = [a for a, dl in j if not dl]
    bad = [round(a, 2) for a in smooth if a > 2.0]
    radii = [r for r in s["radii"] if r > 0]
    err = e["err"]
    out = {"lines": nl, "arcs": na, "sharp_corners": nc, "joins": len(j),
           "max_smooth_join_deg": round(max(smooth) if smooth else 0.0, 4), "faulty_joins": bad,
           "sharp_turns_deg": sorted(round(a, 1) for a, dl in j if dl),
           "min_radius_art": round(min(radii), 2) if radii else None,
           "min_radius_4096": round(min(radii) * sx * 8, 2) if radii else None,
           "err_mean": None if err is None or not len(err) else round(float(np.mean(err)), 3),
           "err_p95": None if err is None or not len(err) else round(float(np.percentile(err, 95)), 3),
           "err_max": None if err is None or not len(err) else round(float(np.max(err)), 3),
           "spurs": bf.spurs(s), "ref": e["ref"], "derived": e["derived"]}
    if "err_orig" in e:
        out["err_orig_mean"] = round(float(np.mean(e["err_orig"])), 3)
        out["err_orig_p95"] = round(float(np.percentile(e["err_orig"], 95)), 3)
    return out


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    orig_t = np.asarray(Image.open(ORIG / "title_texture_512.png").convert("RGBA"))
    orig_s = np.asarray(Image.open(ORIG / "logo_texture_256.png").convert("RGBA"))
    ft, iou_t = fit(orig_t, (56, 322))
    fs, iou_s = fit(orig_s, (58, 198))
    print("fit title sx %.5f sy %.5f tx %.3f ty %.3f IoU %.4f" % (*ft, iou_t))
    print("fit small sx %.5f sy %.5f tx %.3f ty %.3f IoU %.4f" % (*fs, iou_s))
    lab, widths, dall = outline_widths(orig_t, (56, 322), ft)
    print("colours black %s white %s red %s camo dark %s green %s yellow %s" % tuple(
        np.round(c).astype(int).tolist() for c in (C_BLACK, C_WHITE, C_RED, C_DRK, C_GRN, C_YEL)))
    geo, info = build_geometry(orig_t, ft, dall)
    layers, arcs, checks = {}, {}, {}
    for n, els in geo.items():
        layers[n], arcs[n] = [], []
        for e in els:
            cmds, a = bf.to_cmds(e["shape"])
            layers[n].append(cmds)
            arcs[n].append(a)
            e["check"] = check(e, ft[0])
    layers["camo_green"], layers["camo_yellow"] = traced(GRN_F), traced(YEL_F)
    layers["commander"] = [[tuple(c) for c in cont] for L in CMD["letters"] for cont in L["paths"]]
    for n, els in geo.items():
        for e in els:
            c = e["check"]
            print("%-11s %-62s %3d lines %3d arcs %2d sharp; smooth joins max %.3f deg%s; error %s / %s art px"
                  % (n, e["name"][:62], c["lines"], c["arcs"], c["sharp_corners"], c["max_smooth_join_deg"],
                     " FAULTS %s" % c["faulty_joins"] if c["faulty_joins"] else "", c["err_mean"], c["err_p95"]))
    json.dump({"fit_title": ft, "fit_small": fs, "outline_widths": info["outline_widths"],
               "black_widths": {"star_to_camo": info["w_star"], "toy_to_camo": info["w_toy"]},
               "outer_follows_offset": info["follow"],
               "colours": {n: np.round(c, 1).tolist() for n, c in (("black", C_BLACK), ("white", C_WHITE),
                           ("red", C_RED), ("camo_dark", C_DRK), ("camo_green", C_GRN), ("camo_yellow", C_YEL))},
               "geometry": {n: [{"name": e["name"], "path": geometry.path_string([cmds]),
                                 "arcs": [[float(c[0]), float(c[1]), float(r)] for c, r in a], "check": e["check"],
                                 "shape": {"lines": [[*map(float, c_), *map(float, d_)] for c_, d_ in e["shape"]["lines"]],
                                           "radii": [float(r_) for r_ in e["shape"]["radii"]],
                                           "sharp": [bool(x_) for x_ in e["shape"]["sharp"]]}}
                                for e, cmds, a in zip(els, layers[n], arcs[n])] for n, els in geo.items()}},
              open(OUT / "geometry.json", "w"), indent=0)
    write_svg(layers)
    if os.environ.get("LOGO_GEOMETRY_ONLY"):
        return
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
<!-- Toy Commander "toy COMMANDER" logo in the user's crisp art's pixel space; build_logo_vector.py maps it into the
     two textures with geometry.json's fits. Every edge is straight lines joined by single circular arcs (drawn as
     cubics) tangent to them, or sharp corners where the art is sharp; the black rings round the stars and between
     the toy and the camo are exact offsets of those shapes. Only the camo pattern (camo_green, camo_yellow) is
     traced, clipped by the camo bars. -->
<defs><clipPath id="camo"><path clip-rule="evenodd" d="{ps("camo")}"/></clipPath></defs>
<path id="silhouette" fill="{hexc(C_BLACK)}" fill-rule="evenodd" d="{ps("silhouette")}"/>
<g clip-path="url(#camo)"><rect width="{w}" height="{h}" fill="{hexc(C_DRK)}"/>
<path id="camo_green" fill="{hexc(C_GRN)}" fill-rule="evenodd" d="{ps("camo_green")}"/>
<path id="camo_yellow" fill="{hexc(C_YEL)}" fill-rule="evenodd" d="{ps("camo_yellow")}"/></g>
<path id="black_offsets" fill="{hexc(C_BLACK)}" fill-rule="nonzero" d="{ps("cover")}"/>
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
