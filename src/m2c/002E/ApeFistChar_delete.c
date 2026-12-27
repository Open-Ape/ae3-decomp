#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive();
M2C_UNK EffectHandle_remove();
M2C_UNK TaskList_destruct_base(M2C_UNK (***)(M2C_UNK));
M2C_UNK operator_delete(M2C_UNK (***)(M2C_UNK));
extern M2C_UNK (*ApeFistChar_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistGameMain_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistOption_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistInst_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistTitle_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowGame_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowRecord_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowRanking_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowSelect_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowVs_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowTitle_vtable)(M2C_UNK **);

static inline __attribute__((always_inline)) void destroy(M2C_UNK (***arg0)(M2C_UNK), int release) {
    M2C_UNK (***var_s1)(M2C_UNK);
    void *var_s0;

    *arg0 = &ApeFistChar_vtable;
    var_s0 = (u8 *)arg0 + 0x298;
    var_s1 = arg0;
    if (EffectHandle_isAlive(var_s0) == 0) {
        goto block_2;
    }
    EffectHandle_remove(var_s0);
block_2:
    TaskList_destruct_base(var_s1);
    if (release)
        operator_delete(var_s1);
    return;
}

/* Ends the common part of an Ape Fist fighter: removes the glow of its lamp and its tasks. Copy for derived classes. */
void ApeFistChar_destruct_base(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

/* Ends an Ape Fist fighter: removes the glow of its lamp and its tasks. */
void ApeFistChar_destruct(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

/* Ends an Ape Fist fighter like the destructor and frees its memory. */
void ApeFistChar_delete(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 1);
}
