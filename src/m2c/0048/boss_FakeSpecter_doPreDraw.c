#include "common.h"
#include "m2c_macros.h"
s32 func_00105710();
s32 func_0010D0CC();
void func_0010E794();
s32 func_0010F894();
void func_00276234();
void func_00276538();
extern s32 D_006C0850;

void boss_FakeSpecter_doPreDraw(void *arg0) {
    u8 sp[0x40];
    void *temp_s0;
    void *temp_t7;

    func_00276234(M2C_FIELD(arg0, void **, 0x124), arg0 + 0xF0);
    func_00276538(M2C_FIELD(arg0, void **, 0xE0), M2C_FIELD(arg0, s128 *, 0x100));
    func_00276538(M2C_FIELD(arg0, void **, 0x124), M2C_FIELD(arg0, s128 *, 0x100));
    temp_s0 = M2C_FIELD(arg0, void **, 0x124);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s128 *, 0x80) = (s128) M2C_FIELD(arg0, s128 *, 0x110);
    M2C_FIELD(temp_s0, s128 *, 0x80) = (s128) M2C_FIELD(arg0, s128 *, 0x110);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *, void *), 0x2C)(sp, arg0);
    M2C_FIELD(temp_s0, s128 *, 0x180) = (*(s128 *)(sp + 0));
    M2C_FIELD(temp_s0, s128 *, 0x190) = (*(s128 *)(sp + 16));
    M2C_FIELD(temp_s0, s128 *, 0x1A0) = (*(s128 *)(sp + 32));
    M2C_FIELD(temp_s0, s128 *, 0x1B0) = (*(s128 *)(sp + 48));
    func_0010E794(M2C_FIELD(arg0, void **, 0x124));
    temp_t7 = M2C_FIELD(arg0, void **, 0x124);
    if (temp_t7 != NULL) {
        func_00105710(sp, func_0010F894(temp_t7), &D_006C0850);
        func_0010D0CC(arg0 + 0x140, sp);
    }
}
