/* matching device: use VU0 for the two vertical offsets. */
#include "game/entity/RCCarEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix { s128 x, y, z, w; };

namespace {
/* The mask test suggests visibility. The point and radius are copied together. */
struct Model { u8 pad[0x20]; u64 mask; };
struct View { u8 pad[0x58]; u64 mask; };

struct Sphere { s128 point; f32 radius; };
}

extern "C" {
void func_00355BF0(void *, s128);
void func_0033A950(RCCarModel *, u8);
void func_0033A404(RCCarModel *, Matrix *);
void *func_00281870();
View *func_00281994(void *);
void func_0033A9D8(RCCarModel *);
void func_00285774(s32, s128, f32, s32, s32);
}

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: select the low word from each input. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    s128 hi = m2c_ee_pcpyud(p, p);
    return m2c_ee_pcpyld(hi, lo);
}

static inline s128 Raise(Vec v, f32 y)
{
    /* matching device: pack a vertical offset from scalar float lanes. */
    Vec offset = (Vec)m2c_ee_vec4_bits(0, y, 0, 0);
    Vec result = __builtin_mips5900_vadd(15, v, offset, v);
    return (s128)result;
}

extern "C" void RCCarEntity_preDraw(RCCarEntity *self)
{
    func_00355BF0(&self->path, 0);
    RCCarModel *model = &self->model;
    func_0033A950(model, self->visible);
    func_0033A404(model, (Matrix *)self->transform);
    View *view = func_00281994(func_00281870());
    u64 inView = (view->mask & ((Model *)model->model)->mask) != 0;
    model->width = (self->visible & inView) ? 4.0f : 0.0f;
    model->height = 100.0f;
    func_0033A9D8(model);

    s128 p = SetY(*(s128 *)&self->path.value, self->height.value);
    *(s128 *)&self->position = p;
    self->trailPosition = (Vec)Raise((Vec)p, 0.5f);
    *(s128 *)&self->trailDirection = *(s128 *)&self->transform[2];
    func_00285774(4, Raise((Vec)p, 2.0f), 4.0f, (s32)self, 0);

    Sphere sphere;
    sphere.point = SetY(*(s128 *)&self->path.value, self->height.value);
    sphere.radius = 6.0f;
    *(Sphere *)&self->center = sphere;
}
