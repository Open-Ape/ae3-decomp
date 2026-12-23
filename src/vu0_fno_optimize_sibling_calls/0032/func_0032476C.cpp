/* matching device: -fno-optimize-sibling-calls keeps the final call from becoming a jump. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Layouts and names are inferred from the calls and the field accesses. */
struct Actor {
    u8 pad0[0x5C];
    f32 height;
    u8 pad60[0x1EC];
    f32 rise;
    u8 pad250[0x5FC];
    s32 mode;
    u8 pad850[0x10];
    u128 ground;
    u8 pad870[0x24];
    f32 idle;
    u8 pad898[0x79];
    bool resumed;

    bool rising() { return rise >= 0.0f; }
    f32 groundHeight()
    {
        v4si lane = __builtin_mips5900_prot3w((v4si)ground);
        f32 y;
        /* matching device: take the low word of the rotated position. */
        __asm__("sll %0,%1,0" : "=r"(y) : "r"(lane));
        return y;
    }
    bool clear() { return height - groundHeight() >= 19.5f; }
};

static inline f32 Max(f32 a, f32 b)
{
    f32 out;
    /* matching device: the clamp is kept out of the branch delay slot. */
    __asm__("max.s %0,%1,%2" : "=f"(out) : "f"(a), "f"(b));
    return out;
}

struct Action;

struct ActionTable {
    u8 pad0[0x14];
    void (*leave)(Action *);
};

struct Step {
    s32 function;
    s32 offset;

    Step &operator=(const Step &other)
    {
        function = other.function;
        offset = other.offset;
        return *this;
    }
};

struct Action {
    ActionTable *table;
    u8 pad4[0x1C];
    Actor *actor;
    u8 pad24[0xC];
    Step step;
};

extern "C" {
extern f32 D_00649918;
extern Step D_00709BD8;
void func_00324930(Action *);
Action *func_00326074(Actor *);
Action *func_0033CD88(Actor *, s32);
Action *func_0033E158(Actor *);
Action *func_0033E804(Actor *, s32, f32, f32);
Action *func_0033E8A4(Actor *);
s32 func_00343800(Actor *);
s32 func_0035127C(Action *, s32);

/* Ends the current action and picks the next one from the actor's state. */
s32 func_0032476C(Action *self)
{
    Actor *actor = self->actor;
    Action *next;

    func_00324930(self);
    self->table->leave(self);
    self->step = D_00709BD8;
    if (D_00649918 <= 0.0f) {
        next = func_0033E158(actor);
    } else if (actor->mode == 8) {
        next = func_00326074(actor);
    } else if ((actor->mode == 2 && actor->rising()) || (actor->mode == 3 && actor->idle <= 0.05f)) {
        actor->resumed = true;
        next = func_0033E8A4(actor);
    } else if (func_00343800(actor)) {
        f32 rise = actor->rise;
        if (actor->rising()) {
            if (actor->clear())
                rise = rise <? 60.0f;
        } else {
            rise = Max(rise, -30.0f);
        }
        actor->resumed = true;
        next = func_0033E804(actor, 3, 0.0f, rise);
    } else {
        next = func_0033CD88(actor, 0);
    }
    return func_0035127C(self, (s32)next);
}
}
