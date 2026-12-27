#include "common.h"

/* Makes the static objects of the camera file at the start of the program. */
void cameras_runInitStatics(void) {
    cameras_initStatics(1, 0xFFFF);
}
