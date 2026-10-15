#include "tc_rt.h"

/* Calls target with r4..r7 set as given and no stack arguments; returns the callee's r0.
   r14 is handed back unchanged (the original never writes it) so a callee that reads it sees it. */
static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    sh4_set_r(14, sh4_r(14));
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    return tc_call(target, &a);
}

static void call_none(u32 target)
{
    (void)call_r(target, 0, 0, 0, 0);
}

/* Calls target with fr8 as its first float argument (fr4..fr11 are TcArgs.fr[0..7]). */
static u32 call_fr8(u32 target, f32 fr8, u32 r5)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    sh4_set_r(14, sh4_r(14));
    a.fr[4] = fr8;
    a.r[1] = r5;
    return tc_call(target, &a);
}

u32 fn_8c0271f0(f32 param_fr8, u32 param_r5)
{
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = 0;
    u32 r5 = param_r5;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r8 = sh4_r(8);
    u32 r9 = sh4_r(9);
    u32 r10 = sh4_r(10);
    u32 r11 = sh4_r(11);
    u32 r12 = sh4_r(12);
    u32 r13 = sh4_r(13);

    /* prologue: r13..r8 pushed below r15 = 0x8cffe000. The PR push (0x8cffdfe4) is not modelled:
       the return address is not visible to this function. */
    wr32(0x8cffdffc, r13);
    wr32(0x8cffdff8, r12);
    wr32(0x8cffdff4, r11);
    wr32(0x8cffdff0, r10);
    wr32(0x8cffdfec, r9);
    wr32(0x8cffdfe8, r8);

    call_none(0x8c066e7c);
    r3 = 0x8c0a76c8;
    r2 = rd32(r3);
    if (r2 == 0) goto L212;
    call_none(0x8c049b44);
L212:
    r13 = 0x8c0a4110;
    r10 = 2;
    r9 = 0x8c0a72d4;
    r11 = 8;
    r3 = rd32(r13);
    r12 = 0;
    if ((r10 & r3) == 0) goto L25c;
    call_none(0x8c03d8c8);
    r2 = rd32(r9);
    if (r2 == 0) goto L25c;
    r2 = rd32(r13);
    if ((r11 & r2) == 0) goto L23a;
    r0 = rd32(r13);
    if ((0x10 & r0) == 0) goto L25c;
L23a:
    r2 = 0x8c0df500;
    r3 = rd32(r2);
    if (r3 != 0) goto L25c;
    r3 = 0x8c0a72d4;
    r4 = rd32(r3);
    r0 = call_r(0x8c0144da, r4, r5, r6, r7);
    if (r0 == 0) goto L25c;
    r0 = 0x220;
    r1 = rd32(r9);
    r3 = rd32(r1 + r0);
    wr32(r3 + 0xc, r12);
    r3 = rd32(r9);
    r2 = rd32(r3 + r0);
    wr32(r2 + 0x10, r12);

L25c:
    r2 = 0x8c0df500;
    r3 = rd32(r2);
    if (r3 == 0) goto L26c;
    r1 = 0x8c0fc0c4;
    r3 = rd32(r1);
    if (r3 != 0) goto L274;
L26c:
    r3 = 0x8c0fc0c4;
    r0 = rd32(r3);
    if ((r0 & 6) == 0) goto L27e;
L274:
    call_none(0x8c049820);
    r0 = 1;
    goto EPI;

L27e:
    r4 = rd32(r13);
    r8 = 1;
    r3 = r4;
    if ((r8 & r3) == 0) goto L28c;
    r0 = 1;
    goto EPI;
L28c:
    if ((r10 & r4) == 0) goto L2c8;
    call_none(0x8c027d60);
    goto L2d8;
L2c8:
    r4 = rd32(r9);
    if (r4 == 0) goto L2d8;
    r0 = 0x220;
    r0 = rd32(r4 + r0);
    r0 = rd32(r0 + 8);
    if ((r0 & 1) != 0) {
        r0 = 1;
        goto EPI;
    }

L2d8:
    r2 = rd32(r13);
    r9 = 0x10;
    if ((r9 & r2) == 0) goto L30c;
    r1 = rd32(r13);
    r3 = 0x400;
    if ((r3 & r1) != 0) goto L344;
    call_none(0x8c052196);
    r3 = 0x8c0a7788;
    r0 = rd32(r3);
    if (r0 != 2) goto L2fc;
    call_r(0x8c04c048, 1, r5, r6, r7);
L2fc:
    r2 = rd32(r13);
    r3 = 0x400;
    r2 = r2 | r3;
    wr32(r13, r2);
    call_none(0x8c019eaa);
    goto L344;

L30c:
    r1 = rd32(r13);
    r3 = 0x200;
    if ((r3 & r1) == 0) goto L322;
    call_none(0x8c0109e2);
    r2 = rd32(r13);
    r3 = 0xfffffdff;
    r2 = r2 & r3;
    wr32(r13, r2);
L322:
    r1 = rd32(r13);
    r3 = 0x400;
    if ((r3 & r1) == 0) goto L344;
    r2 = 0x8c0a7788;
    r0 = rd32(r2);
    if (r0 != 2) goto L338;
    call_r(0x8c04c048, 2, r5, r6, r7);
L338:
    r2 = rd32(r13);
    r3 = 0xfffffbff;
    r2 = r2 & r3;
    wr32(r13, r2);
    call_none(0x8c019ec4);

L344:
    r4 = rd32(r13);
    r3 = 0x40;
    if ((r4 & r3) == 0) goto L3c8;
    call_none(0x8c027124);
    r2 = 0;
    r6 = 0x8c0a5c08;
    r3 = 0x8c0d21c8;
    r7 = 2;
    r4 = 0x8c09f888;
    wr32(0x8cffdfe0, r2);
    wr32(0x8cffdfdc, r2);
    r5 = rd32(r3);
    sh4_set_r(8, r8);
    r0 = call_r(0x8c058e4c, r4, r5, r6, r7);
    if (r0 == 0) {
        r0 = 1;
        goto EPI;
    }
    r4 = 0x8c09f86c;
    r5 = 0x8c0a5c08;
    call_r(0x8c04c7ea, r4, r5, r6, r7);
    r0 = rd32(r13);
    r3 = 0xffffffef;
    r0 = r0 | 4;
    r2 = r0;
    r2 = r2 & r3;
    wr32(r13, r2);
    r2 = 0xffffffbf;
    r1 = rd32(r13);
    r1 = r1 & r2;
    wr32(r13, r1);
    goto L3f4;

L3c8:
    r2 = r4;
    if ((r11 & r2) == 0) goto L3e4;
    r1 = 0x10;
    if ((r4 & r1) != 0) goto L3e4;
    call_none(0x8c018ff0);
    r3 = rd32(r13);
    if ((r9 & r3) == 0) goto L3e4;
    goto L5c8;

L3e4:
    r4 = 0x8c0a4131;
    r3 = rd8(r4);
    if (r3 == 0) goto L3f4;
    wr8(r4, (u8)r12);
    sh4_set_r(8, r8);
    call_r(0x8c026fc0, 0, r5, r6, r7);

L3f4:
    r0 = rd32(r13);
    if ((r0 & 4) == 0) goto L436;
    r1 = 0x8c0a5ac4;
    r3 = rd32(r13);
    r3 = r3 | r11;
    wr32(r13, r3);
    r2 = rd32(r1);
    if (r2 == 0) goto L40c;
    r4 = 1;
    goto L40e;
L40c:
    r4 = 0;
L40e:
    call_r(0x8c058012, r4, r5, r6, r7);
    r2 = 0x8c0a7788;
    r0 = rd32(r2);
    if (r0 != 2) goto L422;
    call_r(0x8c04c048, 2, r5, r6, r7);
L422:
    sh4_set_r(8, r8);
    call_r(0x8c026fc0, 1, r5, r6, r7);
    r2 = rd32(r13);
    r3 = 0xfffffffb;
    r2 = r2 & r3;
    r0 = r2;
    r0 = r0 | 0x20;
    wr32(r13, r0);

L436:
    r2 = 0x8c0a4130;
    r3 = rd8(r2);
    if (r3 == 0) goto L474;
    /* 8c02743e: epilogue (pops r8..r13, PR), then jmp to 8c022e04 */
    sh4_set_r(8, rd32(0x8cffdfe8));
    return call_r(0x8c022e04, r4, r5, r6, r7);

L474:
    r4 = rd32(r13);
    r2 = r4;
    if ((r11 & r2) == 0) goto L488;
    r1 = 0x10;
    if ((r4 & r1) != 0) goto L488;
    call_fr8(0x8c01910c, param_fr8, r5);

L488:
    call_none(0x8c04ab72);
    r2 = rd32(r13);
    if ((r2 & r9) == 0) goto L4aa;
    r1 = rd32(r13);
    r3 = 0x200;
    if ((r3 & r1) != 0) goto L4aa;
    call_none(0x8c010948);
    r2 = rd32(r13);
    r3 = 0x200;
    r2 = r2 | r3;
    wr32(r13, r2);

L4aa:
    r4 = rd32(r13);
    r9 = 0x8c0d21d8;
    if ((r4 & r11) == 0) goto L500;
    r2 = 0x20;
    if ((r4 & r2) == 0) goto L500;
    r1 = 0x200;
    if ((r4 & r1) != 0) goto L500;
    r1 = 0x8c0a5ac4;
    r2 = 0x8c0d21d0;
    wr32(r2, r8);
    r3 = rd32(r1);
    if (r3 == 0) goto L4f0;
    r0 = 0x8c0d21d4;
    r3 = rd32(r0);
    if (r3 != 0) goto L4d4;
    wr32(r9, r10);
L4d4:
    r3 = 0x8c0d21d4;
    wr32(r3, r8);
    r2 = rd32(r9);
    if (r2 == 0) goto L4f4;
    call_r(rd32(0x8c0fc460), r4, r5, r6, r7);
    call_r(0x8c057a86, 0, r5, r6, r7);
    goto L4f4;
L4f0:
    r3 = 0x8c0d21d4;
    wr32(r3, r12);
L4f4:
    r1 = 0x8c0fc460;
    r2 = rd32(r1);
    r0 = call_r(r2, r4, r5, r6, r7);
    r4 = r0;
    goto L552;

L500:
    r4 = 0x220;
    r3 = 0x8c0d21d4;
    r2 = 0x8c0d21d0;
    wr32(r2, r12);
    wr32(r3, r12);
    r1 = rd32(r13);
    r1 = r1 & r4;
    if (r1 != r4) goto L548;
    r0 = call_r(0x8c01096e, r4, r5, r6, r7);
    goto L550;
L548:
    r0 = call_r(rd32(0x8c0fc460), r4, r5, r6, r7);
L550:
    r4 = r0;

L552:
    if (r4 == 0) goto L5b8;
    r3 = 0x8c0d21d0;
    r2 = rd32(r3);
    if (r2 == 0) goto L56a;
    call_none(0x8c01937c);
    call_none(0x8c017e88);

L56a:
    r2 = rd32(r13);
    if ((r2 & r10) == 0) goto L576;
    call_none(0x8c027dba);

L576:
    r1 = 0x8c0d21d4;
    r3 = rd32(r1);
    if (r3 == 0) goto L5b0;
    r3 = rd32(r9);
    if (r3 == 0) goto L5a6;
    r3 = 0x8c0a72f4;
    r0 = rd32(r3);
    if (r0 != 3) goto L5a0;
    call_r(0x8c057a86, 0, r5, r6, r7);
    r2 = 0x8c0fc460;
    r3 = rd32(r2);
    call_r(r3, r4, r5, r6, r7);
    call_none(0x8c0404a6);
L5a0:
    r0 = rd32(r9);
    r0 = r0 - 1;
    wr32(r9, r0);
L5a6:
    call_r(0x8c057a86, 1, r5, r6, r7);
    goto L5b8;
L5b0:
    r2 = 0x8c0fc464;
    r3 = rd32(r2);
    call_r(r3, r4, r5, r6, r7);

L5b8:
    r4 = 0x8c0a7304;
    r3 = 0;
    r2 = rd32(r4);
    if (!(r2 > r3)) goto L5c8;
    r0 = rd32(r4);
    r0 = r0 - 1;
    wr32(r4, r0);

L5c8:
    r0 = 0;

EPI:
    sh4_set_r(8, rd32(0x8cffdfe8));
    return r0;
}
