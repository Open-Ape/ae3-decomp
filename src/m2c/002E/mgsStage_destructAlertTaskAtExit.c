#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSAlertTask_destruct(M2C_UNK **);
extern M2C_UNK *D_00741828;

/* Destroys the static alarm process at the end of the program. */
void mgsStage_destructAlertTaskAtExit(void) {
    MGSAlertTask_destruct(&D_00741828);
}
