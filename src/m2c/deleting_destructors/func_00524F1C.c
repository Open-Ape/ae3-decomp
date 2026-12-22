/* matching device: -fno-optimize-sibling-calls; always_inline */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024025C();                         /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK func_00525358();           /* extern */
M2C_UNK func_005253C8();                         /* extern */
M2C_UNK func_005253E0();                         /* extern */
M2C_UNK func_0052549C();                    /* extern */
extern s32 D_00691FE0;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006AFAA0;

static inline void vec_destroy(s32 *b, s32 *e) { func_00525358(b, e, 0); }
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 t;
    s32 *b;
    M2C_FIELD(arg0, void **, 0) = &D_006AFAA0;
    vec_destroy(M2C_FIELD(arg0, s32 **, 0xD4), M2C_FIELD(arg0, s32 **, 0xD8));
    t = M2C_FIELD(arg0, s32 *, 0x80);
    if (t != 0) func_0024025C(t);
    D_00691FE0 = 0;
    func_005253E0((u8 *)arg0 + 0x130);
    func_005253C8((u8 *)arg0 + 0x130);
    b = M2C_FIELD(arg0, s32 **, 0xD4);
    func_0052549C(b, M2C_FIELD(arg0, s32 **, 0xDC) - b);
    M2C_FIELD(arg0, void **, 0) = &D_006A2E98;
    if (release)
        _ZdlPv(arg0);
}

void func_00524F1C(void *arg0) {
    destroy(arg0, 0);
}

void func_00524FB4(void *arg0) {
    destroy(arg0, 1);
}
