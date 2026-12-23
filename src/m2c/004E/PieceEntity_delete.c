#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00221180();
M2C_UNK func_0041A3B0();
M2C_UNK func_0041A3D8();
extern M2C_UNK Entity_vtable;
extern M2C_UNK PieceEntity_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_a0_2;
    s32 var_s1;
    void *temp_a0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &PieceEntity_vtable;
    if (M2C_FIELD(arg0, s32 *, 0x58) <= 0) {
        goto block_5;
    }
    var_s1 = 0;
loop_2:
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x5C) + (var_s1 << 7);
    var_s1 += 1;
    if (M2C_FIELD(temp_a0, s32 *, 0x60) == 0) {
        goto block_4;
    }
    func_00221180(temp_a0, M2C_FIELD(arg0, s32 *, 0x60));
block_4:
    if (var_s1 < M2C_FIELD(arg0, s32 *, 0x58)) {
        goto loop_2;
    }
block_5:
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x5C);
    if (temp_a0_2 == 0) {
        goto block_7;
    }
    func_0041A3D8(temp_a0_2);
block_7:
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    if (release)
        func_0041A3B0(arg0);
    return;
}

void PieceEntity_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void PieceEntity_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
