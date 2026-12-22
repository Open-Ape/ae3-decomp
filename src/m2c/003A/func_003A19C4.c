#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_0016525C();             /* extern */
M2C_UNK func_0020B944();                         /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994();                             /* extern */
M2C_UNK func_003A6070();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006B73C0;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B73C0;
    temp_s0 = arg0 + 0xB50;
    func_002801EC(func_00281994(func_00281870()), M2C_FIELD(arg0, s32 *, 0xA30));
    func_0020B944(M2C_FIELD(arg0, s32 *, 0xA60));
    if (func_001651E4(temp_s0) == 0) {
        goto block_2;
    }
    func_0016525C(temp_s0, 3);
block_2:
    func_003A6070(arg0);
    if (release)
        func_0041A3B0(arg0);
    return;
}

void func_003A18CC(void *arg0) {
    destroy(arg0, 0);
}

void func_003A1948(void *arg0) {
    destroy(arg0, 0);
}

void func_003A19C4(void *arg0) {
    destroy(arg0, 1);
}
