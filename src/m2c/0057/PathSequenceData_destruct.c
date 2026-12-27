#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_deleteArray(M2C_UNK *);

/* Frees the lists of spans, effects and sounds of one motion sequence. */
void PathSequenceData_destruct(M2C_UNK **arg0) {
    M2C_UNK *temp_t7;
    M2C_UNK *temp_t7_2;
    M2C_UNK *temp_t7_3;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0);
    if (temp_t7 != NULL) {
        operator_deleteArray(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_t7_2 != NULL) {
        operator_deleteArray(temp_t7_2);
    }
    temp_t7_3 = M2C_FIELD(arg0, M2C_UNK **, 0x10);
    if (temp_t7_3 != NULL) {
        operator_deleteArray(temp_t7_3);
    }
}
