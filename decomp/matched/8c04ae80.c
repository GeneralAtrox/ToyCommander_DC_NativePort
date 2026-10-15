#include "tc_rt.h"

s32 fn_8c04ae80(void)
{
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;

    r6 = 0x00000100u;               /* mov.w 0x8c04aebe,r6 (= 256) */
    r7 = 0x8c0da2b4u;               /* mov.l 0x8c04aec0,r7 (global 8c0da2b4) */
    r6 = r6 + r7;                   /* add r7,r6 */
    r4 = r7;                        /* mov r7,r4 */
    r5 = 0;                         /* _mov #0x0,r5 */
    if (r4 >= r6) {                 /* cmp/hs r6,r4 ; bt/s 0x8c04aeba */
        return (s32)r5;
    }
    do {
        r0 = rd32(r4);              /* mov.l @r4,r0 */
        if (r0 != 0xffffffffu) {    /* cmp/eq #-1,r0 ; bt/s skips the add */
            r5 = r5 + 1;            /* add #1,r5 */
        }
        r4 = r4 + 4;                /* _add #4,r4 */

        r0 = rd32(r4);
        if (r0 != 0xffffffffu) {
            r5 = r5 + 1;
        }
        r4 = r4 + 4;

        r0 = rd32(r4);
        if (r0 != 0xffffffffu) {
            r5 = r5 + 1;
        }
        r4 = r4 + 4;

        r0 = rd32(r4);
        if (r0 != 0xffffffffu) {
            r5 = r5 + 1;
        }
        r4 = r4 + 4;
    } while (r4 < r6);              /* cmp/hs r6,r4 ; bf 0x8c04ae8e */

    return (s32)r5;                 /* rts ; _mov r5,r0 */
}
