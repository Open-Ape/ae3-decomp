/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "game/entity/LightHandlerEntity.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));

typedef simd::Octaword Name;
/* Only the second name of each pair is passed on. */
struct Lookup { Name unused, key; };
struct LightHolderPart;
struct Light;
struct LightMethods { void *slots[2]; void (*aim)(Light *, Vec); };
struct Light {
    LightMethods *vt;
    u8 pad[0x2C];
    s128 color;
};

extern "C" {
extern const u128 D_007192F0; /* "iLightHolder" */
extern const char D_00719300[];
Entity *getTrapSingle();
s32 LightHolder_find(LightHolderPart *, const Name *, LightHandlerEntityColor *);
void *getSceneManager();
Name Octaword_fromText(const char *) throw();
void *SceneManager_find(void *, const Name &);
Light *Scene_findLight(void *, const Name *);
void ValueInterface_drawDebug(void *);
}

static inline LightHolderPart *findHolder()
{
    return (LightHolderPart *)getTrapSingle()->query(D_007192F0);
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
        LightHolderPart *holder;
        holder = findHolder();
        lookup[0].key = self->settings.colors[0];
        LightHolder_find(holder, &lookup[0].key, &self->firstColors[0]);
        holder = findHolder();
        lookup[1].key = self->settings.colors[1];
        LightHolder_find(holder, &lookup[1].key, &self->firstColors[1]);
        holder = findHolder();
        lookup[2].key = self->settings.colors[2];
        LightHolder_find(holder, &lookup[2].key, &self->secondColors[0]);
        holder = findHolder();
        lookup[3].key = self->settings.colors[3];
        LightHolder_find(holder, &lookup[3].key, &self->secondColors[1]);
        void *factory0 = getSceneManager();
        Name first = Octaword_fromText(D_00719300);
        self->first = Scene_findLight(SceneManager_find(factory0, first), &self->settings.lights[0]);
        void *factory1 = getSceneManager();
        Name second = Octaword_fromText(D_00719300);
        self->second = Scene_findLight(SceneManager_find(factory1, second), &self->settings.lights[1]);
        self->started = 1;
    }
    ValueInterface_drawDebug(&self->blend);
    f32 t = low(self->blend.value);
    Light *light = (Light *)self->first;
    if (light) {
        void (*aim)(Light *, Vec) = light->vt->aim;
        Vec color = mix(self->firstColors[0].color, self->firstColors[1].color, t);
        light->color = (s128)color;
        aim(light, mix(self->firstColors[0].direction, self->firstColors[1].direction, t));
    }
    Light *other = (Light *)self->second;
    if (other) {
        Vec color = mix(self->secondColors[0].color, self->secondColors[1].color, t);
        other->color = (s128)color;
    }
}
