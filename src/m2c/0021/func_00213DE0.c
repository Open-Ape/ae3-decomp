#include "common.h"

typedef struct {
    u8 data[0x20];
} Value;

void func_0020D70C(Value *, void *, s32, const char *, s32);
f32 func_0020D9C8(void *, s32, const char *, f32);
void func_002C0B80(Value *, Value *, s32);

extern const char D_006E0AB8[];
extern const char D_006E1DF0[];
extern const char D_006E1E00[];

void func_00213DE0(void *L)
{
    Value a, b;
    func_0020D70C(&a, L, 2, D_006E0AB8, 0);
    func_0020D70C(&b, L, 2, D_006E1DF0, 0);
    func_002C0B80(&a, &b, (s32)func_0020D9C8(L, 2, D_006E1E00, 0.0f));
}
