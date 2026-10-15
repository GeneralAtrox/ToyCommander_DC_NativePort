#include "tc_rt.h"

void fn_8c08ff2c(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8, f32 param_fr9, f32 param_fr10, f32 param_fr11)
{
    u32 sp;
    u32 fb;
    u32 gaddr;
    u32 r12e;
    u32 r13e;
    u32 r13;
    u32 i;
    f32 f2;
    f32 f3;
    TcArgs a;

    sp = 0x8cffe000u;       /* r15 at entry */
    fb = sp - 68u;          /* r15 after two pushes, PR push and add #-0x38 */
    gaddr = 0x8c0a77a0u;    /* global via literal pool */
    r12e = sh4_r(12);
    r13e = sh4_r(13);
    r13 = param_r4;         /* mov r4,r13 */

    /* mov.l r13,@-r15 ; mov.l r12,@-r15 ; sts.l PR,@-r15 (PR not readable: not written here) */
    wr32(sp - 4u, r13e);
    wr32(sp - 8u, r12e);

    /* locals */
    wrf32(fb + 0x20u, param_fr6);
    wrf32(fb + 0x0cu, param_fr7);
    wrf32(fb + 0x18u, param_fr8);
    wrf32(fb + 0x1cu, param_fr9);
    wrf32(fb + 0x14u, param_fr10);
    wrf32(fb + 0x10u, param_fr11);
    f3 = rdf32(gaddr);
    wrf32(fb + 0x08u, f3);
    wrf32(fb + 0x04u, param_fr5);
    wrf32(fb + 0x00u, param_fr4);

    /* struct at fb+0x28 */
    wrf32(fb + 0x28u, 0.0f);
    f2 = rdf32(fb + 0x00u);
    wrf32(fb + 0x2cu, f2);
    f3 = rdf32(fb + 0x04u);
    wrf32(fb + 0x30u, f3);
    f3 = rdf32(fb + 0x08u);
    wrf32(fb + 0x34u, f3);

    /* jsr 8c058360(fb+0x28, param_r4, 0xe0000000) */
    sh4_set_r(14, sh4_r(14));
    a.r[0] = fb + 0x28u;
    a.r[1] = param_r4;
    a.r[2] = 0xe0000000u;
    a.r[3] = 0u;
    a.fr[0] = param_fr4;
    a.fr[1] = param_fr5;
    a.fr[2] = param_fr6;
    a.fr[3] = param_fr7;
    a.fr[4] = param_fr8;
    a.fr[5] = param_fr9;
    a.fr[6] = param_fr10;
    a.fr[7] = param_fr11;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(fb + 4u * i);
    }
    (void)tc_call(0x8c058360u, &a);

    wr32(fb + 0x24u, r13);

    /* bsr 8c08f184(fb+0x28, fr4=fr6in, fr5=fr7in, fr6=G) */
    a.r[0] = fb + 0x28u;
    a.r[1] = param_r4;
    a.r[2] = 0xe0000000u;
    a.r[3] = 0u;
    a.fr[0] = rdf32(fb + 0x20u);
    a.fr[1] = rdf32(fb + 0x0cu);
    a.fr[2] = rdf32(gaddr);
    a.fr[3] = param_fr7;
    a.fr[4] = param_fr8;
    a.fr[5] = param_fr9;
    a.fr[6] = param_fr10;
    a.fr[7] = param_fr11;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(fb + 4u * i);
    }
    (void)tc_call(0x8c08f184u, &a);

    /* jsr 8c058360(fb+0x28, rd32(fb+0x24), 0xe0000000) */
    sh4_set_r(14, sh4_r(14));
    a.r[0] = fb + 0x28u;
    a.r[1] = rd32(fb + 0x24u);
    a.r[2] = 0xe0000000u;
    a.r[3] = 0u;
    a.fr[0] = rdf32(fb + 0x20u);
    a.fr[1] = rdf32(fb + 0x0cu);
    a.fr[2] = rdf32(gaddr);
    a.fr[3] = param_fr7;
    a.fr[4] = param_fr8;
    a.fr[5] = param_fr9;
    a.fr[6] = param_fr10;
    a.fr[7] = param_fr11;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(fb + 4u * i);
    }
    (void)tc_call(0x8c058360u, &a);

    /* bsr 8c08f196(r13, fr4=rdf32(fb+0x14), fr5=rdf32(fb+0x10), fr6=G) */
    sh4_set_r(14, sh4_r(14));
    a.r[0] = r13;
    a.r[1] = rd32(fb + 0x24u);
    a.r[2] = 0xe0000000u;
    a.r[3] = 0u;
    a.fr[0] = rdf32(fb + 0x14u);
    a.fr[1] = rdf32(fb + 0x10u);
    a.fr[2] = rdf32(gaddr);
    a.fr[3] = param_fr7;
    a.fr[4] = param_fr8;
    a.fr[5] = param_fr9;
    a.fr[6] = param_fr10;
    a.fr[7] = param_fr11;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(fb + 4u * i);
    }
    (void)tc_call(0x8c08f196u, &a);

    /* bsr 8c08f1c4(r13, fr4=rdf32(fb+0x18), fr5=rdf32(fb+0x1c), fr6=G) */
    sh4_set_r(14, sh4_r(14));
    a.r[0] = r13;
    a.r[1] = rd32(fb + 0x24u);
    a.r[2] = 0xe0000000u;
    a.r[3] = 0u;
    a.fr[0] = rdf32(fb + 0x18u);
    a.fr[1] = rdf32(fb + 0x1cu);
    a.fr[2] = rdf32(gaddr);
    a.fr[3] = param_fr7;
    a.fr[4] = param_fr8;
    a.fr[5] = param_fr9;
    a.fr[6] = param_fr10;
    a.fr[7] = param_fr11;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(fb + 4u * i);
    }
    (void)tc_call(0x8c08f1c4u, &a);

    /* epilogue: add #0x38,r15; pops r12/r13 (entry values) and PR; rts */
    return;
}
