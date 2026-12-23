#include "common.h"
#include "m2c_ee_packed.h"

/* The first effect depends on the previous query result. The second always runs. */
struct Self {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0xA0];
    void *first, *second;
    u8 padE8[4];
    void *source;
    u8 padF0[0x42C];
    f32 amount;
    u8 pad520[8];
    u8 active;
};

extern "C" {
extern void *D_0064943C;
void func_005DFC38(void *, void *, s32);
s128 func_0037E7F4(void *);
s32 func_00285774(s32, s128, f32, Self *, s32);
s32 func_0037A7AC();
void func_003794F8(s128, s128, f32);
bool func_00254304(void *, s128, const f32 *);

void func_005EFC8C(Self *self)
{
    func_005DFC38(self->first, self->second, 0);
    if (self->amount > 0.3f && self->active)
        func_00285774(4, func_0037E7F4(self->source), 6.0f, self, 0);
    func_00285774(16, func_0037E7F4(self->source), 8.0f, self, 0);
    /* matching device: pack the two identical (0, 1) pairs with ppacw. */
    if (func_0037A7AC())
        func_003794F8(self->position, m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f), 5.0f);

    void *manager = D_0064943C;
    s128 position = self->position;
    f32 range = 3000.0f;
    self->active = func_00254304(manager, position, &range);
}
}
