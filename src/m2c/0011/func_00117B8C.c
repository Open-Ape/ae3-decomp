#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 func_00276B68(void *, Name *, s32, s32, f32);
void func_002767F4(void *);
void func_002773D4(void *, s32, s32);

typedef struct {
    u8 pad[0xC];
    void *model;
} Slot;

void func_00117B8C(Slot *slots, s32 i, Name *name, f32 blend)
{
    f32 zero = 0.0f;
    Name copy = *name;
    void *m = slots[i].model;
    /* matching device: retain the zero in the FPU through the model load. */
    __asm__("" : "+r"(m) : "f"(zero));
    if (m != 0) {
        if (func_00276B68(m, &copy, 0, 0, 1.0f)) {
            func_002767F4(m);
        }
        func_002773D4(m, 0, 0);
    }
}
