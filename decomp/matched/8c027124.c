#include "tc_rt.h"

/* Fills the callee's stack words with what the original has at @(0,r15)..@(28,r15) at the call. */
static void load_stack_words(TcArgs *args)
{
    u32 i;

    for (i = 0u; i < 8u; i++) {
        args->s[i] = rd32(0x8cffdff8u + i * 4u);
    }
}

void fn_8c027124(void)
{
    TcArgs args = {0};
    u32 uVar1;
    u32 iVar2;

    /* mov.l r13,@-r15 */
    wr32(0x8cffdffcu, sh4_r(13));
    /* sts.l PR,@-r15 */
    /* jsr @r3 (0x8c04c7b6) with r4 = "LastMission" */
    args.r[0] = 0x8c09f86cu;
    load_stack_words(&args);
    uVar1 = tc_call(0x8c04c7b6u, &args);

    /* jsr @r2 (0x8c068320) with r4 = r0 */
    args.r[0] = uVar1;
    load_stack_words(&args);
    iVar2 = tc_call(0x8c068320u, &args);

    /* cmp/hi r3,r0 with r3 = 0: T = r0 != 0 */
    if (iVar2 != 0u) {
        /* jsr @r2 (0x8c067e88) with r0 = "\SCENE\", r1 = r13 = uVar1 */
        args.r[0] = iVar2;
        args.rlo[0] = 0x8c0a5c08u;
        args.rlo[1] = uVar1;
        args.rlo[2] = 0x8c067e88u;
        args.rlo[3] = 0u;
        load_stack_words(&args);
        tc_call(0x8c067e88u, &args);
    }

    /* lds.l @r15+,PR ; rts ; mov.l @r15+,r13 */
}
