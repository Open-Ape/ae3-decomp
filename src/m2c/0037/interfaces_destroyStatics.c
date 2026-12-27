#include "common.h"

/* Frees the list of living message orders when the program ends. */
void interfaces_destroyStatics(void) {
    interfaces_initStatics(0, 0xFFFF);
}
