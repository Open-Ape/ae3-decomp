#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Key;
typedef struct State State;

/* Layout inferred from the two selection paths and the three name arguments. */
typedef struct {
    u8 pad0[0x48];
    s32 group;
    State *target;
    u8 pad50[8];
    s32 left, right;
    s32 selection;
    u8 pad64[4];
    u8 active, locked, canCancel;
    s32 counter;
    s32 result;
    u8 pad74[0x2C];
    Key change, confirm, cancel;
} Selection;

void *func_0038AA78(void *, s32);
s32 func_00362178(const Key *);
v4si func_0038EE1C(s32, s32, s32);
void func_0038C44C(State *, f32, f32, f32);
extern char D_00699D38[];
extern const f32 D_006F63C8, D_006F63CC, D_006F63D0;

/* matching device: extract the low word before transferring its bits to the FPU. */
static inline f32 GetX(v4si v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* matching device: rotate the second lane into the low word before extraction. */
static inline f32 GetY(v4si v)
{
    return GetX(__builtin_mips5900_prot3w(v));
}

void func_0053D144(Selection *self)
{
    char *pad;
    /* matching device: share the outgoing coordinates across both choices. */
    register f32 x asm("$f12");
    register f32 y asm("$f13");
    const f32 *offset;

    if (self->locked)
        return;
    if (self->active) {
        if (self->counter < 10)
            self->counter++;
        pad = D_00699D38;
        if ((s32)func_0038AA78(pad, 0) == 5) {
            if (self->selection == 0) {
                func_00362178(&self->confirm);
                self->result = 0;
                self->active = 0;
            } else {
                func_00362178(&self->cancel);
                self->active = 0;
                self->result = 1;
            }
        } else if ((s32)func_0038AA78(pad, 0) == 6) {
            if (self->canCancel) {
                func_00362178(&self->cancel);
                self->active = 0;
                self->result = 2;
            }
        } else if ((s32)func_0038AA78(pad, 0) == 3) {
            v4si v;
            if (self->selection != 0)
                func_00362178(&self->change);
            self->selection = 0;
            v = func_0038EE1C(self->group, self->left, 0);
            x = GetX(v);
            y = GetY(v) + 0.02f;
            offset = &D_006F63C8;
            goto apply;
        } else if ((s32)func_0038AA78(pad, 0) == 4) {
            v4si v;
            if (self->selection != 1)
                func_00362178(&self->change);
            self->selection = 1;
            v = func_0038EE1C(self->group, self->right, 0);
            x = GetX(v);
            y = GetY(v) + 0.02f;
            offset = &D_006F63D0;
            goto apply;
        }
    } else if (self->counter > 0) {
        self->counter--;
    }
    return;

apply: {
        f32 dx = *offset;
        State *target = self->target;
        const f32 *duration;
        /* matching device: split the duration address around the X adjustment. */
        asm volatile("lui %0,%%hi(D_006F63CC)" : "=r"(duration) : "f"(dx));
        x += dx;
        asm("addiu %0,%0,%%lo(D_006F63CC)" : "+r"(duration) : "f"(x));
        func_0038C44C(target, x, y, *duration);
        /* matching device: retain the return after the call. */
        asm volatile("");
    }
}
