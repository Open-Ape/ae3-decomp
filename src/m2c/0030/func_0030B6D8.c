#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_0025B5F0();                  /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0028E700();                  /* extern */
M2C_UNK func_0028EA44();                  /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B0AE0;

typedef struct {
    void *vt;
    u8 pad[0x234];
    u8 sub[0x52C];
    s32 h;
} T30B;

static inline __attribute__((always_inline)) void destroy(T30B *arg0, int release) {
    arg0->vt = &D_006B0AE0;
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

void func_0030B5E0(T30B *arg0) {
    destroy(arg0, 0);
}

void func_0030B65C(T30B *arg0) {
    destroy(arg0, 0);
}

void func_0030B6D8(T30B *arg0) {
    destroy(arg0, 1);
}
