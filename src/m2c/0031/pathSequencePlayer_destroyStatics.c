#include "common.h"

struct Name;

/* Run at the end of the program to destroy the map of motion sequences. */
void pathSequencePlayer_destroyStatics(void) {
    pathSequencePlayer_initStatics(0, 0xFFFF);
}
