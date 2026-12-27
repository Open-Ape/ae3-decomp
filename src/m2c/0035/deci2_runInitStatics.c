#include "common.h"

/* Called once at the start of the program to create the static objects of this file. */
void deci2_runInitStatics(void) {
    deci2_initStatics(1, 0xFFFF);
}
