#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef struct {
    s128 p, q;
    u8 pad[8];
    s32 index;
    u8 valid;
} Result;

void func_0029023C(Result *, Vec, Vec, s32, s32, s32);
void *func_002907FC(s32);
void func_00348A64(s128, s128, void *, u8, u8);

void func_00348B8C(void *unused, Vec a, Vec b, u8 x, u8 y)
{
    Result r;
    Vec sum = __builtin_mips5900_vadd(15, a, b, a);
    Vec delta = __builtin_mips5900_vsub(15, a, b, a);
    func_0029023C(&r, delta, sum, 0, 0, 0);
    if (r.valid) {
        s128 p = r.p, q = r.q;
        void *object = func_002907FC(r.index);
        func_00348A64(p, q, object, x, y);
    }
}
