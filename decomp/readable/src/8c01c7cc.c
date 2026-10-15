#include "game.h"

/* Script op: the text id of the menu item whose index is the script's int operand. */
s32 ScriptOp_GetMenuItemText(ScriptCtx *ctx)
{
    s32 index = Script_EvalInt(ctx);

    return MenuItem_GetTextId(index);
}
