#include "tc_rt.h"

/* Call with r4, r5, r6 set; r0..r3 not used by the callee. */
static u32 call_r(u32 target, u32 r4v, u32 r5v, u32 r6v)
{
    TcArgs a = { { r4v, r5v, r6v, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return tc_call(target, &a);
}

/* Call that takes its inputs in r0 and r1 (compared), with r4 and r5 also set. */
static u32 call_sh(u32 target, u32 r4v, u32 r5v, u32 r0v, u32 r1v)
{
    TcArgs a = { { r4v, r5v, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { r0v, r1v, 0u, 0u } };
    return tc_call(target, &a);
}

void fn_8c075942(s32 param_1, u32 param_2, u32 param_3)
{
    u32 p = (u32)param_1;
    u32 b = 0u;
    u32 c = 0u;
    u32 d = 0u;
    u32 x = 0u;
    u32 idx = 0u;
    u32 r11 = 0u;
    u32 r9 = 0u;
    u32 r8 = 0u;
    u32 k = 0u;
    u32 q = 0u;
    u32 q2 = 0u;
    u32 bb4 = 0u;
    u32 bb8 = 0u;
    u32 c8 = 0u;
    u32 al = 0u;
    u32 prod = 0u;
    u32 mv = 0u;
    u32 r5x = 0u;
    u32 nz = 0u;

    /* locals: [r15+0] = 0x8cffdfd4, [r15+4] = 0x8cffdfd8, [r15+8] = 0x8cffdfdc, [r15+0xc] = 0x8cffdfe0 */
    wr32(0x8cffdfd4u, param_2);
    wr32(0x8cffdfdcu, param_3);
    x = call_r(0x8c068320u, param_2, param_2, param_3);
    wr32(0x8cffdfd8u, x);

    /* ---- block 1 ---- */
    b = p + 0x234u;
    idx = rd32(p + 0x220u) + x;
    if ((s32)idx >= (s32)rd32(b + 8u)) {
        bb4 = rd32(b + 4u);
        al = ((idx + 1u) * bb4 + 0xfffu) & 0xfffff000u;
        r11 = call_sh(0x8c067c64u, idx + 1u, bb4, bb4, al);
        if (r11 != rd32(b + 8u)) {
            r9 = call_r(0x8c04f0ccu, r11 * rd32(b + 4u), 0u, 0u);
            if (r9 != 0u) {
                bb8 = rd32(b + 8u);
                wr32(0x8cffdfe0u, bb8);
                mv = ((s32)r11 >= (s32)bb8) ? bb8 : r11;
                prod = mv * rd32(b + 4u);
                (void)call_r(0x8c04efa8u, r9, rd32(b), prod);
                (void)call_r(0x8c04f102u, rd32(b), 0u, 0u);
                wr32(b, r9);
                wr32(b + 8u, r11);
            }
        }
    }

    /* ---- block 2 (always reached) ---- */
    r5x = rd32(b + 4u) * rd32(p + 0x220u) + rd32(b);
    (void)call_sh(0x8c067e88u, b, r5x, r5x, param_2);

    /* ---- block 3 ---- */
    c = p + 0x24cu;
    r8 = rd32(p + 0x200u);
    if ((s32)r8 >= (s32)rd32(c + 8u)) {
        bb4 = rd32(c + 4u);
        al = ((r8 + 1u) * bb4 + 0xfffu) & 0xfffff000u;
        r11 = call_sh(0x8c067c64u, bb4, r8 + 1u, bb4, al);
        if (r11 != rd32(c + 8u)) {
            r9 = call_r(0x8c04f0ccu, r11 * rd32(c + 4u), 0u, 0u);
            if (r9 != 0u) {
                c8 = rd32(c + 8u);
                wr32(0x8cffdfd4u, c8);
                mv = ((s32)r11 >= (s32)c8) ? c8 : r11;
                prod = mv * rd32(c + 4u);
                (void)call_r(0x8c04efa8u, r9, rd32(c), prod);
                (void)call_r(0x8c04f102u, rd32(c), 0u, 0u);
                wr32(c, r9);
                wr32(c + 8u, r11);
                nz = 1u;
            } else {
                nz = 0u;
            }
        } else {
            nz = (rd32(c) != 0u) ? 1u : 0u;
        }
        if (nz != 0u) {
            q = rd32(c) + r8 * rd32(c + 4u);
        } else {
            q = 0u;
        }
    } else {
        q = rd32(c) + r8 * rd32(c + 4u);
    }

    /* ---- block 4 ---- */
    d = p + 0x240u;
    wr32(q, param_3);
    k = rd32(p + 0x200u);
    wr32(p + 0x200u, k + 1u);
    if ((s32)k >= (s32)rd32(d + 8u)) {
        bb4 = rd32(d + 4u);
        al = ((k + 1u) * bb4 + 0xfffu) & 0xfffff000u;
        r11 = call_sh(0x8c067c64u, bb4, k + 1u, bb4, al);
        if (r11 != rd32(d + 8u)) {
            r8 = call_r(0x8c04f0ccu, r11 * rd32(d + 4u), 0u, 0u);
            if (r8 != 0u) {
                c8 = rd32(d + 8u);
                wr32(0x8cffdfd4u, c8);
                mv = ((s32)r11 >= (s32)c8) ? c8 : r11;
                prod = mv * rd32(d + 4u);
                (void)call_r(0x8c04efa8u, r8, rd32(d), prod);
                (void)call_r(0x8c04f102u, rd32(d), 0u, 0u);
                wr32(d, r8);
                wr32(d + 8u, r11);
                nz = 1u;
            } else {
                nz = 0u;
            }
        } else {
            nz = (rd32(d) != 0u) ? 1u : 0u;
        }
        if (nz != 0u) {
            q2 = rd32(d) + k * rd32(d + 4u);
        } else {
            q2 = 0u;
        }
    } else {
        q2 = rd32(d) + k * rd32(d + 4u);
    }

    /* ---- block 5 ---- */
    wr32(q2, rd32(p + 0x220u));
    wr32(p + 0x220u, rd32(p + 0x220u) + (x + 1u));
}
