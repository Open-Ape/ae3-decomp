/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_0023CF94();
void func_0033AAEC();
extern f32 D_00635484;

/* matching device: give the countdown a distinct alias set from the model state. */
enum Timer { Inactive };
void func_0058ED10(void *arg0) {
    s32 temp_t7;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *var_a0;

    if (M2C_FIELD(arg0, u8 *, 0x130) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x132) != 0) {
            temp_t7 = M2C_FIELD(arg0, enum Timer *, 0x134) - 1;
            M2C_FIELD(arg0, enum Timer *, 0x134) = temp_t7;
            if (temp_t7 == 0) {
                goto block_4;
            }
        } else {
block_4:
            temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xB4), void **, 0xFC);
            {
                /* matching device: keep the store value in t6 until the address is ready. */
                register __typeof__(M2C_FIELD(arg0, enum Timer *, 0x134)) value asm("t6") = (s32) (D_00635484 * 2.4999988f * 0.016666666f);
                M2C_FIELD(arg0, enum Timer *, 0x134) = value;
            }
            if (M2C_FIELD(temp_a0, u32 *, 0x140) != 0) {
                func_0023CF94(temp_a0);
            }
            M2C_FIELD(arg0, _Bool *, 0x131) = 1;
        }
        var_a0 = arg0 + 0xB4;
    } else {
        temp_a0_2 = M2C_FIELD(*M2C_FIELD(arg0, void ***, 4), void **, 0xFC);
        if (M2C_FIELD(temp_a0_2, s32 *, 0x140) != 0) {
            func_0023CF94(temp_a0_2);
        }
        temp_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x80), void **, 0xFC);
        if (M2C_FIELD(temp_a0_3, s32 *, 0x140) != 0) {
            func_0023CF94(temp_a0_3);
        }
        var_a0 = arg0 + 0x80;
    }
    func_0033AAEC(var_a0);
}
