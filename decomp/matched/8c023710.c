#include "tc_rt.h"

/* Calls a callee with r4 and r5 set. The original does not use the callee's r0. */
static void call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    (void)tc_call(target, &args);
}

/* Calls a callee with r4 and fr4 set. The original does not use the callee's fr0. */
static void call_r4_fr4(u32 target, u32 r4, f32 fr4)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.fr[0] = fr4;
    (void)tc_callf(target, &args);
}

/* Tail shared by the 0x2d, 0x67 and 0x70 cases: the global at `slot` holds an object pointer. */
static void fill_obj(u32 slot)
{
    u32 obj = rd32(slot);

    if (obj == 0u) {
        return;
    }
    wrf32(obj + 0x24u, rdf32(0x8c023934u));
    wrf32(rd32(slot) + 0x28u, rdf32(0x8c023938u));
    wrf32(rd32(slot) + 0x2cu, 0.0f);
}

void fn_8c023710(s32 param_1, s32 param_2)
{
    /* Stack slot used for the callee out-pointer (sp+0) and a temporary (sp+4).
     * r15 is 0x8cffe000 on entry; the prologue pushes 3 words and adds -8. */
    u32 sp = 0x8cffe000u - 0x14u;
    u32 obj;
    u32 r13;
    u32 r2;
    u32 val;

    if (param_1 <= 0) {
        return;
    }
    if ((u32)param_2 - 0xeu >= 0x6bu) {
        return;
    }

    switch (param_2) {
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        call_r4_r5(0x8c0225eeu, (u32)param_1, sp);
        if (rd32(sp) == 0u) {
            return;
        }
        obj = rd32(sp);
        r13 = (u32)param_2 - 0xeu;
        r2 = rd32(obj + 0x34u);
        wr32(sp + 4u, r2);
        r13 = r13 * 0x4cu;
        r13 = r13 + 0x8c0cd418u;
        call_r4_r5(0x8c04eed8u, r13, 0x4cu);
        call_r4_fr4(0x8c0622f6u, r13, 1.0f);
        wr32(r13 + 0x30u, 2u);
        val = rd32(sp + 4u);
        wr32(r13 + 0x34u, val);
        break;

    case 0x29:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0cabc8u);
        break;

    case 0x2a:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0cabccu);
        break;

    case 0x2d:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0a5ae0u);
        fill_obj(0x8c0a5ae0u);
        break;

    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0d02c0u + ((u32)param_2 - 0x3fu) * 4u);
        break;

    case 0x67:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0a5ae4u);
        fill_obj(0x8c0a5ae4u);
        break;

    case 0x70:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0a5ae8u);
        fill_obj(0x8c0a5ae8u);
        break;

    case 0x77:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0cabacu + 0xcu);
        break;

    case 0x78:
        call_r4_r5(0x8c0225eeu, (u32)param_1, 0x8c0cabacu + 0x10u);
        break;

    default:
        break;
    }
}
