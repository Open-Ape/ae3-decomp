#include "common.h"
#include "m2c_macros.h"

M2C_UNK TextMenu_destruct(M2C_UNK (***)(M2C_UNK));
M2C_UNK TextMenu_clear(M2C_UNK (***)(M2C_UNK));
M2C_UNK YesNoMenu_destruct();
M2C_UNK YesNoMenu_close();
M2C_UNK TaskList_destruct_base(M2C_UNK (***)(M2C_UNK));
M2C_UNK spriteLayers_delete();
M2C_UNK GameLayoutSet_destruct(M2C_UNK (***)(M2C_UNK));
M2C_UNK GameLayoutSet_clear(M2C_UNK (***)(M2C_UNK));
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
    M2C_UNK (***var_s0)(M2C_UNK);
    M2C_UNK (***var_s2)(M2C_UNK);
    M2C_UNK (***var_s3)(M2C_UNK);
    void *var_s1;

    *arg0 = &ApeFistTitle_vtable;
    var_s0 = arg0;
    var_s2 = (void *)((u8 *)arg0 + 0x8E0);
    var_s1 = (u8 *)var_s0 + 0x840;
    TextMenu_clear(var_s2);
    var_s3 = (void *)((u8 *)var_s0 + 0x238);
    YesNoMenu_close(var_s1);
    GameLayoutSet_clear(var_s3);
    spriteLayers_delete(3);
    spriteLayers_delete(1);
    TextMenu_destruct(var_s2);
    YesNoMenu_destruct(var_s1);
    TextMenu_destruct((u8 *)var_s0 + 0x770);
    GameLayoutSet_destruct(var_s3);
    TaskList_destruct_base(var_s0);
    if (release)
        operator_delete(var_s0);
    return;
}

/* Closes the menus, layouts and sprite layers of the Ape Fist title screen. Copy for derived classes. */
void ApeFistTitle_destruct_base(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

/* Closes the menus, layouts and sprite layers of the Ape Fist title screen. */
void ApeFistTitle_destruct(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

/* Closes the Ape Fist title screen and frees its memory. */
void ApeFistTitle_delete(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 1);
}
