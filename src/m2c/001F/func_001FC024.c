#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_001F7964();          /* extern */
M2C_UNK func_00256D2C();                  /* extern */
M2C_UNK func_00257D1C(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_002580AC(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0025B5F0();                  /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0028E700();                  /* extern */
M2C_UNK func_0028EA44();                  /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AD8C8;

typedef struct {
    void *vt;
    u8 pad4[0x23C - 4];
    u8 m23C[0x744 - 0x23C];
    u8 m744[0x770 - 0x744];
    u8 m770[0x814 - 0x770];
    u8 m814[0x858 - 0x814];
    s32 m858;
} S1FC024;

static inline __attribute__((always_inline)) void destroy(S1FC024 *arg0, int release) {
    arg0->vt = &D_006AD8C8;
    if (func_0037052C(arg0->m858) & 0xFF) {
        func_001F0268(func_003704E8(arg0->m858));
    }
    func_002580AC(arg0->m770);
    func_0028EA44(arg0->m23C);
    func_00288530(3);
    func_00288530(4);
    func_00288530(5);
    func_00288530(0x21);
    func_00256D2C(arg0->m814);
    func_00257D1C(arg0->m770);
    func_001F7964(arg0->m744);
    func_0028E700(arg0->m23C);
    func_0025B5F0(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_001FBEA4(S1FC024 *arg0) {
    destroy(arg0, 0);
}

void func_001FBF64(S1FC024 *arg0) {
    destroy(arg0, 0);
}

void func_001FC024(S1FC024 *arg0) {
    destroy(arg0, 1);
}
