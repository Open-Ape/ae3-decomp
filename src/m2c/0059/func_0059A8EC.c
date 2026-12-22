#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_0016525C();             /* extern */
M2C_UNK func_0031C378();                         /* extern */
M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_00334A80();                            /* extern */
M2C_UNK func_00334B20();                            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern void *D_00697204;
extern s32 D_00697CF8;
extern M2C_UNK D_006B2E48;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    void *temp_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2E48;
    temp_s1 = (u8 *)arg0 + 0x104;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), void (**)(void *), 4)((u8 *)arg0 + 0xC0);
    func_00334A80();
    func_00334B20();
    func_0016525C(temp_s1, 1);
    func_0031C378(D_00697CF8);
    func_00165220((u8 *)arg0 + 0x100);
    func_00165220(temp_s1);
    D_00697204 = NULL;
    func_00332734(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0059A850(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0059A8EC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
