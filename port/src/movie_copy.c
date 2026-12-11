/* The movie's block copy, native: Gfx_RunChainStep (8c09cf44) copies a span of a decoded picture from earlier in the output,
 * works out the packed differences the next span's handler continues from, and goes to that handler. When the next
 * handler is this one again, the native step loops instead of calling itself through tc_call.
 * Everything it does not handle goes to the translated function, which stays as the answer key: --movie-copy tx turns
 * this off. The store-queue window and a non-double-width FPU go there too, and so does a span outside main RAM. */
#include <emmintrin.h>
#include <intrin.h>
#include <string.h>
#include "platform.h"
#include "tx_rt.h"

extern u32 port_sh4_fr[16], port_sh4_xf[16], port_sh4_gs[7]; /* sh4_rt.c: fr0..fr15, xf0..xf15, r8..r14 */
extern u32 port_tx_spin_bits, port_tx_spin_mask;
u32 port_tx_rd32_slow(u32 addr);
u32 sh4_sz(void);
u32 tc_call(u32 target, const PortTcArgs *args);
u32 Gfx_RunChainStep(u32 a0, u32 a1);
u32 MovieCopy_RunChainStep(u32 rec, u32 next);

static __forceinline u8 rd8(u32 a) { return *(const volatile u8 *)(uintptr_t)a; }
static __forceinline u16 rd16(u32 a) { return *(const volatile u16 *)(uintptr_t)a; }
static __forceinline u32 rd32(u32 a)
{
    if (!((a ^ port_tx_spin_bits) & port_tx_spin_mask)) return port_tx_rd32_slow(a);
    return *(const volatile u32 *)(uintptr_t)a;
}

#define SELF 0x8c09cf44u
#define IN_RAM(a) ((a) - 0x8c000000u < 0x01000000u)

static int g_mode = -1;
static int g_told;

/* No spin word can lie in [lo, hi): spin words read through tx_rt.c, the plain copy below would not. */
static int no_spin(u32 lo, u32 hi)
{
    unsigned long top;
    u32 span = lo ^ (hi - 1u);
    u32 above = _BitScanReverse(&top, span) ? (top >= 31u ? 0u : 0xffffffffu << (top + 1u)) : 0xffffffffu;
    return ((lo ^ port_tx_spin_bits) & port_tx_spin_mask & above) != 0;
}

static u32 g_last[4], g_have_last;

static void flush_xf(void)
{
    int k;
    if (g_have_last) for (k = 0; k < 4; k++) port_sh4_xf[k] = g_last[k];
    g_have_last = 0;
}

static u32 translated(u32 rec, u32 next, u32 r13, u32 r14, const char *why)
{
    flush_xf();
    if (!g_told) {
        g_told = 1;
        port_log("movie-copy: span goes to the translated step (%s)\n", why);
    }
    port_sh4_gs[5] = r13;
    port_sh4_gs[6] = r14;
    return Gfx_RunChainStep(rec, next);
}

u32 MovieCopy_RunChainStep(u32 rec, u32 next)
{
    u32 r13, r14, entered = 0;
    if (g_mode < 0) {
        const char *want = host_arg("--movie-copy");
        g_mode = !(want != NULL && want[0] == 't');
        port_log("movie-copy: %s\n", g_mode ? "native" : "translated");
    }
    if (!g_mode) return Gfx_RunChainStep(rec, next);
    r13 = port_sh4_gs[5];
    r14 = port_sh4_gs[6];
    for (;;) {
        u32 r0, r1, r2, r3, r5, r6, r7, from, n, t, sp, r;
        int fpu;
        PortTcArgs a;
        if (!sh4_sz()) return translated(rec, next, r13, r14, "single-width FPU");
        if (!IN_RAM(r14) || !IN_RAM(rec)) return translated(rec, next, r13, r14, "not main RAM");
        r7 = rd32(rec + 4u);
        if (!IN_RAM(r7)) return translated(rec, next, r13, r14, "not main RAM");
        r5 = (u32)rd8(r7 + 2u);
        t = (u32)(s32)(s16)rd16(r7) & 1u;
        r3 = rd32(rec + 8u);
        from = t ? r14 + rd32(r7 + 4u) : r13;
        r0 = 0u;
        do {
            r1 = r0 & 0xffu;
            r0 = (u32)(s32)(s16)rd16(r7 + 8u);
            r5 += r1;
            t = r0 & 1u;
            r0 = (u32)((s32)r0 >> 1);
            r2 = rd32(r0 + r3);
            r7 += 8u;
            if (t) break;
            t = next == r2;
            r0 = (u32)(s32)(s8)rd8(r7 + 2u);
        } while (t);
        n = r5 >> 1;
        if (n == 0u || n > 0x00100000u) return translated(rec, next, r13, r14, "span length");
        if (!IN_RAM(from) || !IN_RAM(from + n * 16u - 1u) || !IN_RAM(r14 + n * 16u - 1u) || !no_spin(from, from + n * 16u))
            return translated(rec, next, r13, r14, "source");
        *(u32 *)(uintptr_t)(rec + 4u) = r7;
        *(u32 *)(uintptr_t)(rec + 16u) = r2;
        {
            const u8 *s = (const u8 *)(uintptr_t)from;
            u8 *d = (u8 *)(uintptr_t)r14;
            u32 i;
            /* The order of reads and stores is the original's: output can be its own source a few bytes back. */
            if (from & 4u) {
                for (i = 0; i < n; i++, s += 16, d += 16) {
                    _mm_storel_epi64((__m128i *)d, _mm_loadl_epi64((const __m128i *)s));
                    _mm_storel_epi64((__m128i *)(d + 8), _mm_loadl_epi64((const __m128i *)(s + 8)));
                }
            } else {
                __m128i v = _mm_setzero_si128();
                for (i = 0; i < n; i++, s += 16, d += 16) {
                    v = _mm_loadu_si128((const __m128i *)s);
                    _mm_storeu_si128((__m128i *)d, v);
                }
                _mm_storeu_si128((__m128i *)g_last, v);
                g_have_last = 1;
            }
        }
        r13 = from + n * 16u;
        r14 += n * 16u;
        r6 = rd32(rec + 16u);
        if (r6 == SELF) {
            next = r6;
            continue;
        }
        flush_xf();
        if (!entered) {
            u32 lo[4];
            port_tx_take_rlo(lo);
            entered = 1;
        }
        {
            u32 r11, r12, ff = 0x00ff00ffu;
            r0 = rd32(rec + 12u);
            r1 = r14 - 4u;
            r2 = rd32(r1);
            r12 = r2;
            r0 = (0u - r0) << 2;
            r2 >>= 16;
            r1 = rd32(r0 + r1);
            r12 &= ff;
            r3 = r1 & ff;
            r12 -= r3;
            r1 >>= 16;
            r11 = r2 & (ff >> 8);
            r1 &= ff >> 8;
            r11 -= r1;
            r3 = r11 << 16;
            r11 += r3;
            port_sh4_gs[3] = r11;
            port_sh4_gs[4] = r12;
            port_sh4_gs[5] = r13;
            port_sh4_gs[6] = r14;
        }
        sp = port_tx_enter(64u, 32u);
        fpu = port_tx_fpu_whole(0);
        a.r[0] = rec;
        a.r[1] = 0u;
        a.r[2] = r6;
        a.r[3] = r7;
        {
            int k;
            for (k = 0; k < 8; k++) memcpy(&a.fr[k], &port_sh4_fr[4 + k], 4); /* the bits, not through x87 */
            for (k = 0; k < 8; k++) a.s[k] = rd32(sp + 4u * (u32)k);
        }
        a.rlo[0] = r0;
        a.rlo[1] = r1;
        a.rlo[2] = r2;
        a.rlo[3] = r3;
        r = tc_call(r6, &a);
        port_tx_fpu_whole(fpu);
        port_tx_leave(sp, 32u);
        return r;
    }
}
