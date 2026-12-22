#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_0016525C();             /* extern */
M2C_UNK func_0031C378();                         /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_00334A80();                            /* extern */
M2C_UNK func_00334B20();                            /* extern */
extern s32 D_00697CF8;

void func_00334C88(void *arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 0x104;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), void (**)(void *), 4)(arg0 + 0xC0);
    func_00334A80();
    func_00334B20();
    func_0016525C(temp_s1, 1);
    func_0031C378(D_00697CF8);
    func_00165220(arg0 + 0x100);
    func_00165220(temp_s1);
}
