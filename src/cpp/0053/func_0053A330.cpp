#include "common.h"
#include "demo_disc.h"

/* The byte tracks whether the input equals one. The mode checks select the final value. */
struct Obj {
    void *target;
    s32 index;
    bool flag;
};

extern "C" {
bool func_00236674(void);
s32 func_00236878(void);
s32 func_002368C0(void);
s32 func_00236928(void);
void func_0038F560(void *, f32);
void func_0038F5D4(void *, s32, f32);

void func_0053A330(Obj *self, f32 value) {
    func_0038F560(self->target, value);
    if (value == 1.0f) {
        self->flag = true;
    } else {
        self->flag = false;
    }

    if (isDemo() || func_00236928()) {
        func_0038F5D4(self->target, self->index, 4.0f);
    } else if (func_002368C0()) {
        func_0038F5D4(self->target, self->index, 2.0f);
    } else if (!func_00236878() && func_00236674()) {
        func_0038F5D4(self->target, self->index, 4.0f);
    } else {
        func_0038F5D4(self->target, self->index, 0.0f);
    }
}
}
