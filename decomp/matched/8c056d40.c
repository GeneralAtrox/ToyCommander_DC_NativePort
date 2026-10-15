#include "tc_rt.h"

/* Fills the callee's stack words @(0..28,sp) into s[0..7]. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c056d40(void)
{
    TcArgs args = {0};
    u32 p;
    u32 sel;
    u32 r5;
    u32 r7;
    u32 r0;

    /* 8c056d46..8c056d5a: *(f32*)0x8c0fce18 = (f32)(s32)P->[0xc]; *(f32*)0x8c0fce1c = 1.0f */
    wrf32(0x8c0fce18, (f32)(s32)rd32(rd32(0x8c0a77f0) + 0xc));
    wrf32(0x8c0fce1c, 1.0f);

    /* 8c056d5c..8c056d68: r4 = P->[8], r5 = P->[0xc], r6 = *P & 0x20000; bsr 8c056a50 (r15 = 0x8cffdff4) */
    args.r[2] = rd32(rd32(0x8c0a77f0)) & 0x20000;
    args.r[1] = rd32(rd32(0x8c0a77f0) + 0xc);
    args.r[0] = rd32(rd32(0x8c0a77f0) + 0x8);
    fill_stack_args(&args, 0x8cffdff4);
    r0 = tc_call(0x8c056a50, &args);

    /* 8c056d6c..8c056d6e: *(u32*)0x8c0a7878 = r0 */
    wr32(0x8c0a7878, r0);

    /* 8c056d70..8c056d82: r5 = 1 / 4 / 5 / 0 from P->[4] compared with 0xf / 0x18 / 0x20 */
    sel = rd32(rd32(0x8c0a77f0) + 0x4);
    if (sel == 0xf) {
        r5 = 1;
    } else if (sel == 0x18) {
        r5 = 4;
    } else if (sel == 0x20) {
        r5 = 5;
    } else {
        r5 = 0;
    }

    /* 8c056d96..8c056da8: r7 = *P; stack local at r15 = 0x8cffdff4 holds r7;
     * r4 = *(0x8c0a7878); r6 = local & 0x200; r7 = r7 & 0x400 */
    p = rd32(0x8c0a77f0);
    r7 = rd32(p);
    wr32(0x8cffdff4, r7);
    args.r[0] = rd32(0x8c0a7878);
    args.r[1] = r5;
    args.r[2] = rd32(0x8cffdff4) & 0x200;
    args.r[3] = r7 & 0x400;

    /* 8c056dac..8c056db2: epilogue restores PR and r13 (r15 back to 0x8cffe000), then jmp 8c06bf7c */
    fill_stack_args(&args, 0x8cffe000);
    (void)tc_call(0x8c06bf7c, &args);
}
