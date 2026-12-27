#include "common.h"
#include "m2c_macros.h"

M2C_UNK VabMonitor_drawSelection();
M2C_UNK VabMonitor_drawSlotStatus(s32);

/* Draws the debug page for sound effects: the chosen numbers and the voices of the sound chip. */
void VabMonitor_draw(s32 arg0) {
    VabMonitor_drawSelection(arg0);
    VabMonitor_drawSlotStatus(arg0);
}
