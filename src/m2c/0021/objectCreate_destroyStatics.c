#include "common.h"

/* Destroys the static object of the file that creates the stage objects, at the end of the program. */
void objectCreate_destroyStatics(void) {
    objectCreate_initStatics(0, 0xFFFF);
}
