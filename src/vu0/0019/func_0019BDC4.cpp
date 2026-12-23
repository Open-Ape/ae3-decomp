/* matching device: -mvu0-use-vf1-vf31 for the distance calculation. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the position copies, handle checks and distance search. */
struct Point { u128 q; };
struct Body { u8 pad[0x40]; Point position, direction; };
struct Entry {
    u8 pad[0x30];
    Point position;
    u8 pad40[0xC];
    u32 state;
    bool valid() const { return state < 2; }
};
struct Handle { Entry *ptr; s32 generation; };
struct Candidate {
    u8 pad[0x50];
    Vec position;
    s32 state;
};
struct State {
    u8 pad[0x1C];
    bool flag, active;
};
struct Actor {
    u8 pad[0x1C];
    Body *body;
    u8 pad20[0x628 - 0x20];
    State state;
    u8 pad646[0x758 - 0x646];
    Handle origin, target;
    u8 pad768[0x7E8 - 0x768];
    f32 timer;
};

extern "C" {
extern u8 D_006354E9, D_006354E0;
extern s32 D_00649098;
Entry *func_0020B468(Handle *);
s32 EntityHandle_isValid(Handle *);
Entry *entities_find_0020B130(const Candidate *);
void *EntityHandle_assign(Handle *, Entry *);
void EntityHandle_destruct(Handle *);
void func_00184520(State *, const Point &, const Point &, const u128 *);
Candidate *func_00235278(s32);
s32 func_0017C88C(void *, s32);
}

static inline f32 length(Vec d)
{
    Vec sum = __builtin_mips5900_vmul(15, d, d, d);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    /* matching device: extract the low word of the squared distance. */
    f32 square;
    asm("sll %0,%1,0" : "=r"(square) : "r"(sum));
    return __builtin_sqrtf(square);
}

extern "C" s32 func_0019BDC4(Actor *self, void *task)
{
    State *state = &self->state;
    bool flag = false;
    if (D_006354E9)
        flag = !D_006354E0;
    self->state.flag = flag;
    self->state.active = true;
    Candidate *best = 0;
    struct { Handle h; Point origin, direction, position; } frame;
    frame.origin = func_0020B468(&self->origin)->position;
    frame.direction = self->body->direction;
    frame.position = self->body->position;
    func_00184520(state, frame.position, frame.direction, &frame.origin.q);

    s32 count = D_00649098;
    /* Largest value of the EE float format (bits 0x7FFFFFFF). */
    f32 limit = 6.8056469e38f;
    for (s32 i = 0; i < count; ++i) {
        Candidate *item = func_00235278(i);
        if (item->state == 1) {
            Vec d = __builtin_mips5900_vsub(15, item->position, (Vec)self->body->position.q, item->position);
            f32 distance = length(d);
            if (!best) {
                best = item;
            } else if (distance < limit) {
                limit = distance;
                best = item;
            }
        }
    }
    if (best) {
        Handle &h = frame.h;
        h.ptr = 0;
        EntityHandle_assign(&h, entities_find_0020B130(best));
        if (EntityHandle_isValid(&h) && func_0020B468(&h)->valid()) {
            Handle *target = &self->target;
            if (target->ptr != h.ptr && func_0017C88C(task, 3)) {
                EntityHandle_assign(target, h.ptr);
                self->timer = 8.0f;
            }
        }
        EntityHandle_destruct(&h);
    }
    return 0;
}
