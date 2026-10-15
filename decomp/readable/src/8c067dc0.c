#include "game.h"

/* One SH-4 DIV1 step of a non-restoring division. The remainder is shifted left with the quotient bit *t coming
 * in at the bottom; the divisor is subtracted when the remainder's sign *q equals the divisor's sign, added
 * otherwise. The new remainder sign goes back to *q and the next quotient bit to *t. */
static u32 div1_step(u32 remainder, u32 divisor, u32 divisorSign, u32 *q, u32 *t)
{
    u32 topBit = remainder >> 31;
    u32 shifted = (remainder << 1) | *t;
    u32 result;
    u32 carry;

    if (*q == divisorSign) {
        result = shifted - divisor;
        carry = (shifted < divisor) ? 1u : 0u;
    } else {
        result = shifted + divisor;
        carry = (result < shifted) ? 1u : 0u;
    }
    *q = topBit ^ divisorSign ^ carry;
    *t = (*q == divisorSign) ? 1u : 0u;
    return result;
}

/* Signed 32-bit division with the SH-4 DIV0S/DIV1 sequence. The high word of the result is the quotient bits and
 * the low word is the remainder. Division by zero sets g_errno to SHC_ERRNO_DIV0 and returns the address of
 * g_errno in the high word. */
u64 Shc_ModS32(s32 divisor, s32 dividend)
{
    u32 divisorBits = (u32)divisor;
    u32 dividendBits = (u32)dividend;
    u32 dividendSign = dividendBits >> 31;
    u32 divisorSign = divisorBits >> 31;
    u32 remainder;
    u32 quotient;
    u32 q;
    u32 t;
    u32 step;

    if (divisor == 0) {
        g_errno = SHC_ERRNO_DIV0;
        return (u64)(u32)(uintptr_t)&g_errno << 32;
    }

    /* The 64-bit dividend is sign-extended into remainder:quotient; a negative dividend loses 1 at the bottom. */
    remainder = 0u - dividendSign;
    quotient = dividendBits - dividendSign;

    q = remainder >> 31;
    t = q ^ divisorSign;
    for (step = 0; step < 32; step++) {
        u32 shiftedOut = quotient >> 31;

        quotient = (quotient << 1) | t;
        t = shiftedOut;
        remainder = div1_step(remainder, divisorBits, divisorSign, &q, &t);
    }

    /* If the final remainder's sign differs from the dividend's, one more step with the shifted-back remainder
     * corrects it. */
    q = remainder >> 31;
    if (q != dividendSign) {
        t = remainder & 1u;
        remainder = (u32)((s32)remainder >> 1);
        remainder = div1_step(remainder, divisorBits, divisorSign, &q, &t);
    }

    remainder = remainder + dividendSign;
    return ((u64)quotient << 32) | (u64)remainder;
}
