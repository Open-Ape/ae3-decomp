#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: read the constant vector from vf0. */
register v4sf vz asm("vf0");

typedef struct Entry_0011591C {
    u128 pos;
    u128 dir;
    f32 speed;
    u8 pad[0xC];
} Entry_0011591C;
typedef struct Obj_0011591C {
    u8 pad0[0x10];
    Entry_0011591C entries[1];
    s32 index;
} Obj_0011591C;

extern void *D_0064943C;
void func_002540E4(void *, u128, u128, u128, f32);
void func_00254094(void *, f32);

/* matching device: disable sibling calls to preserve the return after the speed update. */
void func_0011591C(Obj_0011591C *self)
{
    v4sf up, zero, down;
    /* matching device: reserve a vector for the two complementary lane writes. */
    __asm__("" : "=j"(up));
    void *cam = D_0064943C;

    /* The two masked writes initialize all four lanes of up. */
    up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    zero = __builtin_mips5900_vsub(15, vz, vz, vz);
    down = __builtin_mips5900_vsub(15, zero, up, zero);
    Entry_0011591C *e = &self->entries[self->index];

    u128 pos = (u128)e->pos;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(pos));
    u128 dir = (u128)e->dir;
    func_002540E4(cam, pos, dir, (u128)down, 0.0f);
    func_00254094(cam, self->entries[self->index].speed);
}
