#include "common.h"
#include "m2c_macros.h"

M2C_UNK cinemaMainMenu_initStatics(M2C_UNK, M2C_UNK);

/* Runs at the start of the program for the static objects of the file of the main menu, which need no work. */
void cinemaMainMenu_runInitStatics(void) {
    cinemaMainMenu_initStatics(1, 0xFFFF);
}
