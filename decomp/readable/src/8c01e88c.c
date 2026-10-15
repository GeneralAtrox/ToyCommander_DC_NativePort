#include "game.h"

/* Resumes the entity whose id is the script's next integer operand. */
s32 ScriptOp_ResumeEntity(ScriptCtx *ctx)
{
    s32 id = Script_EvalInt(ctx);

    Entity_ResumeById(id);
    return 0;
}
