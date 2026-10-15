#include "game.h"

/* Skips one named argument in a script: the name string (with its NUL terminator),
 * then the value expression if the argument type has one. Returns the new pc. */
const u8 *Script_SkipNamedArg(const u8 *pc, s32 arg_type)
{
    ScriptCtx ctx;

    ctx.pc = pc + strlen((const char *)pc) + 1;

    if (arg_type == SCRIPT_ARG_FLOAT) {
        Script_EvalFloat(&ctx);
    } else if (arg_type == SCRIPT_ARG_INT || arg_type == 3 || arg_type == 4 || arg_type == 5) {
        Script_EvalInt(&ctx);
    }

    return ctx.pc;
}
