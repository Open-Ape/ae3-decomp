#include "common.h"

/* Makes the static object of the file that creates the stage objects, at the start of the program. */
void objectCreate_runInitStatics(void) {
    objectCreate_initStatics(1, 0xFFFF);
}
