#include "common.h"

s32 DebugMenu_isOpen(s32);
s32 debugMenu_get();

/* Whether the shared debug menu, in which the switches of the trap monitor are shown, is still open; nobody calls it. */
s32 trapMonitor_isOpen(void) {
    return DebugMenu_isOpen(debugMenu_get()) != 0;
}
