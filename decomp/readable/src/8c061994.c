#include "game.h"

/* XMTRX -= top saved matrix, then the matrix stack pops that entry.
 * Entry pair[i] holds (xf(14 - 2i), xf(15 - 2i)). The FPU banks are used the way
 * the original does: the popped values are staged in the front bank and the
 * results are written to xf0..xf15. Leaves FR=1, SZ=0. */
void Xmtrx_PopSub(void)
{
    XmtrxSaved *top;
    f32 savedFr12;
    f32 savedFr13;
    f32 savedFr14;
    f32 savedFr15;
    int i;

    savedFr12 = sh4_fr(12);
    savedFr13 = sh4_fr(13);
    savedFr14 = sh4_fr(14);
    savedFr15 = sh4_fr(15);

    top = g_xmtrxStack;

    /* Popped pairs 0..3 go to fr6..fr0; XMTRX xf8..xf15 is copied to fr8..fr15. */
    sh4_fschg();
    sh4_set_fr(6, top->pair[0][0]);
    sh4_set_fr(7, top->pair[0][1]);
    sh4_set_fr(4, top->pair[1][0]);
    sh4_set_fr(5, top->pair[1][1]);
    sh4_set_fr(2, top->pair[2][0]);
    sh4_set_fr(3, top->pair[2][1]);
    sh4_set_fr(0, top->pair[3][0]);
    sh4_set_fr(1, top->pair[3][1]);
    for (i = 8; i < 16; i++) {
        sh4_set_fr(i, sh4_xf(i));
    }

    /* xf8..xf15 = XMTRX - popped (popped values are in fr0..fr7). */
    sh4_fschg();
    for (i = 0; i < 8; i++) {
        sh4_set_fr(8 + i, sh4_fr(8 + i) - sh4_fr(i));
    }

    /* Switch banks; popped pairs 4..7 go to fr14..fr8 of the XMTRX bank. */
    sh4_fschg();
    sh4_frchg();
    sh4_set_fr(14, top->pair[4][0]);
    sh4_set_fr(15, top->pair[4][1]);
    sh4_set_fr(12, top->pair[5][0]);
    sh4_set_fr(13, top->pair[5][1]);
    sh4_set_fr(10, top->pair[6][0]);
    sh4_set_fr(11, top->pair[6][1]);
    sh4_set_fr(8, top->pair[7][0]);
    sh4_set_fr(9, top->pair[7][1]);

    /* fr0..fr7 = XMTRX - popped. */
    sh4_fschg();
    for (i = 0; i < 8; i++) {
        sh4_set_fr(i, sh4_fr(i) - sh4_fr(8 + i));
    }
    g_xmtrxStack = top + 1;
    sh4_set_fr(12, savedFr12);
    sh4_set_fr(13, savedFr13);
    sh4_set_fr(14, savedFr14);
    sh4_set_fr(15, savedFr15);

    /* Copy the results to the back bank (xf0..xf7). */
    sh4_fschg();
    for (i = 0; i < 8; i++) {
        sh4_set_xf(i, sh4_fr(i));
    }
    sh4_fschg();
}
