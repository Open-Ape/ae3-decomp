#include "common.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
extern Pair D_006DD640;
extern char D_006DD648[], D_006AD8C8[];
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_001F792C(void *);
void func_00256CD0(void *);
void func_00257C78(void *);
Obj *func_004D1180(void *, s32, Pair, s32);

void func_001FBE34(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006AD8C8;
    func_0028E6A4(self + 0x23C);
    func_001F792C(self + 0x744);
    func_00257C78(self + 0x770);
    func_00256CD0(self + 0x814);
    *(void **)(self + 0x858) = 0;
    func_004D1180(self, (s32)D_006DD648, D_006DD640, 16);
}
