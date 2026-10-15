#include "tc_rt.h"

/* 0x8c0553fc: one integer argument (r4); reads r14 as runtime state. */
static void call_553fc(u32 r4)
{
    TcArgs args = { { r4, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };

    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c0553fcu, &args);
}

/* 0x8c055578 and 0x8c0555b8: r4, r5 (always 0xff000000 at these call sites), fr4..fr8; reads r14. */
static void call_7(u32 target, u32 r4, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8)
{
    TcArgs args = { { r4, 0xff000000u, 0u, 0u }, { f4, f5, f6, f7, f8, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };

    sh4_set_r(14, sh4_r(14));
    (void)tc_call(target, &args);
}

/* 0x8c056224: one integer argument (r4); result in fr0. */
static f32 call_56224(u32 r4)
{
    TcArgs args = { { r4, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };

    return tc_callf(0x8c056224u, &args);
}

/* 0x8c068140: one float argument (fr4); result in fr0. */
static f32 call_68140(f32 f4)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { f4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };

    return tc_callf(0x8c068140u, &args);
}

void fn_8c055790(u32 param_r4, f32 param_fr4, f32 param_fr5)
{
    /* r15 after the prologue: 0x8cffe000 - 4 (saved PR) - 0x44 (frame). */
    u32 sp = 0x8cffdfb8u;
    u32 p = 0u;
    u32 p1 = 0u;
    u32 ch = 0u;
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;
    f32 f5 = 0.0f;
    f32 f6 = 0.0f;
    f32 f7 = 0.0f;
    f32 f8 = 0.0f;

    wrf32(sp + 0x40u, param_fr4);
    wrf32(sp + 0x3cu, param_fr5);
    wr32(sp + 0x38u, param_r4);
    if (param_r4 == 0u) {
        return;
    }
    p = rd32(sp + 0x38u);
    if (rd8(p) == 0) {
        return;
    }
    p1 = rd32(0x8c0a783cu);
    if (rd32(p1) == 0u) {
        return;
    }

    wr32(sp + 0x2cu, rd32(0x8c0a7844u));
    f3 = rdf32(0x8c110e04u);
    wrf32(sp + 0x18u, f3);
    f2 = rdf32(0x8c0a77a4u);
    f3 = rdf32(0x8c0558d0u);
    f2 = f2 + f3;
    wrf32(sp + 0x14u, f2);
    if (rd32(0x8c0a7840u) != 0u) {
        f1 = rdf32(0x8c0fcdf8u);
        f0 = rdf32(sp + 0x18u);
        f0 = f0 + f1;
        wrf32(sp + 0x18u, f0);
    }

    call_553fc(rd32(0x8c0a783cu) + 4u);

    f3 = rdf32(0x8c0558e4u);
    f2 = rdf32(sp + 0x40u);
    if (f2 == f3) {
        f1 = rdf32(0x8c0558e8u);
        f0 = rdf32(0x8c0fc430u);
        f0 = f0 * f1;
        wrf32(sp - 4u, f0);
        f0 = call_56224(rd32(sp + 0x38u));
        f2 = rdf32(sp - 4u);
        f3 = rdf32(0x8c0558e8u);
        f0 = f0 * f3;
        f2 = f2 - f0;
        wrf32(sp + 0x40u, f2);
    }

    f3 = rdf32(0x8c0558e4u);
    f2 = rdf32(sp + 0x3cu);
    if (f2 == f3) {
        f1 = rdf32(0x8c0558e8u);
        f3 = rdf32(0x8c0fcdfcu);
        f0 = rdf32(0x8c0fc434u);
        f3 = f3 * f1;
        f0 = f0 * f1;
        f0 = f0 - f3;
        wrf32(sp + 0x3cu, f0);
    }

    f3 = rdf32(0x8c0558e8u);
    f4 = rdf32(sp + 0x40u);
    f4 = f4 + f3;
    f0 = call_68140(f4);
    wrf32(sp + 0x40u, f0);
    f3 = rdf32(0x8c0558e8u);
    f4 = rdf32(sp + 0x3cu);
    f4 = f4 + f3;
    f0 = call_68140(f4);
    wrf32(sp + 0x3cu, f0);

    f3 = rdf32(rd32(0x8c0a783cu) + 2076u);
    wrf32(sp + 0x28u, f3);
    f3 = rdf32(rd32(0x8c0a783cu) + 2080u);
    wrf32(sp + 0x24u, f3);
    f3 = rdf32(sp + 0x28u);
    f2 = rdf32(sp + 0x40u);
    f2 = f2 + f3;
    wrf32(sp + 0x34u, f2);
    f1 = rdf32(sp + 0x24u);
    f0 = rdf32(sp + 0x3cu);
    f0 = f0 + f1;
    wrf32(sp + 0x30u, f0);
    f3 = rdf32(rd32(0x8c0a783cu) + 2068u);
    wrf32(sp + 0x20u, f3);
    f3 = rdf32(rd32(0x8c0a783cu) + 2072u);
    wrf32(sp + 0x1cu, f3);

    for (;;) {
        /* LAB_8c055e7a */
        p = rd32(sp + 0x38u);
        if (rd8(p) == 0) {
            return;
        }
        f3 = rdf32(sp + 0x18u);
        f2 = rdf32(sp + 0x34u);
        if (f2 > f3) {
            return;
        }

        /* LAB_8c0558fc */
        p = rd32(sp + 0x38u);
        wr32(sp + 0x38u, p + 1u);
        wr8(sp + 0x13u, rd8(p));
        ch = rd8(sp + 0x13u);
        if (ch > 0x20u) {
            wr8(sp + 0x13u, (u8)(ch - 0x20u));
            ch = rd8(sp + 0x13u);
            p1 = rd32(0x8c0a783cu);
            f3 = rdf32(p1 + 0x14u + 8u * ch);
            wrf32(sp + 0x0cu, f3);
            f3 = rdf32(p1 + 0x18u + 8u * ch);
            wrf32(sp + 0x08u, f3);

            f3 = rdf32(sp + 0x0cu);
            f2 = rdf32(sp + 0x20u);
            f2 = f2 + f3;
            wrf32(sp + 0x04u, f2);
            f1 = rdf32(sp + 0x08u);
            f0 = rdf32(sp + 0x1cu);
            f8 = f1;
            f0 = f0 + f1;
            wrf32(sp + 0x00u, f0);

            /* call #1 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f4 = rdf32(sp + 0x40u);
            f5 = f5 - 1.0f;
            f4 = f4 - 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #2 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 - 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #3 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 - 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #4 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 - 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #5 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 0.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #6 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 0.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #7 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 0.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #8 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 0.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #9 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #10 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #11 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #12 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 - 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #13 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 - 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #14 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 - 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #15 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 - 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #16 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 - 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #17 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #18 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #19 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #20 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 0.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #21 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 - 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #22 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 - 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #23 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 - 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #24 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 - 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #25 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 0.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #26 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 0.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #27 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 0.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #28 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 0.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #29 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #30 (0x8c055578) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x3cu);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 1.0f;
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #31 (0x8c055578) */
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x40u);
            f4 = f4 + 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c055578u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #32 (0x8c0555b8) */
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(sp + 0x14u);
            f5 = rdf32(sp + 0x30u);
            f5 = f5 + 1.0f;
            f4 = rdf32(sp + 0x34u);
            f4 = f4 + 1.0f;
            f8 = rdf32(sp + 0x00u);
            call_7(0x8c0555b8u, rd32(0x8c0a7848u), f4, f5, f6, f7, f8);

            /* call #33 (0x8c055578, r4 from the frame) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(0x8c0a77a4u);
            f5 = rdf32(sp + 0x3cu);
            f4 = rdf32(sp + 0x40u);
            call_7(0x8c055578u, rd32(sp + 0x2cu), f4, f5, f6, f7, f8);

            /* call #34 (0x8c055578, r4 from the frame) */
            f8 = rdf32(sp + 0x08u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(0x8c0a77a4u);
            f5 = rdf32(sp + 0x3cu);
            f4 = rdf32(sp + 0x34u);
            call_7(0x8c055578u, rd32(sp + 0x2cu), f4, f5, f6, f7, f8);

            /* call #35 (0x8c055578, r4 from the frame) */
            f8 = rdf32(sp + 0x00u);
            f7 = rdf32(sp + 0x0cu);
            f6 = rdf32(0x8c0a77a4u);
            f5 = rdf32(sp + 0x30u);
            f4 = rdf32(sp + 0x40u);
            call_7(0x8c055578u, rd32(sp + 0x2cu), f4, f5, f6, f7, f8);

            /* call #36 (0x8c0555b8, r4 from the frame) */
            f8 = rdf32(sp + 0x00u);
            f7 = rdf32(sp + 0x04u);
            f6 = rdf32(0x8c0a77a4u);
            f5 = rdf32(sp + 0x30u);
            f4 = rdf32(sp + 0x34u);
            call_7(0x8c0555b8u, rd32(sp + 0x2cu), f4, f5, f6, f7, f8);
        }

        /* LAB_8c055e5e */
        f3 = rdf32(sp + 0x28u);
        f2 = rdf32(sp + 0x40u);
        f2 = f2 + f3;
        wrf32(sp + 0x40u, f2);
        f1 = rdf32(sp + 0x24u);
        f0 = rdf32(sp + 0x34u);
        f0 = f0 + f1;
        wrf32(sp + 0x34u, f0);
    }
}
