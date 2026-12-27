/* matching device: -Os -G0 -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

/* Layouts inferred from field offsets and the step initialization calls. */
struct Handler {
    const void *vt;
};

struct State {
    u8 pad[0x1C];
    void *table;
    void *item;
    s32 timer;
    bool flag;
    u8 pad29;
    bool active;
};

extern "C" s32 enemy_ActionMachine_dispatch(void *, s32);

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const
    {
        if (i >= 0)
            return i < count ? entries[i] : 0;
        return 0;
    }
};
typedef float Vec __attribute__((vector_size(16)));
struct Body { u8 pad[0x40]; Vec pos; };
struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x78 - 0x24];
    Table *table;
    u8 pad7C[0x458 - 0x7C];
    Handler *first;
    u8 pad45C[0x500 - 0x45C];
    State state;
    u8 pad52C[8];
    Handler *second;
    u8 pad538[8];
    u8 steps[0x6D8 - 0x540];
    s32 mode;
};

extern u8 PowerLoader_ImpulseAnimContinuation_vtable[], PowerLoader_ImpulseMoveContinuation_vtable[], D_007336F0[];
extern s8 D_00733B00, D_00733B08;
extern Handler D_00733B10, D_00733B18;
extern "C" s128 PowerLoader_getPlayerPoint(Self *);

static inline f32 length(Vec diff)
{
    Vec square = __builtin_mips5900_vmul(15, diff, diff, diff);
    Vec sum = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    union { s32 i; f32 f; } word;
    /* matching device: extract the low word of the squared length. */
    s32 bits;
    asm("sll %0,%1,0" : "=r"(bits) : "r"((s128)sum));
    word.i = bits;
    /* matching device: leave two cycles before the EE square root. */
    f32 result;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(word.f));
    return result;
}

/* matching device: each path loads the high half after setting the step
   count. The paths share the signed low addition at their join. */
static inline u32 handlerHigh(s32 count)
{
    u32 hi;
    asm volatile("lui %0,%%hi(%1)" : "=r"(hi) : "i"(&D_00733B18), "r"(count));
    return hi;
}

/* Requests the hammer sequence in rider mode with a target less than 60 units away, otherwise requests motion 8. */
extern "C" s32 PowerLoader_enterImpulse(Self *self)
{
    if (!D_00733B00) {
        D_00733B10.vt = PowerLoader_ImpulseMoveContinuation_vtable;
        D_00733B00 = 1;
    }
    if (!D_00733B08) {
        D_00733B18.vt = PowerLoader_ImpulseAnimContinuation_vtable;
        D_00733B08 = 1;
    }
    Vec target = (Vec)PowerLoader_getPlayerPoint(self);
    Vec diff = __builtin_mips5900_vsub(15, target, self->body->pos, target);
    f32 distance = length(diff);
    void *steps;
    s32 count;
    u32 hi;
    if (self->mode && distance < 60.0f) {
        self->state.timer = 0;
        self->state.flag = 0;
        self->state.table = D_007336F0;
        steps = self->steps;
        count = 3;
        /* matching device: order the step address and count in each branch. */
        asm("" : "+r"(count) : "r"(steps));
        self->state.active = 0;
        hi = handlerHigh(count);
    } else {
        Table *table = self->table;
        self->first = &D_00733B10;
        State *s = &self->state;
        /* matching device: retain the lookup result in t6. */
        register void *v asm("t6") = table->get(8);
        /* matching device: make the conditional result live at the join. */
        asm("" : "+r"(v));
        s->item = v;
        s->active = 1;
        s->timer = 0;
        steps = self->steps;
        count = 3;
        /* matching device: finish the item and timer stores before clearing the flag. */
        asm("" : "+r"(count) : "r"(steps) : "memory");
        hi = handlerHigh(count);
        s->flag = 0;
    }
    Handler *handler;
    /* matching device: complete the shared handler address with its low half. */
    asm("addiu %0,%1,%%lo(%2)" : "=r"(handler) : "r"(hi), "i"(&D_00733B18));
    self->second = handler;
    enemy_ActionMachine_dispatch(steps, count);
    return 0;
}
