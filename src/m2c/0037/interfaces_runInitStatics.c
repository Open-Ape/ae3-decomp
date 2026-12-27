#include "common.h"

/* Sets up the list of living message orders before the program starts. */
void interfaces_runInitStatics(void) {
    interfaces_initStatics(1, 0xFFFF);
}
