#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_0025B5F0(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0028E700(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0028EA44(M2C_UNK (***)(M2C_UNK));      /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0(M2C_UNK (***)(M2C_UNK));      /* extern */
extern s32 D_006B09D8;

typedef struct {
    void *vt;
    u8 pad[0x234];
    u8 sub[0x528];
    s32 h;
} T2F;

static inline __attribute__((always_inline)) void destroy(T2F *arg0, int release) {
    arg0->vt = &D_006B09D8;
    if (func_0037052C(arg0->h) & 0xFF) {
        func_001F0268(func_003704E8(arg0->h));
    }
    func_0028EA44(arg0->sub);
    func_00288530(3);
    func_0028E700(arg0->sub);
    func_0025B5F0(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_002F9724(T2F *arg0) {
    destroy(arg0, 0);
}

void func_002F97A0(T2F *arg0) {
    destroy(arg0, 0);
}

void func_002F981C(T2F *arg0) {
    destroy(arg0, 1);
}
