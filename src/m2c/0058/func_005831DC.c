#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001656F4();                     /* extern */
M2C_UNK func_00208194();                            /* extern */
M2C_UNK func_002465D0();                         /* extern */
M2C_UNK func_00255498();                         /* extern */
M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_0033A980();             /* extern */
M2C_UNK func_00351358();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern s32 D_00649674;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1CD8;
extern M2C_UNK D_006B1CF8;

/* Offset of the member destroyed first. */
#ifdef VERSION_SCPS_15096
#define MEMBER_OFFSET 0x7C
#else
#define MEMBER_OFFSET 0x80
#endif

static inline __attribute__((always_inline)) void destroy(M2C_UNK *arg0, int release) {
    M2C_UNK *var_s1;
    void *var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1CD8;
    var_s1 = arg0;
    func_00208194();
    if (M2C_FIELD(var_s1, u8 *, 0x70) == 0) {
        goto block_2;
    }
    func_00255498(D_00649674);
    M2C_FIELD(var_s1, u8 *, 0x70) = 0U;
block_2:
    var_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s1, void **, 0x20), void **, 0x2E4), void **, 4);
    func_0033A980(var_s0, -1);
    func_002465D0(M2C_FIELD(var_s0, s32 *, 8));
    func_001656F4(0);
    M2C_FIELD(var_s1, M2C_UNK **, MEMBER_OFFSET) = &D_006B1CF8;
    func_003214CC((u8 *)var_s1 + MEMBER_OFFSET);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(var_s1);
    if (release)
        func_0041A3B0(var_s1);
    return;
}

void func_0058313C(M2C_UNK *arg0) {
    destroy(arg0, 0);
}

void func_005831DC(M2C_UNK *arg0) {
    destroy(arg0, 1);
}
