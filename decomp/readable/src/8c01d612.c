#include "game.h"

/* Restores the current entity's motion; the script operand is unused. */
s32 ScriptOp_RestoreMotion(ScriptCtx *ctx)
{
    (void)ctx;
    Entity_RestoreMotion(g_currentEntityId);
    return 0;
}
