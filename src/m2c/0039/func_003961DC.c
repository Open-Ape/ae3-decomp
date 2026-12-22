#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();                      /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994();                             /* extern */
M2C_UNK func_002A8B74();                      /* extern */
M2C_UNK func_0039FEB4();                      /* extern */
M2C_UNK func_003A55F0();                      /* extern */
M2C_UNK func_003A6070();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006ADCD8;
extern M2C_UNK D_006B72A0;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0xB80);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B72A0;
    M2C_FIELD(temp_a0, s32 *, 0x8C) = 0;
    func_0020B944(temp_a0);
    func_002801EC(func_00281994(func_00281870()), M2C_FIELD(arg0, s32 *, 0xA20));
    func_0039FEB4(arg0 + 0xD60);
    func_0039FEB4(arg0 + 0xD30);
    func_0039FEB4(arg0 + 0xD00);
    func_003A55F0(arg0 + 0xB88);
    func_003A55F0(arg0 + 0xB84);
    M2C_FIELD(arg0, M2C_UNK **, 0xAE0) = &D_006ADCD8;
    func_002A8B74(arg0 + 0xA3C);
    func_003A6070(arg0);
    if (release)
        func_0041A3B0(arg0);
    return;
}

void func_003960AC(void *arg0) {
    destroy(arg0, 0);
}

void func_00396144(void *arg0) {
    destroy(arg0, 0);
}

void func_003961DC(void *arg0) {
    destroy(arg0, 1);
}
