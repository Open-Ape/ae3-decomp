#include "common.h"

/* Destroys the static objects of the camera file at the end of the program. */
void cameras_destroyStatics(void) {
    cameras_initStatics(0, 0xFFFF);
}
