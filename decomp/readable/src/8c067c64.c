#include "game.h"

/* Signed 32-bit divide, built as the SH-4 div0s/div1 non-restoring sequence
 * (the 64-bit dividend is the sign-extended dividend). Division by zero sets
 * g_errno to SHC_ERRNO_DIV0 and returns 0. */
s32 Shc_DivS32(s32 divisor, s32 dividend)
{
    u32 divisorBits = (u32)divisor;
    u32 dividendNegative;
    u32 divisorNegative;
    u32 remainder;
    u32 quotient;
    u32 quotientSign;
    u32 flagQ;
    u32 flagT;
    u32 bitIndex;

    if (divisorBits == 0u) {
        g_errno = SHC_ERRNO_DIV0;
        return 0;
    }

    dividendNegative = (u32)dividend >> 31;
    divisorNegative = divisorBits >> 31;

    /* Sign-extension word of the dividend and the dividend itself, adjusted by its sign. */
    remainder = 0u - dividendNegative;
    quotient = (u32)dividend - dividendNegative;

    flagQ = remainder >> 31;
    flagT = flagQ ^ divisorNegative;

    quotientSign = quotient >> 31;
    quotient = (quotient << 1) | flagT;
    flagT = quotientSign;

    for (bitIndex = 0u; bitIndex < 32u; bitIndex++) {
        u32 previousQ = flagQ;
        u32 remainderTop = remainder >> 31;
        u32 shifted = (remainder << 1) | flagT;
        u32 result;
        u32 carry;
        u32 outgoingSign;

        if (previousQ == divisorNegative) {
            result = shifted - divisorBits;
            carry = (result > shifted) ? 1u : 0u;
        } else {
            result = shifted + divisorBits;
            carry = (result < shifted) ? 1u : 0u;
        }

        flagQ = remainderTop ^ divisorNegative ^ carry;
        flagT = (flagQ == divisorNegative) ? 1u : 0u;
        remainder = result;

        outgoingSign = quotient >> 31;
        quotient = (quotient << 1) | flagT;
        flagT = outgoingSign;
    }

    quotient = quotient + flagT;
    return (s32)quotient;
}
