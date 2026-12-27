#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK operator_deleteArray(s32);

void monkeyEvents_destruct_base(s32 *arg0) {
    s32 temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != 0) {
        operator_deleteArray(temp_t7);
    }
}
