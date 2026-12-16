/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"

struct Obj_005366C8 {
    void *target;
    void *items[20];
    void *Item(s32 k) const { return items[k]; }
};

extern "C" void func_0038F5D4(void *, void *, f32);

extern "C" void func_005366C8(Obj_005366C8 *self, s32 row, s32 n)
{
    s32 i;
    for (i = 0; i < 5; i++) {
        if (i >= n) {
            func_0038F5D4(self->target, self->Item(row * 5 + i), 0.0f);
        } else {
            func_0038F5D4(self->target, self->Item(row * 5 + i), 1.0f);
        }
    }
}
