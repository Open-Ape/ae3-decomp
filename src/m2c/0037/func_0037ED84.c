#include "common.h"
#include "m2c_macros.h"
void func_00626C68();
void func_00626C70();
void func_00626D78();
void func_00627128();
struct String;
struct String *func_00627718(void *, const void *);
void func_00627FC0();

void func_0037ED84(M2C_UNK *arg0, M2C_UNK *arg1) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_a0;
    void *var_s0;
    M2C_UNK *var_s1;
    void *var_s2;
    s32 temp_t5;

    var_s0 = arg0;
    var_s1 = arg1;
    temp_a0 = *(void **)arg0;
    var_s2 = (sp + 0x20);
    func_00626D78(temp_a0 + 0x1AC, 0, M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x1AC), s32 *, -0xC), 0);
    var_s0 = *(void **)var_s0;
    func_00627128(sp, var_s1, (sp + 0x10));
    var_s0 += 0x1AC;
    func_00627718(var_s0, sp);
    s32 str = M2C_FIELD(sp, s32 *, 0);
    temp_t5 = M2C_FIELD(str, s32 *, -4);
    M2C_FIELD(str, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        func_00627FC0((u8 *)str - 0xC, var_s2);
    }
    func_00626C70(var_s2);
    func_00626C68(sp);
}
