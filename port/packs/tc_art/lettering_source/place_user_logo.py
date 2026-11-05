# Card tc: the user's own "toy COMMANDER" logo (user/crisp_logo.png, RGB on black, black outline) placed into the
# lettering pack at 8x: the title texture 82e70d572281b2b6 (logo rows 62..329 of 512, keeping the pack's redrawn
# copyright line and SEGA logo below) and the small logo texture f80aad94a6763834 (256).
# Transparency comes from the original texture's alpha (decoded from MENU.GHQ), with the new art registered to it:
# x and y scale and offset fitted so the art's non-black parts match the original's non-black opaque parts. The
# original's TM (right of the "y") is the pack's vector TM from the earlier title image, at the original's TM
# position and size (the user's choice: "Restore the TM"); the art's own white box there is not used. Writes the two PNGs into OUT and a fit
# sheet (original, new, alpha edge over the new art) beside this script.
import sys, pathlib
import numpy as np
from PIL import Image, ImageFilter
from scipy import ndimage

HERE = pathlib.Path(__file__).resolve().parent
ORIG = HERE.parents[1] / "logo_original"
USER = np.asarray(Image.open(HERE / "user/crisp_logo.png").convert("RGB")).astype(np.float32)
# the art's small white box right of the "y" (where the original has its TM) painted black: the TM goes there instead.
# It is the white piece lying inside the original TM's place in the art (title TM 375..399 x 249..263 by the title fit)
_lab, _n = ndimage.label(USER.sum(2) > 150)
_tm = ((375 - 0.81) / 0.2877 - 20, (249 - 62.73) / 0.2865 - 20, (399 - 0.81) / 0.2877 + 30, (263 - 62.73) / 0.2865 + 20)
_ids = [i + 1 for i, o in enumerate(ndimage.find_objects(_lab)) if o[1].start >= _tm[0] and o[0].start >= _tm[1]
        and o[1].stop <= _tm[2] and o[0].stop <= _tm[3]]
assert len(_ids) == 1, _ids
print("art piece painted black:", ndimage.find_objects(_lab)[_ids[0] - 1])
USER[ndimage.binary_dilation(_lab == _ids[0], iterations=4)] = 0
OUT = pathlib.Path(sys.argv[1])
CUR_TITLE = pathlib.Path(sys.argv[2])  # the pack's current title image (redrawn copyright and SEGA)
S = 8
TM_TITLE = None  # the title texture's TM box, set below


def main_mask(alpha_bool):
    """The logo's biggest piece with its holes, leaving out separate small pieces (the TM)."""
    lab, n = ndimage.label(ndimage.binary_closing(alpha_bool, iterations=2))
    sizes = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
    keep = np.isin(lab, [i + 1 for i, s in enumerate(sizes) if s >= 0.05 * sizes.max()])
    return ndimage.binary_fill_holes(keep)


def tm_box(orig_rgba, rows):
    """(x0, y0, x1, y1) of the original's TM: the logo rows' smaller opaque piece (not the logo), 1-texel margin."""
    m = np.zeros(orig_rgba.shape[:2], bool)
    m[rows[0]:rows[1]] = orig_rgba[rows[0]:rows[1], :, 3] > 0
    lab, n = ndimage.label(m)
    sizes = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
    small = [i + 1 for i in np.argsort(sizes)[::-1][1:] if sizes[i] >= 20]
    assert len(small) == 1, sizes
    ys, xs = np.nonzero(lab == small[0])
    return xs.min() - 1, ys.min() - 1, xs.max() + 2, ys.max() + 2


def fit(orig_rgba, rows):
    """(sx, sy, tx, ty): texture px = user px * s + t, by the best overlap of the non-black parts."""
    o = orig_rgba[rows[0]:rows[1]].astype(np.float32)
    om = (o[..., 3] > 128) & (o[..., :3].sum(2) > 150)
    um = USER.sum(2) > 150
    lab, n = ndimage.label(um)
    sizes = ndimage.sum(np.ones_like(lab), lab, range(1, n + 1))
    ys, xs = np.nonzero(np.isin(lab, [i + 1 for i, s in enumerate(sizes) if s >= 0.002 * um.size]))  # not the dash
    oys, oxs = np.nonzero(main_mask(o[..., 3] > 128) & om)
    sx = (oxs.max() - oxs.min()) / (xs.max() - xs.min())
    sy = (oys.max() - oys.min()) / (ys.max() - ys.min())
    tx, ty = oxs.min() - xs.min() * sx, oys.min() - ys.min() * sy + rows[0]
    up = 4  # score at 4x the texture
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
                        best, bs, moved = tuple(p), s, True
    return best, bs


def place(orig_path, rows, size_out):
    orig = np.asarray(Image.open(orig_path).convert("RGBA"))
    (sx, sy, tx, ty), iou = fit(orig, rows)
    n = orig.shape[0]
    k = size_out / n
    # the art at the output scale: output px = (user px * s + t) * k
    a = (1 / (sx * k), 0, -tx / sx, 0, 1 / (sy * k), -ty / sy)
    art = Image.fromarray(USER.astype(np.uint8)).transform((size_out, size_out), Image.AFFINE, a, Image.BICUBIC)
    inside = Image.new("L", Image.fromarray(USER.astype(np.uint8)).size, 255).transform((size_out, size_out), Image.AFFINE,
                                                                                         a, Image.NEAREST)
    alpha_o = orig[..., 3].astype(np.float32) / 255
    logo_rows = np.zeros_like(alpha_o, bool)
    logo_rows[rows[0]:rows[1]] = True
    keep = main_mask(orig[..., 3] > 128) & logo_rows
    am = np.where(keep, alpha_o, 0)
    big = np.asarray(Image.fromarray((am * 255).astype(np.uint8)).resize((size_out, size_out), Image.BICUBIC)
                     .filter(ImageFilter.GaussianBlur(k * 0.35))).astype(np.float32) / 255
    alpha = np.clip((big - 0.5) * 4 + 0.5, 0, 1)  # a smooth edge about a quarter of an original texel wide
    artn = np.asarray(art).astype(np.float32)
    out = np.dstack([artn, alpha * 255]).clip(0, 255).astype(np.uint8)
    # the TM: the pack's vector TM (Arial Bold outlines, white with the black outline) from the earlier title image,
    # at the original's TM position and size; the art's own white box there is not used
    tm = tm_box(orig, rows)
    src = Image.open(CUR_TITLE).convert("RGBA").crop(tuple(c * S for c in TM_TITLE))
    dst = tuple(int(round(c * k)) for c in tm)
    o = Image.fromarray(out)
    o.alpha_composite(src.resize((dst[2] - dst[0], dst[3] - dst[1]), Image.LANCZOS), (dst[0], dst[1]))
    out = np.asarray(o)
    rlo, rhi = rows[0] * size_out // n, rows[1] * size_out // n
    return out, (sx, sy, tx, ty, iou), (rlo, rhi), orig


OUT.mkdir(parents=True, exist_ok=True)
TM_TITLE = tm_box(np.asarray(Image.open(ORIG / "title_texture_512.png").convert("RGBA")), (56, 322))
print("TM title box", TM_TITLE, "small box", tm_box(np.asarray(Image.open(ORIG / "logo_texture_256.png").convert("RGBA")), (58, 198)))
title, ft, (r0, r1), orig_t = place(ORIG / "title_texture_512.png", (56, 322), 512 * S)
cur = np.asarray(Image.open(CUR_TITLE).convert("RGBA")).copy()
below = np.nonzero(cur[r1:, :, 3].max(1) > 0)[0]
print("title fit sx %.4f sy %.4f tx %.2f ty %.2f IoU %.4f; pack image's next content row %d (logo ends %d)"
      % (*ft, r1 + (below[0] if len(below) else -1), r1))
cur[:r1] = title[:r1]
Image.fromarray(cur).save(OUT / "82e70d572281b2b6.png", optimize=True)
small, fs, _, orig_s = place(ORIG / "logo_texture_256.png", (58, 198), 256 * S)
print("small fit sx %.4f sy %.4f tx %.2f ty %.2f IoU %.4f" % fs)
Image.fromarray(small).save(OUT / "f80aad94a6763834.png", optimize=True)


def on(bgc, rgba):
    im = Image.fromarray(rgba)
    b = Image.new("RGBA", im.size, bgc)
    b.alpha_composite(im)
    return b.convert("RGB")


rows = []
for name, orig, new, crop in (("title", orig_t, cur, (0, 48, 512, 410)), ("small", orig_s, small, (0, 56, 256, 200))):
    k = new.shape[0] // orig.shape[0]
    big_crop = tuple(c * k for c in crop)
    o = on((255, 0, 255, 255), orig).resize((new.shape[1], new.shape[0]), Image.NEAREST).crop(big_crop)
    nm = on((255, 0, 255, 255), new).crop(big_crop)
    edge = np.asarray(Image.fromarray(((new[..., 3] > 127) * 255).astype(np.uint8)).filter(ImageFilter.FIND_EDGES)) > 0
    ov = np.asarray(Image.fromarray(new[..., :3])).copy()
    ov[edge] = (0, 255, 255)
    ov = Image.fromarray(ov).crop(big_crop)
    w = 1600
    for im in (o, nm, ov):
        rows.append(im.resize((w, int(im.height * w / im.width)), Image.LANCZOS))
sheet = Image.new("RGB", (1600, sum(r.height + 8 for r in rows)), "white")
y = 0
for r in rows:
    sheet.paste(r, (0, y))
    y += r.height + 8
sheet.save(HERE / "fit_sheet.jpg", quality=85)
print("sheet", HERE / "fit_sheet.jpg", sheet.size)
