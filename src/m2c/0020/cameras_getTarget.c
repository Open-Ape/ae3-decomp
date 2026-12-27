#include "common.h"

extern s128 D_00647B00;

/* Point that the picture looks at now, with blend and shake. */
s128 cameras_getTarget(void) {
    return D_00647B00;
}
