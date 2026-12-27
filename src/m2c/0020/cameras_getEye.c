#include "common.h"

extern s128 D_00647AF0;

/* Position from which the picture is seen now, with blend and shake. */
s128 cameras_getEye(void) {
    return D_00647AF0;
}
