#include "common.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
extern Pair D_00702AD8;
extern char D_00702AE0[], D_006B09D8[];
void func_0025B550(void *);
void func_0028E6A4(void *);
Obj *func_00555134(void *, s32, Pair, s32);

void func_002F96CC(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006B09D8;
    func_0028E6A4(self + 0x238);
    *(void **)(self + 0x760) = 0;
    func_00555134(self, (s32)D_00702AE0, D_00702AD8, 16);
}
