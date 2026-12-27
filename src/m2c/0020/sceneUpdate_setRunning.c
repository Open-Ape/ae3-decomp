#include "common.h"

extern s32 D_00647B70;

/* Lets stage states enable scene animation and weather during play or suspend them during pauses, costume changes,
 * catches and exits. */
void sceneUpdate_setRunning(s32 arg0) {
    D_00647B70 = arg0;
}
