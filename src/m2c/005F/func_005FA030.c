#include "common.h"
#include "m2c_macros.h"
void func_0020BD78(void *, M2C_UNK, f32);
int func_00221644();
f32 func_00381D58(f32);

void func_005FA030(void *arg0) {
    void **temp_v0;
    void *temp_a0;
    void *temp_t6;

    temp_v0 = (void **)func_00221644();
    temp_t6 = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(arg0, s128 *, 0x50) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    M2C_FIELD(temp_t6, s128 *, 0x10F0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    func_0020BD78(M2C_FIELD(arg0, void **, 0x14) + 0x80, 0, func_00381D58(M2C_FIELD(temp_t6, f32 *, 0xF34)));
    temp_a0 = M2C_FIELD(arg0, void **, 0x14);
    (*M2C_FIELD(temp_a0, void (***)(void *, M2C_UNK), 0xF74))(temp_a0 + 0xF74, 1);
}
