#include "game.h"

/* Element-wise XMTRX += (top saved matrix), then pops it off g_xmtrxStack.
 * The halves are staged through the two FPU banks; fr12..fr15 end up with their entry values. */

/* fadd FRm,FRn with FPSCR.SZ=0: FRn = FRn + FRm */
static void fadd_fr(int n, int m)
{
    sh4_set_fr(n, sh4_fr(n) + sh4_fr(m));
}

/* Loads four saved pairs, starting at pair[first], into fr14..fr8 (SZ=1). */
static void load_saved_pairs(XmtrxSaved *saved, int first)
{
    int i;

    for (i = 0; i < 4; i++) {
        sh4_set_fr(14 - 2 * i, saved->pair[first + i][0]);
        sh4_set_fr(15 - 2 * i, saved->pair[first + i][1]);
    }
}

void Xmtrx_PopAdd(void)
{
    XmtrxSaved *top;
    f32 entryFr12;
    f32 entryFr13;
    f32 entryFr14;
    f32 entryFr15;
    int n;

    entryFr12 = sh4_fr(12);
    entryFr13 = sh4_fr(13);
    entryFr14 = sh4_fr(14);
    entryFr15 = sh4_fr(15);
    top = g_xmtrxStack;

    /* Upper half of the saved matrix in fr8..fr15, XMTRX upper half copied into fr0..fr7. */
    sh4_fschg();
    load_saved_pairs(top, 0);
    for (n = 0; n < 8; n++) {
        sh4_set_fr(n, sh4_xf(n + 8));
    }

    sh4_fschg();
    for (n = 8; n < 16; n++) {
        fadd_fr(n, n - 8);
    }

    /* Switch banks: the lower half of the saved matrix goes into the other bank. */
    sh4_fschg();
    sh4_frchg();
    load_saved_pairs(top, 4);

    sh4_fschg();
    for (n = 8; n < 12; n++) {
        fadd_fr(n, n - 8);
    }
    sh4_set_fr(12, entryFr12);
    sh4_set_fr(13, entryFr13);
    sh4_set_fr(14, entryFr14);
    sh4_set_fr(15, entryFr15);

    /* Write the sums back into XMTRX (xf0..xf15). */
    sh4_fschg();
    for (n = 0; n < 8; n++) {
        sh4_set_xf(n, sh4_fr(n + 8));
    }
    sh4_fschg();

    g_xmtrxStack = top + 1;
}
