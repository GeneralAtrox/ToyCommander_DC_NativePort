#include "game.h"

void Lib_CacheFreeBlock(void *block)
{
    Mem_FreeAligned(block);
}
