#include "game.h"

/* Installs the pad hooks, allocates the pad ports and reads the devices once. */
u32 Lib_InputInit(void)
{
    g_padReadFn = (PadReadFn)Lib_PadReadSlot;
    g_inputHookFn = (InputHookFn)Lib_PadRefresh;
    g_padNameFn = Lib_PadGetName;

    Lib_PadAllocPorts();
    pdExecPeripheralServer();
    Lib_PadRefresh();

    return 1;
}
