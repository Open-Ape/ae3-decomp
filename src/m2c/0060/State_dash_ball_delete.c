#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK ValueInterfaceMap_destruct();
M2C_UNK EntityModel_destruct();
M2C_UNK operator_delete();
M2C_UNK vector_free_Entity();
extern M2C_UNK State_dash_ball_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 temp_t7;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &State_dash_ball_vtable;
    var_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x58);
    if (var_s0 == NULL) {
        goto block_2;
    }
    EntityModel_destruct(var_s0);
    operator_delete(var_s0);
block_2:
    ValueInterfaceMap_destruct((u8 *)var_s1 + 0x5C);
    temp_t7 = M2C_FIELD(var_s1, s32 *, 0x40);
    vector_free_Entity(temp_t7, (s32) (M2C_FIELD(var_s1, s32 *, 0x48) - temp_t7) >> 2);
    EntityState_destruct_base(var_s1);
    if (release)
        operator_delete(var_s1);
    return;
}

void State_dash_ball_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void State_dash_ball_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
