/* matching device: disable sibling calls to share the return path. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s32 a, b; } State;
typedef struct {
    u8 pad[0x20];
    u8 *owner;
    u8 gap[12];
    State state;
    u8 pad38[8];
    Vec direction;
    s32 count;
    s32 pad54;
    s32 mode;
} Actor;

extern const State D_0070BA80;
void func_0058D0AC(Actor *);
State *func_0033CD88(void *, s32);
s32 func_003439A0(void *, s32);
s32 func_00351218(Actor *);
u128 func_0047DACC(u128, f32);
void func_00355A50(void *, u128, f32);
void func_003451C0(void *, f32);
void func_003455A4(void *, f32, f32);

s32 func_0058CF80(Actor *self)
{
    void *owner = self->owner;
    func_0058D0AC(self);
    if (--self->count <= 0)
        return (s32)func_0033CD88(owner, 8);
    if (!func_003439A0(owner, 2)) {
        self->state = D_0070BA80;
        return func_00351218(self);
    } else {
        /* matching device: use vf0 to form the zero vector. */
        register Vec unit asm("vf0");
        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
        Vec delta = __builtin_mips5900_vsub(15, zero, self->direction, zero);
        void *target = self->owner + 0xE0;
        u128 vec = func_0047DACC((u128)delta, 0.0f);
        f32 scale = self->mode == 1 ? 10.471973f : 8.377579f;
        func_00355A50(target, vec, scale);
        if (func_003439A0(owner, 2)) {
            func_003451C0(owner, 11.519172f);
            func_003455A4(owner, 4.8f, 24.0f);
        }
        return 0;
    }
}
