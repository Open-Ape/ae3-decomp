#include "common.h"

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
struct VWaitingForEscape_006B5210 { u8 pad[0x14]; Data *data; u8 pad18[0x28]; f32 timer; };
struct EntityState { void *table; u8 pad[0x3C]; f32 timer; u8 pad44[0xC]; };
struct Controller { f32 *(**table)(Controller *, u128); };

extern "C" {
extern char D_00718808[], VWaitingForTouchState_006B51C0_vtable[];
extern u128 D_007188E0;
extern char D_00718870[], D_00718988[];
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name *);
void func_003781D0(VWaitingForEscape_006B5210 *, EntityState *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
Controller *getPlayer();
f32 func_004748AC(Vec, Vec);
Vec func_0044BE04(Vec);
s32 MessagePipe_takeText(void *, const char *);
void func_0037D93C(void *, const char *);
}

static inline void notify(VWaitingForEscape_006B5210 *self)
{
    EntityState *e = (EntityState *)operator new(sizeof(EntityState));
    const Name &key = Octaword_fromText(D_00718808);
    EntityState_construct_base(e, &key);
    e->table = VWaitingForTouchState_006B51C0_vtable;
    Timer_set(&e->timer, 0.0f);
    func_003781D0(self, e);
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

extern "C" void VWaitingForEscape_006B5210_onUpdate(VWaitingForEscape_006B5210 *self)
{
    Timer_advance(&self->timer, 1.0f);
    Data *p = self->data;
    f32 speed = p->speed * 0.8f;
    if (p->reverse != 0.0f)
        speed = -speed;
    Controller *c = getPlayer();
    f32 value = maximum(p->distance + speed * c->table[2](c, D_007188E0)[2], 0.0f);
    Vec d = __builtin_mips5900_vsub(15, self->data->start, self->data->end, self->data->start);
    value = minimum(value, __builtin_sqrtf(func_004748AC(d, d)));
    p->distance = value;
    Data *data = self->data;
    Vec dir = __builtin_mips5900_vsub(15, data->end, data->start, data->start);
    f32 distance = data->distance;
    Vec unit = func_0044BE04(dir);
    u8 *state = self->data->state;
    Vec step = __builtin_mips5900_vmulf(15, unit, distance, unit);
    data->position = __builtin_mips5900_vadd(15, data->start, step, data->start);
    if (!MessagePipe_takeText(state, D_00718870)) {
        func_0037D93C(self->data->state, D_00718988);
        notify(self);
    }
}
