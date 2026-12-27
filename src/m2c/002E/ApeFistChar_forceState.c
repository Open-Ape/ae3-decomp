#include "common.h"
#include "m2c_macros.h"

void *TaskList_find(void *, void *);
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
extern M2C_UNK D_00701790;

/* Changes the state of a fighter from outside at once, for example of the opponent that has just been hit. */
void ApeFistChar_forceState(M2C_UNK (***arg0)(M2C_UNK **), s32 arg1) {
    M2C_UNK (***var_s0)(M2C_UNK **);
    s32 var_s1;

    var_s1 = arg1;
    var_s0 = arg0;
    ApeFistChar_changeState(var_s0, var_s1, TaskList_find(var_s0, &D_00701790));
    return;
}
