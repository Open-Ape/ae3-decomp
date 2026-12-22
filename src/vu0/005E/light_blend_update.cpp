/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };
/* One 80-byte record of the holder's list. */
struct Setting {
    Name name;
    s128 color, direction, extra;
};
/* Only the second name of each pair is passed on. */
struct Lookup { Name unused, key; };
struct Holder;
struct Registry;
struct RegistryMethods { void *slots[2]; Holder *(*find)(Registry *, u128); };
struct Registry { RegistryMethods *vt; };
struct Light;
struct LightMethods { void *slots[2]; void (*aim)(Light *, Vec); };
struct Light {
    LightMethods *vt;
    u8 pad[0x2C];
    s128 color;
};
struct Self {
    u8 pad[0x80];
    Name keys[4];
    Name lights[2];
    u8 pad140[0x10];
    u8 ready;
    u8 pad151[0xF];
    Setting settings[4];
    Light *first, *second;
    u8 pad2A8[8];
    u8 blend[0x80];
    Vec value;
};

extern "C" {
extern const u128 D_007192F0;
extern const char D_00719300[];
Registry *func_0037D348();
s32 func_0037CDCC(Holder *, const Name *, Setting *);
void *func_00281870();
Name func_0035AB88(const char *) throw();
void *func_0028197C(void *, const Name &);
Light *func_0027CDB0(void *, const Name *);
void func_0038A42C(void *);
}

static inline Holder *findHolder()
{
    Registry *registry = func_0037D348();
    return registry->vt->find(registry, D_007192F0);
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

extern "C" void func_005E55F8(Self *self)
{
    if (!self->ready) {
        Lookup lookup[4];
        Holder *holder;
        holder = findHolder();
        lookup[0].key = self->keys[0];
        func_0037CDCC(holder, &lookup[0].key, &self->settings[0]);
        holder = findHolder();
        lookup[1].key = self->keys[1];
        func_0037CDCC(holder, &lookup[1].key, &self->settings[1]);
        holder = findHolder();
        lookup[2].key = self->keys[2];
        func_0037CDCC(holder, &lookup[2].key, &self->settings[2]);
        holder = findHolder();
        lookup[3].key = self->keys[3];
        func_0037CDCC(holder, &lookup[3].key, &self->settings[3]);
        void *factory0 = func_00281870();
        Name first = func_0035AB88(D_00719300);
        self->first = func_0027CDB0(func_0028197C(factory0, first), &self->lights[0]);
        void *factory1 = func_00281870();
        Name second = func_0035AB88(D_00719300);
        self->second = func_0027CDB0(func_0028197C(factory1, second), &self->lights[1]);
        self->ready = 1;
    }
    func_0038A42C(self->blend);
    f32 t = low(self->value);
    Light *light = self->first;
    if (light) {
        void (*aim)(Light *, Vec) = light->vt->aim;
        Vec color = mix(self->settings[0].color, self->settings[1].color, t);
        light->color = (s128)color;
        aim(light, mix(self->settings[0].direction, self->settings[1].direction, t));
    }
    Light *other = self->second;
    if (other) {
        Vec color = mix(self->settings[2].color, self->settings[3].color, t);
        other->color = (s128)color;
    }
}
