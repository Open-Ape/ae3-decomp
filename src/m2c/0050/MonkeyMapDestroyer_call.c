#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);

/* Frees the list of monkeys of one stage; called for each stage while the map is taken down. */
void MonkeyMapDestroyer_call(s32 arg0, s32 arg1, M2C_UNK *arg2) {
    if (arg2 != NULL) {
        operator_delete(*arg2);
        operator_delete(arg2);
    }
}
