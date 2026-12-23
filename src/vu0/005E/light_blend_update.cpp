/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "game/entity/LightHandlerEntity.h"

typedef float Vec __attribute__((vector_size(16)));

typedef simd::Octaword Name;
/* Only the second name of each pair is passed on. */
struct Lookup { Name unused, key; };
struct Holder;
struct Light;
struct LightMethods { void *slots[2]; void (*aim)(Light *, Vec); };
struct Light {
    LightMethods *vt;
    u8 pad[0x2C];
    s128 color;
};

extern "C" {
extern const u128 D_007192F0;
extern const char D_00719300[];
Entity *func_0037D348();
s32 func_0037CDCC(Holder *, const Name *, LightHandlerEntityColor *);
void *func_00281870();
Name Octaword_fromText(const char *) throw();
void *func_0028197C(void *, const Name &);
Light *func_0027CDB0(void *, const Name *);
void func_0038A42C(void *);
}

static inline Holder *findHolder()
{
    return (Holder *)func_0037D348()->query(D_007192F0);
}

/* matching device: read the low word of a quadword register as a float. */
static inline f32 low(Vec v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline Vec mix(s128 from, s128 to, f32 t)
{
    Vec a = (Vec)from;
    Vec b = (Vec)to;
    a = __builtin_mips5900_vmulf(15, a, 1.0f - t, a);
    b = __builtin_mips5900_vmulf(15, b, t, b);
    return __builtin_mips5900_vadd(15, a, b, a);
}

extern "C" void LightHandlerEntity_preDraw(LightHandlerEntity *self)
{
    if (!self->started) {
        Lookup lookup[4];
        Holder *holder;
        holder = findHolder();
        lookup[0].key = self->settings.colors[0];
        func_0037CDCC(holder, &lookup[0].key, &self->firstColors[0]);
        holder = findHolder();
        lookup[1].key = self->settings.colors[1];
        func_0037CDCC(holder, &lookup[1].key, &self->firstColors[1]);
        holder = findHolder();
        lookup[2].key = self->settings.colors[2];
        func_0037CDCC(holder, &lookup[2].key, &self->secondColors[0]);
        holder = findHolder();
        lookup[3].key = self->settings.colors[3];
        func_0037CDCC(holder, &lookup[3].key, &self->secondColors[1]);
        void *factory0 = func_00281870();
        Name first = Octaword_fromText(D_00719300);
        self->first = func_0027CDB0(func_0028197C(factory0, first), &self->settings.lights[0]);
        void *factory1 = func_00281870();
        Name second = Octaword_fromText(D_00719300);
        self->second = func_0027CDB0(func_0028197C(factory1, second), &self->settings.lights[1]);
        self->started = 1;
    }
    func_0038A42C(&self->blend);
    f32 t = low(self->blend.value);
    Light *light = (Light *)self->first;
    if (light) {
        void (*aim)(Light *, Vec) = light->vt->aim;
        Vec color = mix((s128 &)self->firstColors[0].color, (s128 &)self->firstColors[1].color, t);
        light->color = (s128)color;
        aim(light, mix((s128 &)self->firstColors[0].direction, (s128 &)self->firstColors[1].direction, t));
    }
    Light *other = (Light *)self->second;
    if (other) {
        Vec color = mix((s128 &)self->secondColors[0].color, (s128 &)self->secondColors[1].color, t);
        other->color = (s128)color;
    }
}
