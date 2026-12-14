#include "common.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
extern Pair D_00704410;
extern char D_00704418[], D_006B0B10[];
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_002573CC(void *);
void func_00257C78(void *);
Obj *func_00556560(void *, s32, Pair, s32);

void func_00308644(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006B0B10;
    func_0028E6A4(self + 0x238);
    func_002573CC(self + 0x770);
    func_00257C78(self + 0x840);
    func_002573CC(self + 0x8E0);
    func_00556560(self, (s32)D_00704418, D_00704410, 16);
}
