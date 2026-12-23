#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023C3D8();
void func_0023C898(void *, f32);

void State_out_006B6360_onFirstPreDraw(void *arg0) {
    M2C_UNK **var_s0;
    void *temp_a1;

    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14);
    var_s0 = M2C_FIELD(M2C_FIELD(temp_a1, void **, 0x64C), M2C_UNK ***, 0xFC);
    func_0023C3D8(var_s0, temp_a1 + 0x370);
    func_0023C898(var_s0, 0.0f);
}
