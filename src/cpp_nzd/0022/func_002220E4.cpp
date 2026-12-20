/* matching device: use -mno-check-zero-division for the two remainders. */
#include "common.h"

/* The flag controls a cyclic search through five entries. */
struct SelectionState { s32 flag; u8 pad[12]; u8 data[16]; };
extern "C" {
extern u8 D_00698E48[];
extern s32 D_00647C20[];
s32 func_0036F508(void *, s32, s32);
s32 func_00229220(void *, s32);
void func_00229238(void *, s32, void *);
void func_002221F4(SelectionState *);
}

extern "C" void func_002220E4(SelectionState *self, void *arg)
{
    s32 value = func_0036F508(D_00698E48, 0, 100);
    if (value > 50)
        self->flag = 1;
    else
        self->flag = 0;
    s32 first = value % 5;
    if (self->flag == 1) {
        for (s32 i = 0; i < 5; ++i) {
            s32 &entry = D_00647C20[(i + first) % 5];
            if (func_00229220(arg, entry) == 2) {
                func_00229238(arg, entry, self->data);
                return;
            }
        }
    }
    self->flag = 0;
    func_002221F4(self);
}
