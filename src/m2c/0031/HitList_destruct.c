#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK list_deleteAll_HitTest(M2C_UNK **);
M2C_UNK list_destruct_HitTest(M2C_UNK **);

/* Frees all attacks that are left and the list itself when the player goes away. */
void HitList_destruct(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        list_deleteAll_HitTest(temp_s0);
        list_destruct_HitTest(temp_s0);
        operator_delete(temp_s0);
    }
}
