#include "common.h"

extern f32 D_00647B20;

/* Angle in radians by which the picture is turned around the line of view, blend included; nobody calls it. */
f32 cameras_getRoll(void) {
    return D_00647B20;
}
