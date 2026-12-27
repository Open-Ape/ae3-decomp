#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK operator_delete(void *);

/* Ends the running motion sequence of a monkey, if there is one, and leaves the player empty. */
void PathSequencePlayer_stop(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_t7, void **, 8), s8 *, 0xA1) = 1;
        operator_delete(temp_t7);
    }
    *arg0 = NULL;
}
