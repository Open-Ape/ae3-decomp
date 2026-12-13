#include "common.h"
#include "m2c_macros.h"

void func_00281288(void *);
void func_002812C8(void *);
void *func_00281870(void);
void *func_00281994(void *);
M2C_UNK func_0015A7C0(void *);                         /* extern */
M2C_UNK func_0015A830(void *);                         /* extern */
M2C_UNK func_0015A8A0(void *);                         /* extern */
M2C_UNK func_0015A910(void *);                         /* extern */
M2C_UNK func_0015A980(void *);                         /* extern */
M2C_UNK func_0015A9F0(void *);                         /* extern */
s32 func_0020C2F4(void *, s32);                        /* extern */
extern u8 D_0073B505;

s32 func_004E6D14(void *arg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x38;
    func_0015A7C0(temp_s0);
    func_0015A8A0(temp_s0);
    func_0015A910(temp_s0);
    func_0015A980(temp_s0);
    func_0015A9F0(temp_s0);
    func_0015A830(temp_s0);
    if (D_0073B505 != 0) {
        D_0073B505 = 0;
        return func_0020C2F4(arg0 + 0x10, M2C_FIELD(arg0, s32 *, 0x30));
    }
    func_002812C8(func_00281994(func_00281870()));
    func_00281288(func_00281994(func_00281870()));
    return 0;
}
