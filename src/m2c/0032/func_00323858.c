#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0034C8D8(void *, s32);                     /* extern */
M2C_UNK func_00381810();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_0041A3D8();                         /* extern */
M2C_UNK func_005810B4();                      /* extern */
extern void **D_00697CF0;
extern M2C_UNK D_006B1CB8;
extern s128 D_00709AD0;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 temp_t7;
    void *temp_v0;
    void *var_s0;
    void *var_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1CB8;
    var_s0 = arg0;
    var_s1 = arg0 + 8;
    func_0034C8D8(var_s0, 1);
    func_005810B4(var_s1);
    temp_v0 = M2C_FIELD(*D_00697CF0, void *(**)(void **, s128), 8)(D_00697CF0, D_00709AD0);
    if (temp_v0 != NULL) {
        func_00381810(temp_v0);
    }
    func_005810B4(var_s1);
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0xC);
    if (temp_t7 != 0) {
        func_0041A3D8(temp_t7);
    }
    if (release)
        func_0041A3B0(var_s0);
}

void func_00323730(void *arg0) {
    destroy(arg0, 0);
}

void func_003237C4(void *arg0) {
    destroy(arg0, 0);
}

void func_00323858(void *arg0) {
    destroy(arg0, 1);
}
