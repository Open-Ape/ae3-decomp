#include "common.h"
#include "m2c_macros.h"

M2C_UNK DamageRecord_destruct();
M2C_UNK operator_delete();
M2C_UNK deque_incrementIterator_DamageRecord();

/* Deletes all hits that were never counted when the breakable object goes away. */
s32 deque_deleteEach_DamageRecord(void *****arg0, s32 *arg1, s32 arg2) {
    void ****var_t6;
    void ***temp_s0;

    var_t6 = *arg0;
    if (var_t6 != *arg1) {
        do {
            temp_s0 = *var_t6;
            if (temp_s0 != NULL) {
                DamageRecord_destruct(temp_s0);
                operator_delete(temp_s0);
            }
            deque_incrementIterator_DamageRecord(arg0);
            var_t6 = *arg0;
        } while (var_t6 != *arg1);
    }
    return arg2;
}
