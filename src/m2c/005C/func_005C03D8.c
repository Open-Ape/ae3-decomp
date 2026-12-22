#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00377EE0();                         /* extern */
M2C_UNK func_00378190();                    /* extern */
M2C_UNK func_00378D08();                      /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern void *D_006B4448;

static inline __attribute__((always_inline)) void destroy(void ***arg0, int release) {
    void ***var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void ***, 0) = &D_006B4448;
    func_00377EE0(M2C_FIELD(arg0, s32 *, 0x14) + 0xA0);
    func_00378D08((u8 *)var_s0 + 0x40);
    func_00378190(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_005C0390(void ***arg0) {
    destroy(arg0, 0);
}

void func_005C03D8(void ***arg0) {
    destroy(arg0, 1);
}
