/* fsca_c0: brute-force search for the 15 interior C0 words of the SH4 FSCA ROM (see README.md).
 *
 * Each node m = 1..15 serves 4096 angles, and its output magnitude is |V| = C0[m] + R(angle), where R is the rest
 * of the datapath (C0 = 0). For every candidate C0 within +-span of base[m], the node's angles are scored against
 * the true sine under 22 criteria (3 outputs x 8 metrics). Each criterion picks its lowest score, and the lowest C0
 * on a tie. All arithmetic is integer, so the output file is bit-for-bit deterministic for a given input file.
 *
 *     fsca_c0 INPUT OUTPUT [--threads N] [--bench] [--reps K]
 */
#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
#include <intrin.h>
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

typedef struct { i64 first, last; } Work;

static DWORD WINAPI worker(LPVOID arg)
{
    const Work *w = (const Work *)arg;
    i64 k;
    for (k = w->first; k < w->last; k++)
        score_cand((int)(k / g_ncand), g_base[k / g_ncand + 1] - g_span + k % g_ncand, g_scores + k * N_SCORE);
    return 0;
}

/* Static split of the (segment, candidate) items into contiguous ranges; threads == 1 runs on the calling thread. */
static void search(int threads)
{
    HANDLE h[MAX_THREADS];
    Work w[MAX_THREADS];
    i64 total = N_SEG * g_ncand;
    int t;
    for (t = 0; t < threads; t++) w[t].first = total * t / threads, w[t].last = total * (t + 1) / threads;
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
    search(threads);
    *score_ms = now_ms() - t1;
    *len = report(buf);
    return now_ms() - t0;
}

int main(int argc, char **argv)
{
    int threads = 1, bench = 0, reps = 3, i, pass, r, th;
    char *buf, hash[65], first_hash[65] = "";
    size_t len = 0;
    double ms, score_ms, best;
    FILE *f;
    if (argc < 3) die("usage: fsca_c0 INPUT OUTPUT [--threads N] [--bench] [--reps K]");
    for (i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "--threads") && i + 1 < argc) threads = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--reps") && i + 1 < argc) reps = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--bench")) bench = 1;
        else die("unknown argument '%s'", argv[i]);
    }
    if (threads < 1 || threads > MAX_THREADS || reps < 1)
        die("--threads must be 1..%d and --reps at least 1", MAX_THREADS);
    load_input(argv[1]);
    g_scores = (i64 *)malloc((size_t)(N_SEG * g_ncand * N_SCORE) * sizeof *g_scores);
    buf = (char *)malloc(REPORT_CAP);
    if (!g_scores || !buf) die("out of memory");
    printf("input %s sha256 %s span %lld candidates per node %lld\n", argv[1], g_input_hash, g_span, g_ncand);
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
