#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();
M2C_UNK func_0018B238();
M2C_UNK func_00196230();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnemyEntity_zak_gen_sky_vtable;

void EnemyEntity_zak_gen_sky_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    s32 temp_t6;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &EnemyEntity_zak_gen_sky_vtable;
    var_s1 = (u8 *)arg0 + 0xA0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xAB8);
    if (temp_t6 == 0) {
        goto block_2;
    }
    func_0018B238(temp_t6);
block_2:
    func_0018A634();
    func_00196230(var_s1);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
