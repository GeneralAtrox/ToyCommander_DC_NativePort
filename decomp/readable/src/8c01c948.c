#include "game.h"

/* Evaluates the command's integer operand and passes it to the front end. */
s32 ScriptOp_FrontEndCommand(ScriptCtx *ctx)
{
    s32 cmd = Script_EvalInt(ctx);

    return FrontEnd_Command(cmd);
}
