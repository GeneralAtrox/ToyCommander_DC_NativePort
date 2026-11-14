# Block fit: a closed edge as straight lines joined by one true circular arc per corner (a fillet tangent to both
# lines, so every line/arc join is tangent-continuous), or a sharp corner where the edge is sharp. Curved runs (the
# o's and y's bowls, the badge ends) come out as a few arcs meeting tangent to each other (fillets whose tangent
# points meet). Offsets of a fitted shape are exact: every line moves out by w, convex corners' radii grow by w,
# concave corners' shrink by w (sharp when that goes below zero).
#
# A shape: dict(lines=[(c, d)], radii=[r per corner], sharp=[bool]); corner k joins line k-1 to line k.
import math
import numpy as np
from scipy import ndimage
from scipy.spatial import cKDTree

R_MIN = 1.5          # art px: a fitted corner radius below this is a sharp corner (smaller radii are edge noise)
SHARP_MIN = 20.0     # degrees: a sharp corner must turn at least this much; smaller turns always get an arc
MERGE_TURN = 2.0     # degrees: lines meeting at less than this are one line
INLIER = 0.75        # art px: points this close to a line belong to its straight run
SPLIT_ERR = 1.5      # art px: a run whose points are farther than this from the fit gets another corner


def unit(v):
    return v / max(1e-12, float(np.hypot(*v)))


def perp(d):
    return np.array([-d[1], d[0]])


def cross(a, b):
    return float(a[0] * b[1] - a[1] * b[0])


def resample(P, step=0.5):
    Q = np.vstack([P, P[:1]])
    s = np.r_[0, np.cumsum(np.hypot(*np.diff(Q, axis=0).T))]
    n = max(8, int(s[-1] / step))
    t = np.linspace(0, s[-1], n, endpoint=False)
    return np.c_[np.interp(t, s, Q[:, 0]), np.interp(t, s, Q[:, 1])]


def signed_area(P):
    x, y = P[:, 0], P[:, 1]
    return 0.5 * float(np.sum(x * np.roll(y, -1) - np.roll(x, -1) * y))


def dp_closed(P, tol):
    """Douglas-Peucker vertex indices of a closed polyline."""
    n = len(P)
    i0 = int(np.argmax(np.hypot(*(P - P.mean(0)).T)))
    i1 = (i0 + int(np.argmax(np.hypot(*(np.roll(P, -i0, 0) - P[i0]).T)))) % n
    keep = {i0, i1}

    def rec(a, b):            # indices a..b going forward (b may be < a: wraps)
        idx = np.arange(a, a + ((b - a) % n) + 1) % n
        if len(idx) < 3:
            return
        p, q = P[idx[0]], P[idx[-1]]
        d = q - p
        L = np.hypot(*d)
        dist = np.abs(cross_rows(d, P[idx] - p)) / L if L > 1e-9 else np.hypot(*(P[idx] - p).T)
        k = int(np.argmax(dist))
        if dist[k] > tol:
            keep.add(int(idx[k]))
            rec(a, int(idx[k]))
            rec(int(idx[k]), b)
    rec(i0, i1)
    rec(i1, i0)
    return sorted(keep)


def cross_rows(d, V):
    return d[0] * V[:, 1] - d[1] * V[:, 0]


def seg_idx(v, k, n):
    a, b = v[k], v[(k + 1) % len(v)]
    return np.arange(a, a + ((b - a) % n or n) + 1) % n


def fit_line(pts, a, b):
    """The straight run of a segment's points: the line most of them lie within INLIER of (tried from the chord,
    the middle half's fit and pairs of points), refined by least squares on those points."""
    d0 = unit(b - a)
    cands = [((a + b) / 2, d0)]
    m = len(pts)
    if m >= 4:
        q = pts[m // 4: m - m // 4]
        c = q.mean(0)
        vt = np.linalg.svd(q - c)[2][0]
        cands.append((c, unit(vt if np.dot(vt, d0) >= 0 else -vt)))
        rng = np.random.default_rng(m)
        for _ in range(40):
            i, j = sorted(rng.choice(m, 2, replace=False))
            if j - i >= m // 3 and np.hypot(*(pts[j] - pts[i])) > 1:
                cands.append(((pts[i] + pts[j]) / 2, unit(pts[j] - pts[i])))
    best = max(cands, key=lambda cd: int((np.abs(cross_rows(cd[1], pts - cd[0])) < INLIER).sum()))
    c, d = best
    for _ in range(4):
        inl = np.abs(cross_rows(d, pts - c)) < INLIER
        if inl.sum() < 3:
            break
        q = pts[inl]
        c = q.mean(0)
        vt = np.linalg.svd(q - c)[2][0]
        d = unit(vt if np.dot(vt, d0) >= 0 else -vt)
    return c, d


def meet(l1, l2, fallback):
    (c1, d1), (c2, d2) = l1, l2
    den = cross(d1, d2)
    if abs(den) < 1e-6:
        return np.asarray(fallback, float)
    t = cross(c2 - c1, d2) / den
    return c1 + d1 * t


def turn(d1, d2):
    return math.atan2(cross(d1, d2), float(np.dot(d1, d2)))


def fillet(X, d1, d2, th, r):
    """Tangent points and centre of the arc of radius r turning th at corner X between directions d1 and d2."""
    dt = r * math.tan(abs(th) / 2)
    T1, T2 = X - d1 * dt, X + d2 * dt
    C = T1 + perp(d1) * (r if th > 0 else -r)
    return T1, T2, C, dt


def dist_seg(P, a, b):
    d = b - a
    L2 = float(np.dot(d, d))
    t = np.clip(((P - a) @ d) / L2, 0, 1) if L2 > 1e-12 else np.zeros(len(P))
    return np.hypot(*(P - (a + t[:, None] * d)).T)


def dist_corner(P, X, d1, d2, th, r, la, lb):
    if r <= 0:
        return np.minimum(dist_seg(P, X - d1 * la, X), dist_seg(P, X, X + d2 * lb))
    T1, T2, C, dt = fillet(X, d1, d2, th, r)
    a = T1 - C
    V = P - C
    phi = np.arctan2(cross_rows(a, V), V @ a)
    ins = (phi >= 0) & (phi <= th) if th > 0 else (phi <= 0) & (phi >= th)
    da = np.where(ins, np.abs(np.hypot(*V.T) - r), np.minimum(np.hypot(*(P - T1).T), np.hypot(*(P - T2).T)))
    return np.minimum.reduce([da, dist_seg(P, X - d1 * max(la, dt), T1), dist_seg(P, T2, X + d2 * max(lb, dt))])


def corners(lines, P_fallback):
    n = len(lines)
    X = [meet(lines[k - 1], lines[k], P_fallback[k]) for k in range(n)]
    th = [turn(lines[k - 1][1], lines[k][1]) for k in range(n)]
    L = [float(np.dot(X[(k + 1) % n] - X[k], lines[k][1])) for k in range(n)]   # line k's length, corner to corner
    return X, th, L


def settle(lines, radii, sharp, X, th, L):
    """Fillets of neighbouring corners never overlap: where they would, both shrink until their tangent points meet
    (the line between them has no length, and the two arcs join tangent to each other)."""
    n = len(lines)
    radii = list(radii)
    for _ in range(50):
        moved = False
        for k in range(n):
            a, b = k, (k + 1) % n            # corners at either end of line k
            da = radii[a] * math.tan(abs(th[a]) / 2)
            db = radii[b] * math.tan(abs(th[b]) / 2)
            if da + db > L[k] + 1e-9 and da + db > 0:
                f = max(0.0, L[k]) / (da + db)
                radii[a] *= f
                radii[b] *= f
                moved = True
        if not moved:
            break
    return radii


_LC, _RC = {}, {}      # caches per fit: line per run (its two vertices), radius per corner (its five vertices)


def build(P, v, fixed=False, P0=None):
    """The shape on vertex indices v of the edge: one line per run, one arc (or a sharp corner) per corner. P (the
    lightly smoothed edge) places the vertices; P0 (the edge itself) fits the lines and radii. Returns (shape, v),
    v after merging one-line runs and dropping vanished lines."""
    P0 = P if P0 is None else P0
    n = len(P)
    while True:
        m = len(v)
        lines = []
        for k in range(m):
            key = (v[k], v[(k + 1) % m])
            if key not in _LC:
                _LC[key] = fit_line(P0[seg_idx(v, k, n)], P[v[k]], P[v[(k + 1) % m]])
            lines.append(_LC[key])
        X, th, L = corners(lines, [P[i] for i in v])
        bad = [k for k in range(m) if abs(math.degrees(th[k])) < MERGE_TURN and not fixed]
        neg = [k for k in range(m) if L[k] <= 0.05]
        if (bad or neg) and m > 3:
            if bad:
                v = [i for j, i in enumerate(v) if j != bad[0]]
            else:
                k = neg[0]
                a, b = v[k], v[(k + 1) % m]
                mid = (a + ((b - a) % n) // 2) % n
                v = sorted(set([i for j, i in enumerate(v) if j not in (k, (k + 1) % m)] + [mid]))
            continue
        break
    radii, sharp = [], []
    for k in range(m):
        key = tuple(v[(k + j) % m] for j in (-2, -1, 0, 1, 2))
        if key not in _RC:
            lo = v[k - 1] + ((v[k] - v[k - 1]) % n) // 2
            hi = v[k] + ((v[(k + 1) % m] - v[k]) % n) // 2
            win = P0[np.arange(lo, lo + ((hi - lo) % n) + 1) % n]
            _RC[key] = corner_radius(win, X[k], lines[k - 1][1], lines[k][1], th[k], max(L[k - 1], 0.0), max(L[k], 0.0))
        radii.append(_RC[key])
        sharp.append(_RC[key] == 0)
    radii = settle(lines, radii, sharp, X, th, L)
    return {"lines": lines, "radii": radii, "sharp": sharp}, v


def corner_radius(win, X, d1, d2, th, la, lb):
    """The corner's arc radius (0: sharp) that fits the corner's points best; sharp only when sharp fits about as
    well and the corner turns at least SHARP_MIN."""
    t = abs(th)
    rmax = min(la, lb) / max(1e-6, math.tan(t / 2)) if t > 1e-3 else 0
    f = lambda r: float(np.mean(dist_corner(win, X, d1, d2, th, r, la, lb) ** 2))
    if rmax <= R_MIN:
        return 0.0 if math.degrees(t) >= SHARP_MIN else max(0.0, rmax)
    cand = np.geomspace(R_MIN, rmax, 16)
    err = [f(r) for r in cand]
    j = int(np.argmin(err))
    lo, hi = cand[max(0, j - 1)], cand[min(len(cand) - 1, j + 1)]
    for _ in range(12):                         # golden-section between the neighbours
        m1, m2 = lo + 0.382 * (hi - lo), lo + 0.618 * (hi - lo)
        if f(m1) < f(m2):
            hi = m2
        else:
            lo = m1
    r = (lo + hi) / 2
    if math.degrees(t) >= SHARP_MIN and f(0.0) <= f(r) * 1.3 + 0.01:
        return 0.0
    return float(r)


def ok(e):
    return e.max() <= SPLIT_ERR and np.percentile(e, 95) <= 0.9


def fit_loop(P_raw, dp_tol=1.0, n_lines=None, smooth=1.0):
    """P_raw: a closed edge (art px). Returns the shape, and its per-point error on P_raw. Corners come from
    Douglas-Peucker, more are added where the fit is off by over SPLIT_ERR, then every corner the fit can do
    without is taken out again (so a rounded corner is one arc, a straight run one line)."""
    _LC.clear()
    _RC.clear()
    P0 = resample(P_raw, 0.5)
    P = ndimage.gaussian_filter1d(P0, smooth * 2, axis=0, mode="wrap") if smooth else P0
    n = len(P)
    if n_lines:
        for tol in np.arange(1.0, 12.0, 0.25):
            v = dp_closed(P, tol)
            if len(v) <= n_lines:
                break
        assert len(v) == n_lines, (len(v), n_lines)
        shape, v = build(P, v, True, P0)
        return shape, error(shape, P_raw)
    v = dp_closed(P, dp_tol)
    for it in range(60):
        shape, v = build(P, v, False, P0)
        e = error(shape, P0)
        add = []
        for k in range(len(v)):
            idx = seg_idx(v, k, n)[2:-2]
            if len(idx) and e[idx].max() > SPLIT_ERR:
                add.append(int(idx[np.argmax(e[idx])]))
        if not add:
            break
        v = sorted(set(v) | set(add))
    for sweep in range(3):
        removed = False
        k = 0
        while k < len(v) and len(v) > 3:
            trial = v[:k] + v[k + 1:]
            s2, v2 = build(P, trial, False, P0)
            if ok(error(s2, P0)):
                shape, v, removed = s2, v2, True
            else:
                k += 1
        if not removed:
            break
    return shape, error(shape, P_raw)


def prims(shape):
    """The loop as primitives: ('L', p0, p1) and ('A', C, r, T1, T2, sweep); plus the deliberate (sharp) corners."""
    lines, radii = shape["lines"], shape["radii"]
    n = len(lines)
    X, th, L = corners(lines, [lines[k][0] for k in range(n)])
    ends = []
    for k in range(n):
        if radii[k] > 0:
            T1, T2, C, _ = fillet(X[k], lines[k - 1][1], lines[k][1], th[k], radii[k])
            ends.append((T1, T2, C))
        else:
            ends.append((X[k], X[k], None))
    out, corner = [], []
    for k in range(n):
        T1, T2, C = ends[k]
        if C is not None:
            out.append(('A', C, radii[k], T1, T2, th[k]))
        else:
            corner.append(len(out))           # a sharp corner: the join before the next primitive
        nxt = ends[(k + 1) % n][0]
        if np.hypot(*(nxt - T2)) > 1e-6:
            out.append(('L', T2, nxt))
    return out, corner


def arc_cubics(C, r, T1, sweep):
    k = max(1, int(math.ceil(abs(sweep) / (math.pi / 2) - 1e-9)))
    a0 = math.atan2(T1[1] - C[1], T1[0] - C[0])
    step = sweep / k
    h = 4 / 3 * math.tan(step / 4)
    cmds = []
    for i in range(k):
        b0, b1 = a0 + i * step, a0 + (i + 1) * step
        p0 = C + r * np.array([math.cos(b0), math.sin(b0)])
        p3 = C + r * np.array([math.cos(b1), math.sin(b1)])
        p1 = p0 + h * r * np.array([-math.sin(b0), math.cos(b0)])
        p2 = p3 - h * r * np.array([-math.sin(b1), math.cos(b1)])
        cmds.append(('C', *p1, *p2, *p3))
    return cmds


def to_cmds(shape):
    """Geometry commands (M/L/C/Z) of the loop, and its arcs [(centre, radius)]."""
    pr, _ = prims(shape)
    start = pr[0][1] if pr[0][0] == 'L' else pr[0][3]
    cmds, arcs = [('M', *start)], []
    for p in pr:
        if p[0] == 'L':
            cmds.append(('L', *p[2]))
        else:
            cmds += arc_cubics(p[1], p[2], p[3], p[5])
            arcs.append((p[1], p[2]))
    return cmds, arcs


def sample(shape, step=0.1):
    pts = []
    pr = prims(shape)[0]
    total = sum(np.hypot(*(p[2] - p[1])) if p[0] == 'L' else abs(p[5]) * p[2] for p in pr)
    step = max(step, total / 60000)          # a degenerate trial (lines meeting far off) stays cheap to measure
    for p in pr:
        if p[0] == 'L':
            m = max(2, int(np.hypot(*(p[2] - p[1])) / step))
            t = np.linspace(0, 1, m)[:, None]
            pts.append(p[1] + t * (p[2] - p[1]))
        else:
            C, r, T1, _, sw = p[1:]
            a0 = math.atan2(T1[1] - C[1], T1[0] - C[0])
            m = max(2, int(abs(sw) * r / step))
            a = a0 + np.linspace(0, sw, m)
            pts.append(C + r * np.c_[np.cos(a), np.sin(a)])
    return np.vstack(pts)


def error(shape, P):
    return cKDTree(sample(shape)).query(P)[0]


def joins(shape):
    """Change of tangent angle (degrees) at every join, and whether the join is a deliberate (sharp) corner."""
    pr, corner = prims(shape)
    out = []
    for i, p in enumerate(pr):
        q = pr[(i + 1) % len(pr)]
        out.append((tang(p, end=True), tang(q, end=False), (i + 1) % len(pr) in corner or (i + 1) in corner))
    res = []
    for ta, tb, deliberate in out:
        res.append((abs(math.degrees(turn(ta, tb))), deliberate))
    return res


SPUR_DEG = 30.0       # an outline vertex whose two edges meet at less than this is a spur


def spurs(shape, short=3.0):
    """Spurs: convex corners (pointing out of the shape) where the two edges meet at under SPUR_DEG (a turn over
    180 - SPUR_DEG), and needles made of two convex corners with under `short` art px of line between them whose edges meet at under it.
    [(x, y, angle_deg)]."""
    lines = shape["lines"]
    n = len(lines)
    X, th, L = corners(lines, [lines[k][0] for k in range(n)])
    out = []
    sgn = 1.0 if sum(th) > 0 else -1.0       # a corner turning the loop's own way points out (convex)
    for k in range(n):
        if th[k] * sgn > 0 and 180 - abs(math.degrees(th[k])) < SPUR_DEG:
            out.append((round(float(X[k][0]), 1), round(float(X[k][1]), 1), round(180 - abs(math.degrees(th[k])), 1)))
        k2 = (k + 1) % n
        if L[k] < short and th[k] * sgn > 0 and th[k2] * sgn > 0 and 180 - abs(math.degrees(th[k] + th[k2])) < SPUR_DEG:
            out.append((round(float(X[k][0]), 1), round(float(X[k][1]), 1), round(180 - abs(math.degrees(th[k] + th[k2])), 1)))
    return out


def tang(p, end):
    if p[0] == 'L':
        return unit(p[2] - p[1])
    C, r, T1, T2, sw = p[1:]
    q = T2 if end else T1
    t = perp(unit(q - C))
    return t if sw > 0 else -t


def counts(shape):
    pr, corner = prims(shape)
    return sum(p[0] == 'L' for p in pr), sum(p[0] == 'A' for p in pr), len(corner)


def offset(shape, w):
    """The shape grown by w (art px; outward), exactly: lines moved out, convex radii + w, concave radii - w."""
    lines, radii = shape["lines"], shape["radii"]
    n = len(lines)
    X, th, _ = corners(lines, [lines[k][0] for k in range(n)])
    total = sum(th)
    out_n = -1.0 if total > 0 else 1.0       # interior is left of travel when the loop turns left
    nl = [(c + perp(d) * out_n * w, d) for c, d in lines]
    nr = []
    for k in range(n):
        convex = (th[k] > 0) == (total > 0)
        nr.append(radii[k] + w if convex else max(0.0, radii[k] - w))
    # lines that vanish (a concave run shorter than the offset) drop out
    for _ in range(n):
        X2, th2, L2 = corners(nl, [c for c, _ in nl])
        neg = [k for k in range(len(nl)) if L2[k] <= 0]
        if not neg or len(nl) <= 3:
            break
        k = neg[0]
        nl.pop(k)
        nr.pop(k)
        # the corner between the neighbours keeps the bigger radius of the two it replaces
        if k < len(nr):
            pass
    X2, th2, L2 = corners(nl, [c for c, _ in nl])
    nr = settle(nl, nr, None, X2, th2, L2)
    return {"lines": nl, "radii": nr, "sharp": [r == 0 for r in nr]}
