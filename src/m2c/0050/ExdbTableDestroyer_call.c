#include "common.h"
#include "m2c_macros.h"

/* Deletes one loaded settings table of the list if it exists; called for each entry when the tables of the game or of
 * a stage are dropped. */
void ExdbTableDestroyer_call(s32 arg0, s32 arg1, void **arg2) {
    if (arg2 != NULL) {
        M2C_FIELD(*arg2, void (**)(void **, s32), 4)(arg2, arg1);
    }
}
