#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003555C4(void *);                      /* extern */
M2C_UNK func_00441F40(void *);                      /* extern */
M2C_UNK func_0057FD08(void *);                      /* extern */
M2C_UNK func_0059FA30(void *);                      /* extern */
M2C_UNK func_005A7E2C(void *);                      /* extern */
M2C_UNK func_005B2FB4();                            /* extern */

void func_003553E4(void *arg0) {
    s128 temp_t7;

    func_005B2FB4(arg0);
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    func_005A7E2C(arg0 + 0x60);
    func_0057FD08(arg0 + 0xE0);
    func_0057FD08(arg0 + 0xFC);
    func_0057FD08(arg0 + 0x118);
    func_0059FA30(arg0 + 0x134);
    temp_t7 = M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
    M2C_FIELD(arg0, s32 *, 0x190) = 0;
    M2C_FIELD(arg0, s128 *, 0x1A0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x1B0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x1C0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x200) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x210) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x220) = temp_t7;
    M2C_FIELD(arg0, s32 *, 0x194) = 0;
    M2C_FIELD(arg0, s32 *, 0x198) = 0;
    M2C_FIELD(arg0, s32 *, 0x1D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x230) = 0;
    M2C_FIELD(arg0, s32 *, 0x234) = 0;
    M2C_FIELD(arg0, s32 *, 0x238) = 0;
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, s32 *, 0x240) = 0;
    M2C_FIELD(arg0, s32 *, 0x244) = 0;
    func_00441F40(arg0 + 0x270);
    M2C_FIELD(arg0, s32 *, 0x2B0) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x2BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C8) = 0;
    func_003555C4(arg0);
}
