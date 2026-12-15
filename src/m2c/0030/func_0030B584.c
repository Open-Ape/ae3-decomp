#include "common.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
extern Pair D_00704898;
extern char D_00704750[], D_006B0AE0[];
void func_0025B550(void *);
void func_0028E6A4(void *);
Obj *func_005567E8(void *, s32, Pair, s32);

void func_0030B584(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006B0AE0;
    func_0028E6A4(self + 0x238);
    *(void **)(self + 0x760) = 0;
    *(void **)(self + 0x764) = 0;
    func_005567E8(self, (s32)D_00704750, D_00704898, 16);
}
