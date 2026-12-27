#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK operator_delete(s32 *);

void PathSequencePlayer_destruct_base(s32 **arg0) {
    s32 *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_t7, void **, 8), s8 *, 0xA1) = 1;
        operator_delete(temp_t7);
    }
}
