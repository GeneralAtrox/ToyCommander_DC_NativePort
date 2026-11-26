/* fsca_c0_fast: fsca_c0 (../fsca_c0.c) with its scoring kernel replaced by a vectorised one (see README.md here).
 *
 * Everything else (input, datapath, picks, report, timing) is the baseline's code unchanged, so the output file must
 * hash the same. The kernel is chosen at build time:
 *   KERNEL_ASM defined: fsca_score_asm in fsca_kernel.asm (hand-written AVX2);
 *   otherwise:          score_simd below, the same algorithm in C with AVX2 intrinsics.
 * score_cand (the baseline's scalar kernel) stays as the reference: --verify reruns every item with it and requires
 * the 24 scores of every (segment, candidate) to be identical, not just the report.
 *
 *     fsca_c0_fast INPUT OUTPUT [--threads N] [--bench] [--reps K] [--verify]
 */
#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
#include <intrin.h>
#include <immintrin.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(lib, "bcrypt")

typedef long long i64;
typedef unsigned int u32;

enum { N_ANG = 65536, N_NODE = 17, N_SEG = 15, N_PER = 4096, N_OUT = 3, N_MET = 8, N_SCORE = N_OUT * N_MET };
enum { MAX_THREADS = 64, MAX_SPAN = 65536, REPORT_CAP = 1 << 16 };
enum { MAXABS, MAXULP, SSE, SUMABS, BIAS, NCR_RN, NCR_RZ, NFAITH };
static const char *const OUT_NAMES[N_OUT] = { "V", "RN", "RZ" };
static const char *const MET_NAMES[N_MET] = { "maxabs", "maxulp", "sse", "sumabs", "bias", "ncrRN", "ncrRZ",
                                              "nfaith" };

/* Fixed inputs. */
static i64 g_k, g_kc, g_span, g_e[N_NODE], g_l[N_NODE], g_q[N_NODE], g_c0[N_NODE], g_base[N_NODE];
static i64 g_xsin[N_ANG];      /* |sin(2 pi a / 65536)| in units of 2^-34 */
static u32 g_table[N_ANG];     /* reference sin table, float32 bits */
static char g_input_hash[65];

/* Derived per angle, and per segment entry (segment s holds node m = s + 1). */
static i64 g_rest[N_ANG];
static int g_m[N_ANG];
static i64 g_seg_r[N_SEG][N_PER], g_seg_x[N_SEG][N_PER], g_seg_rn[N_SEG][N_PER], g_seg_rz[N_SEG][N_PER];
static int g_seg_px[N_SEG][N_PER];   /* floor(log2(x)) of the true value, x in units of 2^-34 */
static i64 g_ncand;
static i64 *g_scores;                /* [segment][candidate][N_SCORE] */

/* The vector kernels' per-segment layout (offsets fixed: fsca_kernel.asm uses them as constants). */
typedef struct {
    int r[N_PER];          /* rest of the datapath, C0 = 0 */
    int xl[N_PER];         /* x mod 2^32: e = 256*o - x is exact in a dword since |e| < 2^22 */
    float scale[N_PER];    /* 2^(34 - px) */
    short drn[N_PER];      /* RN24(x) - x: y == RN24(x) iff e == drn */
    short drz[N_PER];      /* RZ24(x) - x */
    short thr[N_PER];      /* 2^(px - 23): faithful iff |e| < thr */
} Seg;
typedef char seg_offsets_match_fsca_kernel_asm[(offsetof(Seg, xl) == 16384 && offsetof(Seg, scale) == 32768 &&
                                                offsetof(Seg, drn) == 49152 && offsetof(Seg, drz) == 57344 &&
                                                offsetof(Seg, thr) == 65536) ? 1 : -1];
static __declspec(align(64)) Seg g_seg[N_SEG];
static __declspec(align(64)) int g_scratch[MAX_THREADS][2 * N_PER];   /* per thread: RN(o), RZ(o) */
static i64 *g_out;                   /* where the search writes: g_scores, or the reference copy under --verify */
static int g_use_ref;                /* 1: score with score_cand (the --verify rerun) */
void fsca_score_asm(const Seg *seg, i64 c0, i64 *sc, int *scratch);

static void die(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fputs("fsca_c0: ", stderr);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    exit(2);
}

/* SHA-256 of a buffer as lowercase hex, through the Windows CNG one-shot hash. */
static void sha256_hex(const void *data, size_t n, char hex[65])
{
    unsigned char d[32];
    int i;
    if (n > 0xffffffffu || BCryptHash(BCRYPT_SHA256_ALG_HANDLE, NULL, 0, (PUCHAR)data, (ULONG)n, d, 32) < 0)
        die("sha256 failed");
    for (i = 0; i < 32; i++) sprintf(hex + 2 * i, "%02x", d[i]);
}

/* ---- input: whitespace-separated tokens, keywords in a fixed order ---- */
static const char *next_tok(char *start)
{
    const char *t = strtok(start, " \t\r\n");
    if (!t) die("input ends early");
    return t;
}

static void expect(const char *kw)
{
    const char *t = next_tok(NULL);
    if (strcmp(t, kw)) die("input: expected '%s', got '%s'", kw, t);
}

static i64 next_int(int base)
{
    const char *t = next_tok(NULL);
    char *end;
    i64 v = strtoll(t, &end, base);
    if (end == t || *end) die("input: bad number '%s'", t);
    return v;
}

static void read_words(const char *kw, i64 *dst, int n)
{
    int i;
    expect(kw);
    for (i = 0; i < n; i++) dst[i] = next_int(10);
}

static void load_input(const char *path)
{
    FILE *f = fopen(path, "rb");
    char *buf;
    long size;
    int i;
    if (!f) die("cannot open %s", path);
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = (char *)malloc((size_t)size + 1);
    if (!buf || fread(buf, 1, (size_t)size, f) != (size_t)size) die("cannot read %s", path);
    fclose(f);
    sha256_hex(buf, (size_t)size, g_input_hash);
    buf[size] = 0;
    if (strcmp(next_tok(buf), "fsca_c0_input")) die("%s is not an fsca_c0 input file", path);
    expect("1");
    read_words("K", &g_k, 1);
    read_words("KC", &g_kc, 1);
    read_words("span", &g_span, 1);
    read_words("E", g_e, N_NODE);
    read_words("L", g_l, N_NODE);
    read_words("Q", g_q, N_NODE);
    read_words("C0", g_c0, N_NODE);
    read_words("base", g_base, N_NODE);
    read_words("xsin", g_xsin, N_ANG);
    expect("table");
    for (i = 0; i < N_ANG; i++) g_table[i] = (u32)next_int(16);
    expect("end");
    free(buf);
    if (g_span < 0 || g_span > MAX_SPAN) die("span must be 0..%d", MAX_SPAN);
    g_ncand = 2 * g_span + 1;
}

/* ---- datapath ---- */
static i64 asr(i64 x, int n) { return x >= 0 ? x >> n : ~(~x >> n); }

/* Sign-magnitude shift: truncates toward zero. */
static i64 sm(i64 p, int u) { return p >= 0 ? p >> u : -(~p >> u); }

static int ilog2(i64 v)
{
    unsigned long idx;
    _BitScanReverse64(&idx, (unsigned long long)v);
    return (int)idx;
}

/* Truncated Booth radix-4 multiply: the low 18 bits of rec as 9 signed digits, the low 16 bits of each partial row
 * dropped, then the two carry corrections. */
static i64 arr(i64 rec, i64 mul)
{
    i64 lo = rec & 0x3ffff, slo = (lo & 0x20000) ? lo - 0x40000 : lo;
    i64 total = (rec - slo) * mul, bits = lo << 1;
    int m15 = 0, p16 = 0, k;
    for (k = 0; k < 9; k++) {
        i64 d = (bits & 1) + ((bits >> 1) & 1) - 2 * ((bits >> 2) & 1);
        i64 mag = (d < 0 ? -d : d) * mul;
        i64 row = (d < 0 ? ~mag : mag) * ((i64)1 << (2 * k));
        bits >>= 2;
        total += asr(row, 16) * 65536;
        if (k < 3) m15 += (int)(asr(row, 15) & 1);
        if (k >= 6) p16 ^= (int)(asr(row, 16) & 1);
    }
    if (m15 >= 2) total += 65536;
    if (p16) total -= 65536;
    return total;
}

/* The datapath for angle a with C0 = 0, before the quadrant negation; *m gets the node's ROM index. */
static i64 rest_of(int a, int *m)
{
    int node = ((a + 512) >> 10) & 63, r = node & 15, quad = node >> 4, swap = quad & 1;
    int mm = swap ? 16 - r : r, x = 16 - mm;
    i64 dx = (i64)(((a + 512) & 1023) - 512) * 8192;
    i64 sq = asr(arr(dx, dx) + g_k, 23);
    i64 t1 = sm(arr(g_l[x], dx) + g_k, 23 + (int)g_e[x]);
    i64 a3 = asr(arr(sq, dx) + g_k, 23);
    i64 t3 = sm(arr(g_q[x] * 32, a3) + g_k, 26);
    i64 i1 = asr(arr(g_kc, dx) + g_k, 23);
    i64 j = asr(arr(dx, i1) + g_k, 23);
    i64 t2 = sm(arr(g_l[mm], j) + g_k, 27 + (int)g_e[mm]);
    *m = mm;
    return (swap ? t3 - t1 : t1 - t3) - t2;
}

/* Rounds v > 0 to 24 significant bits, keeping its scale: *rn to nearest even, *rz toward zero. */
static void round24(i64 v, i64 *rn, i64 *rz)
{
    int sh = ilog2(v) - 23;
    i64 q = sh > 0 ? v >> sh : v, rem = sh > 0 ? v - (q << sh) : 0, half = sh > 0 ? (i64)1 << (sh - 1) : 1;
    if (sh < 0) sh = 0;
    *rz = q << sh;
    *rn = (q + (rem > half || (rem == half && (q & 1)))) << sh;
}

/* float32 bits of v * 2^-26, round to nearest even (zero gives +0). */
static u32 f32_bits(i64 v)
{
    i64 mag = v < 0 ? -v : v, rn, rz;
    int p, sh;
    if (!mag) return 0;
    round24(mag, &rn, &rz);
    p = ilog2(rn);
    sh = p - 23;
    return ((u32)(v < 0) << 31) | ((u32)(127 - 26 + p) << 23) | ((u32)(sh > 0 ? rn >> sh : rn << -sh) & 0x7fffff);
}

/* Fills g_seg and checks the bounds that make the 32-bit vector kernels exact: o in [2^8, 2^31) and |e| < 2^22 for
 * all three outputs. o, RN(o) and RZ(o) are nondecreasing in C0, so e is extreme at the lowest and highest candidate. */
static void precompute_seg(void)
{
    int s, i, k, end;
    for (s = 0; s < N_SEG; s++)
        for (i = 0; i < N_PER; i++) {
            Seg *g = &g_seg[s];
            i64 r = g_seg_r[s][i], x = g_seg_x[s][i];
            int px = g_seg_px[s][i];
            for (end = 0; end < 2; end++) {
                i64 o[N_OUT];
                o[0] = g_base[s + 1] + (end ? g_span : -g_span) + r;
                if (o[0] < 256 || o[0] >= ((i64)1 << 31)) die("vector kernel: o out of range (node %d)", s + 1);
                round24(o[0], &o[1], &o[2]);
                for (k = 0; k < N_OUT; k++) {
                    i64 e = o[k] * 256 - x;
                    if (e <= -((i64)1 << 22) || e >= ((i64)1 << 22)) die("vector kernel: |e| >= 2^22 (node %d)", s + 1);
                }
            }
            g->r[i] = (int)r;
            g->xl[i] = (int)(u32)x;
            g->scale[i] = (float)((i64)1 << (34 - px));
            g->drn[i] = (short)(g_seg_rn[s][i] - x);
            g->drz[i] = (short)(g_seg_rz[s][i] - x);
            g->thr[i] = (short)(1 << (px - 23));
            if (g->drn[i] != g_seg_rn[s][i] - x || g->drz[i] != g_seg_rz[s][i] - x) die("vector kernel: drn/drz range");
        }
}

static void precompute(void)
{
    int fill[N_SEG] = { 0 }, a, s, i;
    for (a = 0; a < N_ANG; a++) {
        g_rest[a] = rest_of(a, &g_m[a]);
        s = g_m[a] - 1;
        if (s < 0 || s >= N_SEG) continue;
        if (fill[s] == N_PER) die("node %d has more than %d angles", g_m[a], N_PER);
        i = fill[s]++;
        g_seg_r[s][i] = g_rest[a];
        g_seg_x[s][i] = g_xsin[a];
        if (g_xsin[a] <= 0 || (g_seg_px[s][i] = ilog2(g_xsin[a])) < 23 || g_seg_px[s][i] > 34)
            die("xsin[%d] out of range", a);
        round24(g_xsin[a], &g_seg_rn[s][i], &g_seg_rz[s][i]);
        if (g_base[s + 1] - g_span + g_rest[a] <= 0) die("span too large: |V| reaches 0 at angle %d", a);
    }
    for (s = 0; s < N_SEG; s++)
        if (fill[s] != N_PER) die("node %d has %d angles", s + 1, fill[s]);
    precompute_seg();
}

/* ---- search ---- */
static void score_cand(int s, i64 c0, i64 *sc)
{
    const i64 *r = g_seg_r[s], *x = g_seg_x[s], *rn = g_seg_rn[s], *rz = g_seg_rz[s];
    const int *px = g_seg_px[s];
    i64 o[N_OUT];
    int i, k;
    memset(sc, 0, N_SCORE * sizeof *sc);
    for (i = 0; i < N_PER; i++) {
        o[0] = c0 + r[i];
        round24(o[0], &o[1], &o[2]);
        for (k = 0; k < N_OUT; k++) {
            i64 *t = sc + k * N_MET, y = o[k] * 256, e = y - x[i], ae = e < 0 ? -e : e, au = ae << (34 - px[i]);
            if (ae > t[MAXABS]) t[MAXABS] = ae;
            if (au > t[MAXULP]) t[MAXULP] = au;
            t[SSE] += e * e, t[SUMABS] += ae, t[BIAS] += e;
            t[NCR_RN] -= y == rn[i], t[NCR_RZ] -= y == rz[i], t[NFAITH] -= ae < ((i64)1 << (px[i] - 23));
        }
    }
    for (k = 0; k < N_OUT; k++)
        if (sc[k * N_MET + BIAS] < 0) sc[k * N_MET + BIAS] = -sc[k * N_MET + BIAS];
}

/* score_cand's algorithm, 8 angles per step in 32-bit AVX2 lanes (the C twin of fsca_kernel.asm, op for op). */
#define SIMD_METRICS(o)                                                                                      \
    do {                                                                                                     \
        __m256i e_ = _mm256_sub_epi32(_mm256_slli_epi32(o, 8), _mm256_load_si256((const __m256i *)(g->xl + i))); \
        __m256i ae_ = _mm256_abs_epi32(e_);                                                                  \
        mabs = _mm256_max_epi32(mabs, ae_);                                                                  \
        mulp = _mm256_max_ps(mulp, _mm256_mul_ps(_mm256_cvtepi32_ps(ae_), _mm256_load_ps(g->scale + i)));     \
        sse = _mm256_add_epi64(sse, _mm256_mul_epi32(e_, e_));                                               \
        sse = _mm256_add_epi64(sse, _mm256_mul_epi32(_mm256_srli_epi64(e_, 32), _mm256_srli_epi64(e_, 32)));  \
        sabs = _mm256_add_epi32(sabs, ae_);                                                                  \
        bias = _mm256_add_epi32(bias, e_);                                                                   \
        nrn = _mm256_add_epi32(nrn, _mm256_cmpeq_epi32(e_, _mm256_cvtepi16_epi32(_mm_load_si128((const __m128i *)(g->drn + i))))); \
        nrz = _mm256_add_epi32(nrz, _mm256_cmpeq_epi32(e_, _mm256_cvtepi16_epi32(_mm_load_si128((const __m128i *)(g->drz + i))))); \
        nf = _mm256_add_epi32(nf, _mm256_cmpgt_epi32(_mm256_cvtepi16_epi32(_mm_load_si128((const __m128i *)(g->thr + i))), ae_)); \
    } while (0)

static i64 hsum_d(__m256i v)
{
    __m256i q = _mm256_add_epi64(_mm256_cvtepi32_epi64(_mm256_castsi256_si128(v)),
                                 _mm256_cvtepi32_epi64(_mm256_extracti128_si256(v, 1)));
    __m128i h = _mm_add_epi64(_mm256_castsi256_si128(q), _mm256_extracti128_si256(q, 1));
    return _mm_cvtsi128_si64(_mm_add_epi64(h, _mm_unpackhi_epi64(h, h)));
}

static void simd_reduce(i64 *t, __m256i mabs, __m256 mulp, __m256i sse, __m256i sabs, __m256i bias, __m256i nrn,
                        __m256i nrz, __m256i nf)
{
    __m128i m = _mm_max_epi32(_mm256_castsi256_si128(mabs), _mm256_extracti128_si256(mabs, 1));
    __m128 u = _mm_max_ps(_mm256_castps256_ps128(mulp), _mm256_extractf128_ps(mulp, 1));
    __m128i s = _mm_add_epi64(_mm256_castsi256_si128(sse), _mm256_extracti128_si256(sse, 1));
    m = _mm_max_epi32(m, _mm_shuffle_epi32(m, 0x4e));
    m = _mm_max_epi32(m, _mm_shuffle_epi32(m, 0xb1));
    u = _mm_max_ps(u, _mm_permute_ps(u, 0x4e));
    u = _mm_max_ps(u, _mm_permute_ps(u, 0xb1));
    t[MAXABS] = _mm_cvtsi128_si32(m);
    t[MAXULP] = _mm_cvttss_si64(u);
    t[SSE] = _mm_cvtsi128_si64(_mm_add_epi64(s, _mm_unpackhi_epi64(s, s)));
    t[SUMABS] = hsum_d(sabs);
    t[BIAS] = hsum_d(bias);
    if (t[BIAS] < 0) t[BIAS] = -t[BIAS];
    t[NCR_RN] = hsum_d(nrn), t[NCR_RZ] = hsum_d(nrz), t[NFAITH] = hsum_d(nf);
}

static void score_simd(const Seg *g, i64 c0, i64 *sc, int *scr)
{
    const __m256i c0v = _mm256_set1_epi32((int)c0), one = _mm256_set1_epi32(1);
    const __m256i lo8 = _mm256_set1_epi32((int)0xffffff00), b150 = _mm256_set1_epi32(150);
    int pass, i;
    for (pass = 0; pass < N_OUT; pass++) {
        __m256i mabs = _mm256_setzero_si256(), sse = mabs, sabs = mabs, bias = mabs, nrn = mabs, nrz = mabs, nf = mabs;
        __m256 mulp = _mm256_setzero_ps();
        for (i = 0; i < N_PER; i += 8) {
            __m256i o;
            if (pass == 0) {
                __m256i sh, q, rz, rem, half, up;
                o = _mm256_add_epi32(c0v, _mm256_load_si256((const __m256i *)(g->r + i)));
                sh = _mm256_srli_epi32(_mm256_castps_si256(_mm256_cvtepi32_ps(_mm256_and_si256(o, lo8))), 23);
                sh = _mm256_max_epi32(_mm256_sub_epi32(sh, b150), _mm256_setzero_si256());
                q = _mm256_srlv_epi32(o, sh);
                rz = _mm256_sllv_epi32(q, sh);
                rem = _mm256_sub_epi32(o, rz);
                half = _mm256_max_epi32(_mm256_srli_epi32(_mm256_sllv_epi32(one, sh), 1), one);
                up = _mm256_or_si256(_mm256_cmpgt_epi32(rem, half),
                                     _mm256_and_si256(_mm256_cmpeq_epi32(rem, half),
                                                      _mm256_srai_epi32(_mm256_slli_epi32(q, 31), 31)));
                _mm256_store_si256((__m256i *)(scr + N_PER + i), rz);
                _mm256_store_si256((__m256i *)(scr + i), _mm256_sllv_epi32(_mm256_sub_epi32(q, up), sh));
            } else
                o = _mm256_load_si256((const __m256i *)(scr + (pass == 2 ? N_PER : 0) + i));
            SIMD_METRICS(o);
        }
        simd_reduce(sc + pass * N_MET, mabs, mulp, sse, sabs, bias, nrn, nrz, nf);
    }
}

typedef struct { i64 first, last; int idx; } Work;

static DWORD WINAPI worker(LPVOID arg)
{
    const Work *w = (const Work *)arg;
    i64 k;
    for (k = w->first; k < w->last; k++) {
        int s = (int)(k / g_ncand);
        i64 c0 = g_base[s + 1] - g_span + k % g_ncand;
        if (g_use_ref) score_cand(s, c0, g_out + k * N_SCORE);
#ifdef KERNEL_ASM
        else fsca_score_asm(&g_seg[s], c0, g_out + k * N_SCORE, g_scratch[w->idx]);
#else
        else score_simd(&g_seg[s], c0, g_out + k * N_SCORE, g_scratch[w->idx]);
#endif
    }
    return 0;
}

/* Static split of the (segment, candidate) items into contiguous ranges; threads == 1 runs on the calling thread. */
static void search(int threads)
{
    HANDLE h[MAX_THREADS];
    Work w[MAX_THREADS];
    i64 total = N_SEG * g_ncand;
    int t;
    for (t = 0; t < threads; t++) w[t].first = total * t / threads, w[t].last = total * (t + 1) / threads, w[t].idx = t;
    if (threads == 1) {
        worker(&w[0]);
        return;
    }
    for (t = 0; t < threads; t++) {
        h[t] = CreateThread(NULL, 0, worker, &w[t], 0, NULL);
        if (!h[t]) die("CreateThread failed");
    }
    WaitForMultipleObjects((DWORD)threads, h, TRUE, INFINITE);
    for (t = 0; t < threads; t++) CloseHandle(h[t]);
}

/* ---- report ---- */
static size_t append(char *buf, size_t n, const char *fmt, ...)
{
    va_list ap;
    int k;
    va_start(ap, fmt);
    k = vsnprintf(buf + n, REPORT_CAP - n, fmt, ap);
    va_end(ap);
    if (k < 0 || (size_t)k >= REPORT_CAP - n) die("report too long");
    return n + (size_t)k;
}

static int table_match(const i64 *c0)
{
    int a, n = 0;
    for (a = 0; a < N_ANG; a++) {
        i64 v = c0[g_m[a]] + g_rest[a];
        n += f32_bits(((a + 512) >> 14) & 2 ? -v : v) == g_table[a];
    }
    return n;
}

static size_t report_line(char *buf, size_t n, const char *name, const i64 *c0, const i64 *plateau)
{
    int s, match = 0;
    for (s = 1; s <= N_SEG; s++) match += c0[s] == g_c0[s];
    n = append(buf, n, "%-10s match %2d table %5d c0", name, match, table_match(c0));
    for (s = 1; s <= N_SEG; s++) n = append(buf, n, " %lld", c0[s]);
    if (plateau) {
        n = append(buf, n, " plateau");
        for (s = 0; s < N_SEG; s++) n = append(buf, n, " %lld", plateau[s]);
    }
    return append(buf, n, "\n");
}

static size_t report(char *buf)
{
    i64 c0[N_NODE], plateau[N_SEG], c, best, *sc;
    int o, met, s;
    char name[32];
    size_t n = append(buf, 0, "fsca_c0 1 input %s span %lld\n", g_input_hash, g_span);
    n = append(buf, n, "# criterion, C0 words equal to the input's C0 (of 15), table entries equal to the reference "
                       "(of 65536), the 15 picked C0 (lowest on a tie), the tie plateau size per node\n");
    n = report_line(buf, n, "input", g_c0, NULL);
    memcpy(c0, g_c0, sizeof c0);
    for (o = 0; o < N_OUT; o++)
        for (met = 0; met < N_MET; met++) {
            if (o == 0 && (met == NCR_RN || met == NCR_RZ)) continue;
            for (s = 0; s < N_SEG; s++) {
                sc = g_scores + (s * g_ncand) * N_SCORE + o * N_MET + met;
                best = sc[0], c0[s + 1] = 0, plateau[s] = 0;
                for (c = 0; c < g_ncand; c++) {
                    if (sc[c * N_SCORE] < best) best = sc[c * N_SCORE], c0[s + 1] = c, plateau[s] = 0;
                    plateau[s] += sc[c * N_SCORE] == best;
                }
                c0[s + 1] += g_base[s + 1] - g_span;
            }
            sprintf(name, "%s.%s", OUT_NAMES[o], MET_NAMES[met]);
            n = report_line(buf, n, name, c0, plateau);
        }
    return n;
}

/* ---- driver ---- */
static double now_ms(void)
{
    LARGE_INTEGER t, f;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&f);
    return (double)t.QuadPart * 1000.0 / (double)f.QuadPart;
}

/* One full search: precompute, score, pick, report. Returns the wall time in ms; *score_ms gets the scoring part. */
static double run(int threads, char *buf, size_t *len, double *score_ms)
{
    double t0 = now_ms(), t1;
    precompute();
    t1 = now_ms();
    g_out = g_scores;
    search(threads);
    *score_ms = now_ms() - t1;
    *len = report(buf);
    return now_ms() - t0;
}

int main(int argc, char **argv)
{
    int threads = 1, bench = 0, reps = 3, verify = 0, i, pass, r, th;
    char *buf, hash[65], first_hash[65] = "";
    size_t len = 0;
    double ms, score_ms, best;
    FILE *f;
    if (argc < 3) die("usage: fsca_c0 INPUT OUTPUT [--threads N] [--bench] [--reps K]");
    for (i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "--threads") && i + 1 < argc) threads = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--reps") && i + 1 < argc) reps = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--bench")) bench = 1;
        else if (!strcmp(argv[i], "--verify")) verify = 1;
        else die("unknown argument '%s'", argv[i]);
    }
    if (threads < 1 || threads > MAX_THREADS || reps < 1)
        die("--threads must be 1..%d and --reps at least 1", MAX_THREADS);
    load_input(argv[1]);
    g_scores = (i64 *)malloc((size_t)(N_SEG * g_ncand * N_SCORE) * sizeof *g_scores);
    buf = (char *)malloc(REPORT_CAP);
    if (!g_scores || !buf) die("out of memory");
#ifdef KERNEL_ASM
    printf("kernel asm (fsca_kernel.asm)\n");
#else
    printf("kernel simd (C intrinsics)\n");
#endif
    printf("input %s sha256 %s span %lld candidates per node %lld\n", argv[1], g_input_hash, g_span, g_ncand);
    if (verify) {
        size_t n = (size_t)(N_SEG * g_ncand * N_SCORE);
        i64 *ref = (i64 *)malloc(n * sizeof *ref);
        if (!ref) die("out of memory");
        run(threads, buf, &len, &score_ms);
        g_out = ref, g_use_ref = 1;
        search(threads);
        g_use_ref = 0;
        for (i = 0; (size_t)i < n; i++)
            if (ref[i] != g_scores[i])
                die("verify: item %d score %d: kernel %lld, score_cand %lld", i / N_SCORE, i % N_SCORE, g_scores[i],
                    ref[i]);
        free(ref);
        printf("verify: all %zu scores equal score_cand's\n", n);
    }
    for (pass = 0; pass < (bench && threads > 1 ? 2 : 1); pass++) {
        th = bench && pass == 0 ? 1 : threads;
        best = 0;
        for (r = 0; r < (bench ? reps : 1); r++) {
            ms = run(th, buf, &len, &score_ms);
            sha256_hex(buf, len, hash);
            if (!first_hash[0]) memcpy(first_hash, hash, sizeof hash);
            else if (strcmp(hash, first_hash)) die("output differs between runs (threads %d)", th);
            printf("threads %2d run %d: search %.1f ms (scoring %.1f ms)\n", th, r + 1, ms, score_ms);
            if (r == 0 || ms < best) best = ms;
        }
        if (bench) printf("threads %2d best of %d: %.1f ms\n", th, reps, best);
    }
    f = fopen(argv[2], "wb");
    if (!f || fwrite(buf, 1, len, f) != len || fclose(f)) die("cannot write %s", argv[2]);
    printf("output %s sha256 %s\n", argv[2], first_hash);
    return 0;
}
