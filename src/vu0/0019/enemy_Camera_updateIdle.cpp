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
extern u8 preference_enemy_debug, preference_hideAll;
extern s32 transmitters_count;
Entry *EntityHandle_get(Handle *);
s32 EntityHandle_isValid(Handle *);
Entry *entities_find(const Candidate *);
void *EntityHandle_assign(Handle *, Entry *);
void EntityHandle_destruct(Handle *);
void SightSensor_update(State *, const Point &, const Point &, const u128 *);
Candidate *transmitters_get(s32);
s32 zak_kiz_Machine_dispatch(void *, s32);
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

/* Checks for the player and scans active transmitters, adopting a different valid transmitter target if the machine
 * accepts the encounter. */
extern "C" s32 enemy_Camera_updateIdle(Actor *self, void *task)
{
    State *state = &self->state;
    bool flag = false;
    if (preference_enemy_debug)
        flag = !preference_hideAll;
    self->state.flag = flag;
    self->state.active = true;
    Candidate *best = 0;
    struct { Handle h; Point origin, direction, position; } frame;
    frame.origin = EntityHandle_get(&self->origin)->position;
    frame.direction = self->body->direction;
    frame.position = self->body->position;
    SightSensor_update(state, frame.position, frame.direction, &frame.origin.q);

    s32 count = transmitters_count;
    /* Largest value of the EE float format (bits 0x7FFFFFFF). */
    f32 limit = 6.8056469e38f;
    for (s32 i = 0; i < count; ++i) {
        Candidate *item = transmitters_get(i);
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
        EntityHandle_assign(&h, entities_find(best));
        if (EntityHandle_isValid(&h) && EntityHandle_get(&h)->valid()) {
            Handle *target = &self->target;
            if (target->ptr != h.ptr && zak_kiz_Machine_dispatch(task, 3)) {
                EntityHandle_assign(target, h.ptr);
                self->timer = 8.0f;
            }
        }
        EntityHandle_destruct(&h);
    }
    return 0;
}
