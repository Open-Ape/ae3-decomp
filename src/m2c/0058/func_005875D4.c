#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    u8 pad0[0x30];
    State state;
    s32 count;
} Obj;

extern const State D_0070AC48;
extern f32 D_00635484;
void func_005879B8(Obj *);
s32 func_00351218(Obj *);
s32 func_005877B4(Obj *);

s32 func_005875D4(Obj *p)
{
    if (--p->count == 0) {
        func_005879B8(p);
        p->state = D_0070AC48;
        p->count = D_00635484 * 0.3f;
        return func_00351218(p);
    } else {
        return func_005877B4(p);
    }
}
