#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayStatusBackup_destruct(M2C_UNK **);
M2C_UNK PlayStatusBackup_restore(M2C_UNK **, M2C_UNK);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK **D_0072D4D0;
extern s8 D_0072D4D8;

/* Puts back the state of the main game that was saved when the minigame was opened; used on the way back to the travel
 * station. */
void mgsTitle_restorePlayStatus(void) {
    M2C_UNK **temp_s0;

    if (D_0072D4D8 == 0) {
        D_0072D4D8 = 1;
        D_0072D4D0 = NULL;
    }
    if (D_0072D4D0 != NULL) {
        PlayStatusBackup_restore(D_0072D4D0, 0);
        temp_s0 = D_0072D4D0;
        if (temp_s0 != NULL) {
            PlayStatusBackup_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        D_0072D4D0 = NULL;
    }
}
