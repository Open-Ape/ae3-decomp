#include "common.h"
#include "m2c_macros.h"

void NameMap_destruct(void *);
M2C_UNK operator_delete(void *);

/* Copy of the destructor for derived classes; frees the rows and the name map of the table of characters of the
 * minigame Ape Throw; nobody calls it. */
void ExdbApeThrowCharParam_destruct_base(void **arg0) {
    s32 temp_t7;
    void **temp_t7_2;
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        return;
    }
    temp_t7 = M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_t7 != 0) {
        temp_t7_2 = M2C_FIELD(temp_s0, void ***, 0x14);
        M2C_FIELD(*temp_t7_2, void (**)(void **, s32), 4)(temp_t7_2, temp_t7);
    }
    NameMap_destruct(temp_s0 + 0x10);
    operator_delete(temp_s0);
}
