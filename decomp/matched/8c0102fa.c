#include "tc_rt.h"

u32 fn_8c0102fa(void)
{
    /* sts.l PR,@-r15 / lds.l @r15+,PR: the return address is saved and
     * restored around the calls. r15 is not visible here, so the stack slot
     * is not written; PR is not otherwise observable. */
    TcArgs args;
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    /* bsr 0x8c0102b2 */
    tc_call(0x8c0102b2u, &args);
    /* bsr 0x8c010278 */
    tc_call(0x8c010278u, &args);
    /* jsr @r3 -> 0x8c041186 */
    tc_call(0x8c041186u, &args);
    /* jsr @r2 -> 0x8c03278c */
    tc_call(0x8c03278cu, &args);

    /* mov #0x1,r0 */
    return 1;
}
