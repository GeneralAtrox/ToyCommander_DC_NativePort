#include "game.h"

/* Script op: evaluates two int operands from the script and runs the name entry menu. */
s32 ScriptOp_NameEntry(ScriptCtx *ctx)
{
    s32 alt_title;
    s32 second;

    alt_title = Script_EvalInt(ctx);
    second = Script_EvalInt(ctx);
    return Menu_RunNameEntry(alt_title);
}
