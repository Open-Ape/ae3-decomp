#include "common.h"
#include "m2c_macros.h"

M2C_UNK characterSets_delete();
M2C_UNK letterMetrics_delete();
M2C_UNK tags_deleteHandlers();
M2C_UNK tasks_destroy();

/* Gives back all parts that were set up for texts, at the end of the program. */
void TextSystem_onExit(void) {
    tasks_destroy();
    scrollConsoles_destroy();
    tags_deleteHandlers();
#ifndef VERSION_SCPS_15096
    letterMetrics_delete();
    characterSets_delete();
#endif
}
