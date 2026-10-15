#include "tc_rt.h"

/* Fills s[0..7] with the words at @(0..28,r15), where r15 is sp at the call. */
static void set_stack_words(TcArgs *a, u32 sp)
{
    a->s[0] = rd32(sp + 0x00u);
    a->s[1] = rd32(sp + 0x04u);
    a->s[2] = rd32(sp + 0x08u);
    a->s[3] = rd32(sp + 0x0cu);
    a->s[4] = rd32(sp + 0x10u);
    a->s[5] = rd32(sp + 0x14u);
    a->s[6] = rd32(sp + 0x18u);
    a->s[7] = rd32(sp + 0x1cu);
}

/* jsr with integer arguments in r4..r6; returns the callee's r0. */
static u32 call_int(u32 target, u32 sp, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{0}, {0}, {0}};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    set_stack_words(&a, sp);
    return tc_call(target, &a);
}

/* jsr with integer arguments in r4..r6 and float arguments in fr4, fr5. */
static void call_float(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, f32 fr4, f32 fr5)
{
    TcArgs a = {{0}, {0}, {0}};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    set_stack_words(&a, sp);
    tc_call(target, &a);
}

void fn_8c03a824(s32 param_2)
{
    u32 sp;
    u32 base;
    u32 r1;
    u32 r3;
    u32 r4;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 t;
    u32 t2;
    u32 ptr;

    /* r15 after the prologue: 7 saved registers (0x1c) + 0x20 locals. */
    sp = 0x8cffe000u - 0x3cu;
    base = (u32)param_2;

    r4 = rd32(base + 0x84u);
    r12 = rd32(r4 + 0x10cu);
    if (rd32(r12 + 0x2b4u) != 1u) {
        return;
    }
    r10 = rd32(r12 + 0x20cu);
    if (r10 == 0u || (rd32(r10 + 0x48u) & 0x40u) == 0u) {
        return;
    }

    r11 = rd32(base + 0x14cu);
    if (r11 != 0u) {
        r3 = rd32(r11 + 0x108u);
        wr32(sp, r3);
        call_int(0x8c063198u, sp, sp + 0x14u, 0x8c0fd58cu, r3 + 0x24u);
        call_int(0x8c061f60u, sp, sp + 0x04u, sp + 0x14u, 0u);

        if (rd32(0x8c0a5ac4u) != 0u) {
            ptr = rd32(r11 + 0x10cu);
            r4 = rd32(ptr + 0x124u);
            r1 = rd32(0x8c0a40acu + (r4 << 2));
            wr32(sp, r1);
            if (rd32(0x8c0a5accu) == 1u) {
                ptr = rd32(r11 + 0x100u);
                if ((s32)rd32(ptr) >= 9 && rd32(0x8c0a5ad4u) == r4) {
                    call_float(0x8c015ea0u, sp, 0x80u, 0u, 0u, rdf32(sp + 0x08u), rdf32(sp + 0x0cu));
                }
            }
        } else {
            wr32(sp, 0xff00ff00u);
        }
        call_int(0x8c0161c0u, sp, base, sp + 0x04u, rd32(sp));
    }

    if (rd32(0x8c0a5ac4u) != 0u && (s32)rd32(0x8c0a72f4u) > 1) {
        call_int(0x8c0405ecu, sp, base, 0u, 0u);
    }

    r10 = r12 + 0x244u;
    r4 = rd32(r10 + 0x18u);
    if (r4 != 0u && (rd32(r4) & 0x20000u) != 0u) {
        t = call_int(0x8c0397a2u, sp, r4, rd32(r10 + 0x10u), 0u);
        r10 = t;
        if ((s32)t > 0) {
            call_int(0x8c063198u, sp, sp + 0x04u, 0x8c0fd58cu, base + 0x120u);
            call_int(0x8c061f60u, sp, sp + 0x10u, sp + 0x04u, 0u);
            wr32(sp, rd32(base + 0x12cu));
            t2 = call_int(0x8c040e98u, sp, r10, 0u, 0u);
            call_float(0x8c0158bau, sp, 0x8c0c6c1cu, t2, rd32(sp), rdf32(sp + 0x14u), rdf32(sp + 0x18u));
        }
    }

    r10 = 0x1cu * rd32(r12 + 0x240u) + r12 + 0x244u;
    r4 = rd32(r10 + 0x18u);
    if (r4 != 0u && (rd32(r4) & 0x20000u) != 0u) {
        t = call_int(0x8c0397a2u, sp, r4, rd32(r10 + 0x10u), 0u);
        if ((s32)t > 0) {
            call_int(0x8c063198u, sp, sp + 0x04u, 0x8c0fd58cu, base + 0x13cu);
            call_int(0x8c061f60u, sp, sp + 0x10u, sp + 0x04u, 0u);
            if (rd32(r12 + 0x240u) == 1u) {
                wr32(sp, rd32(base + 0x148u));
                t2 = call_int(0x8c040e98u, sp, t, 0u, 0u);
                call_float(0x8c0158bau, sp, 0x8c0c6c2cu, t2, rd32(sp), rdf32(sp + 0x14u), rdf32(sp + 0x18u));
            } else {
                t2 = call_int(0x8c040e98u, sp, t, 0u, 0u);
                call_int(0x8c015946u, sp, sp + 0x10u, t2, rd32(base + 0x148u));
            }
        }
    }
}
