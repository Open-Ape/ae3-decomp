#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityOwnedEffectList_deleteAll();
M2C_UNK operator_delete(void *);
M2C_UNK list_destruct_EntityOwnedEffect(void *);
void vector_destruct_EffectIterator(s32);

/* Copy of the destructor for derived classes: deletes all effects of the list and the list itself. */
void EntityOwnedEffectList_destruct_base(void **arg0) {
    void *temp_s0;

    EntityOwnedEffectList_deleteAll(arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        vector_destruct_EffectIterator(temp_s0 + 4);
        list_destruct_EntityOwnedEffect(temp_s0);
        operator_delete(temp_s0);
    }
}
