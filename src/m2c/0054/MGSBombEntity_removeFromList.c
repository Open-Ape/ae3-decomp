#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSBombEntity.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern void *D_006939CC;
extern s32 D_006939D0;

/* Takes a bomb out of the list of placed bombs when it is destroyed. */
void MGSBombEntity_removeFromList(MGSBombEntity *self) {
    void *temp_t7;
    void *var_t6;

    D_006939D0 -= 1;
    if (D_006939CC != self) {
        goto block_2;
    }
    D_006939CC = self->next;
    return;
block_2:
    var_t6 = D_006939CC;
loop_3:
    temp_t7 = M2C_FIELD(var_t6, void **, 0x8C);
    if (temp_t7 == NULL) {
        goto block_9;
    }
    if (temp_t7 != self) {
        goto block_6;
    }
    goto block_8;
block_6:
    var_t6 = temp_t7;
    goto loop_3;
block_8:
    M2C_FIELD(var_t6, void **, 0x8C) = (void *) M2C_FIELD(temp_t7, void **, 0x8C);
block_9:
    return;
}
