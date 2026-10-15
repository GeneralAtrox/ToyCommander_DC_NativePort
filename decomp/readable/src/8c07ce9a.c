#include "game.h"

/* Sets bits in a word while the item is disabled (enabled == 0), clears them while it is enabled. */
static void SetDisabledBits(u32 *word, u32 bits, s32 enabled)
{
    if (enabled == 0) {
        *word |= bits;
    } else {
        *word &= ~bits;
    }
}

/* Enables or disables a window item. A bar-like item or a value item with the scale-one
 * extra also mark the words at +0x68 and +0xbc. A list box is passed on to the
 * scroll bar of the same id, which is then handled the same way. */
u32 Lib_WindowItemApplyEnabled(LibWindow *window, LibWinItem *item, s32 enabled)
{
    u32 type;

    if (item == NULL) {
        return 0;
    }

    g_libWindowsDirty = 1;

    for (;;) {
        SetDisabledBits(&item->style, LIB_ITEM_STYLE_DISABLED, enabled);
        if (enabled == 0 && window->focus_id == item->id) {
            window->focus_id = -1;
        }

        type = item->type;

        if (type == LIB_ITEM_BAR_SLIDER || type == LIB_ITEM_BAR_GAUGE ||
            type == LIB_ITEM_SCROLLBAR || type == LIB_ITEM_BAR_PROGRESS) {
            /* Words past the end of LibWinItem (0x54 bytes); the disabled bit is 0x400 as in item->style. */
            SetDisabledBits((u32 *)((u8 *)item + 0x68), 0x400u, enabled);
            SetDisabledBits((u32 *)((u8 *)item + 0xbc), 0x400u, enabled);
            return 1;
        }

        if (type == LIB_ITEM_LISTBOX) {
            item = Lib_WindowFindItemByType(window, item->id, LIB_ITEM_SCROLLBAR);
            if (item == NULL) {
                return 1;
            }
            continue;
        }

        if (type == LIB_ITEM_VALUE && *(f32 *)&item->extra == 65536.0f) {
            SetDisabledBits((u32 *)((u8 *)item + 0x68), 0x400u, enabled);
        }

        return 1;
    }
}
