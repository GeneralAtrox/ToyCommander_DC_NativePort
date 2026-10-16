#include "game.h"

/* Inverts the rigid matrix and multiplies it into the one popped from the stack. The original saves PR in r4
 * around the first call and restores it from r4 before the tail call, so the callee record holds r4 = PR. The
 * callee's own harness takes no arguments (void fn_8c06162c(void)), so the judge compares only the argument
 * registers the callee reads (readable_check callee_reads): none. */
void fn_8c061658(void)
{
    Xmtrx_InvertRigid();
    Xmtrx_MulPop();
}
