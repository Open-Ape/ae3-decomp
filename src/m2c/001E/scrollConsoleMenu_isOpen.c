#include "common.h"

s32 DebugMenu_isOpen(s32);
s32 debugMenu_get();

/* Whether the shared debug menu, in which the switches of the scroll consoles are shown, is still open. Nobody calls it. */
s32 scrollConsoleMenu_isOpen(void) {
    return DebugMenu_isOpen(debugMenu_get()) != 0;
}
