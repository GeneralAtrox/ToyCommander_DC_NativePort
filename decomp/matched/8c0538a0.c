#include "tc_rt.h"

/* 0x8c04c7c6: Ghidra's u32 fn_8c04c7c6(u32 param_1). r4 = name, r5 = value. */
static u32 call_c7c6(u32 name, u32 value)
{
    TcArgs args = { { name, value, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(0x8c04c7c6u, &args);
}

void fn_8c0538a0(void)
{
    TcArgs args = { { 0x8c0a071cu, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r0;

    /* jsr 0x8c04c7ae, r4 = "System" */
    (void)tc_call(0x8c04c7aeu, &args);

    /* NumDevice, r5 = -1 -> global 0x8c111230 */
    r0 = call_c7c6(0x8c0a0724u, 0xffffffffu);
    wr32(0x8c111230u, r0);

    /* NumMode, r5 = -1 -> global 0x8c111eec */
    r0 = call_c7c6(0x8c0a0730u, 0xffffffffu);
    wr32(0x8c111eecu, r0);

    /* if (*(u32 *)0x8c0a89ac != 0) ModeDesiredBpp, r5 = 0 -> global 0x8c0fc438 */
    if (rd32(0x8c0a89acu) != 0u) {
        r0 = call_c7c6(0x8c0a0738u, 0u);
        wr32(0x8c0fc438u, r0);
    }

    /* ClsMode, r5 = 0 -> byte global 0x8c0a76e8 */
    r0 = call_c7c6(0x8c0a0748u, 0u);
    wr8(0x8c0a76e8u, (u8)r0);

    /* FullScreen, r5 = 1 -> global 0x8c0a7798 */
    r0 = call_c7c6(0x8c0a0750u, 1u);
    wr32(0x8c0a7798u, r0);

    /* jmp 0x8c04c7ae (tail call), r4 = 0x8c0a075c */
    args.r[0] = 0x8c0a075cu;
    (void)tc_call(0x8c04c7aeu, &args);
}
