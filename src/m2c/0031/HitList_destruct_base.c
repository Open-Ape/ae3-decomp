#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK list_deleteAll_HitTest(M2C_UNK **);
M2C_UNK list_destruct_HitTest(M2C_UNK **);

/* Copy of the destructor of the list of attacks for derived classes; nothing calls it. */
void HitList_destruct_base(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        list_deleteAll_HitTest(temp_s0);
        list_destruct_HitTest(temp_s0);
        operator_delete(temp_s0);
    }
}
