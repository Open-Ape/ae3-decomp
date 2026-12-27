#include "common.h"

/* Runs at program start and prepares the constant values of the file for enemies in the water. */
void wat_runInitStatics(void) {
    wat_initStatics(1, 0xFFFF);
}
