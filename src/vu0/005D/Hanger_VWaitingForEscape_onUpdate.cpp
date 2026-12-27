#include "common.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the two endpoints and the interpolated position. */
struct Data {
    u8 pad0[0xF4];
    f32 speed;
    u8 padF8[0x154 - 0xF8];
    f32 distance;
    u8 pad158[8];
    Vec start, end;
    u8 pad180[0x1C0 - 0x180];
    Vec position;
    u8 state[0x314 - 0x1D0];
    f32 reverse;
};

struct Name { u128 a, b; };
struct Hanger_VWaitingForEscape { u8 pad[0x14]; Data *data; u8 pad18[0x28]; f32 timer; };
struct StateBase { void *table; u8 pad[0x3C]; f32 timer; u8 pad44[0xC]; };

extern "C" {
extern char D_00718808[], Hanger_VWaitingForTouchState_vtable[];
extern u128 D_007188E0; /* "iHanger" */
extern char D_00718870[], D_00718988[];
Name Octaword_fromText(const char *);
void EntityState_construct_base(StateBase *, const Name *);
void EntityState_changeTo(Hanger_VWaitingForEscape *, StateBase *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
Entity *getPlayer();
f32 Vector_dot(Vec, Vec);
Vec simd_normalize(Vec);
s32 MessagePipe_takeText(void *, const char *);
void MessagePipe_sendText(void *, const char *);
}

static inline void notify(Hanger_VWaitingForEscape *self)
{
    StateBase *e = (StateBase *)operator new(sizeof(StateBase));
    const Name &key = Octaword_fromText(D_00718808);
    EntityState_construct_base(e, &key);
    e->table = Hanger_VWaitingForTouchState_vtable;
    Timer_set(&e->timer, 0.0f);
    EntityState_changeTo(self, e);
}

/* matching device: the retail max.s and min.s issue early, as an instruction without a scheduling class does. */
static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Moves the hanging player sideways along the bar by the input, never past its ends; waits for the player again after
 * the release. */
extern "C" void Hanger_VWaitingForEscape_onUpdate(Hanger_VWaitingForEscape *self)
{
    Timer_advance(&self->timer, 1.0f);
    Data *p = self->data;
    f32 speed = p->speed * 0.8f;
    if (p->reverse != 0.0f)
        speed = -speed;
    Entity *player = getPlayer();
    f32 value = maximum(p->distance + speed * ((HangerPart *)player->query(D_007188E0))->unknown_08, 0.0f);
    Vec d = __builtin_mips5900_vsub(15, self->data->start, self->data->end, self->data->start);
    value = minimum(value, __builtin_sqrtf(Vector_dot(d, d)));
    p->distance = value;
    Data *data = self->data;
    Vec dir = __builtin_mips5900_vsub(15, data->end, data->start, data->start);
    f32 distance = data->distance;
    Vec unit = simd_normalize(dir);
    u8 *state = self->data->state;
    Vec step = __builtin_mips5900_vmulf(15, unit, distance, unit);
    data->position = __builtin_mips5900_vadd(15, data->start, step, data->start);
    if (!MessagePipe_takeText(state, D_00718870)) {
        MessagePipe_sendText(self->data->state, D_00718988);
        notify(self);
    }
}
