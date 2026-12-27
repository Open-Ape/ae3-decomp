#include "common.h"

struct Name;

/* Run at the start of the program to make the map of motion sequences. */
void pathSequencePlayer_runInitStatics(void) {
    pathSequencePlayer_initStatics(1, 0xFFFF);
}
