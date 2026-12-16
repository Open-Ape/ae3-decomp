#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_00208074();
void func_0020BD78(void *, s32, f32);
void func_003215E8();
void **func_0032161C(void);
void func_00349D04(s32, M2C_UNK, f32);
void func_00351358();
extern f32 D_00635488;
extern f32 D_0069720C;
extern void *D_00697210;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3008;

void func_0059F650(void *arg0) {
    typedef struct { s128 a, b; } Name;
    Name empty;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3008;
    func_00208074();
    if (D_00697210 != NULL) {
        empty.a = 0;
        empty.b = 0;
        M2C_FIELD(D_00697210, Name *, 0xB0) = empty;
    }
    func_0020BD78(arg0 + 0x40, 0, 0);
    func_003215E8();
    M2C_FIELD(func_0032161C(), void **, 4) = 0;
    func_00349D04(M2C_FIELD(arg0, s32 *, 0x20) + 0x3D0, 0, 1.0f);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    D_0069720C = D_00635488 * 10.0f;
    func_00351358(arg0);
    _ZdlPv(arg0);
}
