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
struct Task { u8 pad[0x14]; Data *data; u8 pad18[0x28]; f32 timer; };
struct Event { void *table; u8 pad[0x3C]; f32 timer; u8 pad44[0xC]; };
struct Controller { f32 *(**table)(Controller *, u128); };

extern "C" {
extern char D_00718808[], D_006B51C0[];
extern u128 D_007188E0;
extern char D_00718870[], D_00718988[];
Name func_0035AB88(const char *);
void func_00378100(Event *, const Name *);
void func_003781D0(Task *, Event *);
void func_0037A6DC(f32 *, f32);
void func_0037A738(f32 *, f32);
Controller *func_00221644();
f32 func_004748AC(Vec, Vec);
Vec func_0044BE04(Vec);
s32 func_0037E060(void *, const char *);
void func_0037D93C(void *, const char *);
}

static inline void notify(Task *self)
{
    Event *e = (Event *)operator new(sizeof(Event));
    const Name &key = func_0035AB88(D_00718808);
    func_00378100(e, &key);
    e->table = D_006B51C0;
    func_0037A6DC(&e->timer, 0.0f);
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

extern "C" void func_005DE900(Task *self)
{
    func_0037A738(&self->timer, 1.0f);
    Data *p = self->data;
    f32 speed = p->speed * 0.8f;
    if (p->reverse != 0.0f)
        speed = -speed;
    Controller *c = func_00221644();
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
    if (!func_0037E060(state, D_00718870)) {
        func_0037D93C(self->data->state, D_00718988);
        notify(self);
    }
}
