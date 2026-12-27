#include "common.h"

extern void *D_00693C84;
extern void *D_00693C88;

/* Starts a walk through all security cameras of the area; the radar does this in each frame before it draws them. */
void MGSMonicaEntity_rewindCameras(void) {
    D_00693C88 = D_00693C84;
}
