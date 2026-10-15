#include "tc_rt.h"

s32 fn_8c0525ba(u32 param_1, s32 param_2)
{
    u32 r4 = param_1;
    s32 r5 = param_2;
    u32 r0;
    s32 r2;

    /* LAB_8c0525be: null pointer -> reload from global 0x8c0fc384 */
    if (r4 == 0u) {
        r4 = rd32(0x8c0fc384u);
    }
    /* LAB_8c0525c2 */
    r0 = rd32(r4 + 8u);
    if (r0 != 0xFFFFFFFFu) {
        /* LAB_8c0525c8: tail call jmp @r3 to 8c074884 with r4, r5 */
        TcArgs args = {{r4, (u32)r5, 0u, 0u},
                       {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                       {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
        return (s32)tc_call(0x8c074884u, &args);
    }
    /* LAB_8c0525ce */
    r2 = (s32)rd32(r4);
    if (r5 >= r2) {
        /* LAB_8c0525e8 */
        return 0;
    }
    /* LAB_8c0525d4: r0 = (r5 << 2 + r5) << 2 << 1 = r5 * 40, plus *(r4+4) */
    r0 = (u32)r5 * 40u;
    r0 = r0 + rd32(r4 + 4u);
    return (s32)r0;
}
