#include "common.h"

extern s32 D_006999BC;

/* Clears the pointer to the shared stage object while that object is being removed. */
void trapSingle_forget(void) {
    D_006999BC = 0;
}
