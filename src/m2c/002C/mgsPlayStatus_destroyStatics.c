#include "common.h"

/* Entry in the list for the end of the program; the record needs no cleaning, so nothing happens. */
void mgsPlayStatus_destroyStatics(void) {
    mgsPlayStatus_initStatics(0, 0xFFFF);
}
