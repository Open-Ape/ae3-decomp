#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: use the VU constant to build a zero vector. */
register Vec unit asm("vf0");

/* matching device: 64-bit words let the zero stores move past the name copy. */
struct Name { u64 w[4]; } __attribute__((aligned(16)));
struct Matrix { u128 x, y, z, w; };

extern "C" {
/* Vtables of the light classes and of their base. */
extern u8 Scene_Ambient_vtable[], Scene_DirLight_vtable[], Scene_PointLight_vtable[], Scene_SpotLight_vtable[], D_006A4508[];
u128 func_0044BD80(u128, s32, f32) throw();
void func_00441F40(Matrix *) throw();
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v) { return getX((u128)__builtin_mips5900_prot3w((Words)v)); }
static inline f32 getZ(u128 v) { return getX((u128)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0)); }

static inline u128 setX(u128 v, f32 x)
{
    Words lo;
    /* matching device: interleave the new word with the original low half. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(x), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)__builtin_mips5900_prot3w(lo));
}

static inline u128 pair(f32 x, f32 y)
{
    u128 v;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}

/* matching device: build the zero with a packed OR so it stays in a register. */
static inline u128 zeroBits() { return (u128)__builtin_mips5900_por((Pair)(u128)0, (Pair)(u128)0); }

static inline f32 zeroFloat()
{
    f32 f;
    /* matching device: an empty statement schedules the zero after the vector argument. */
    asm("" : "=f"(f) : "0"(0.0f));
    return f;
}

struct Vec4;
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 v) const;
};
struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};
inline void ElemRef::operator=(f32 v) const { p->q = func_0044BD80(p->q, i, v); }

/* Light entries as they are copied into the scene's per-kind lists. Layouts and names are inferred. */
struct Light {
    void *vt;
    Name name;
    u128 color;
    bool enabled;
    s32 mask;
    Light() {}
    Light(const Name &n) : name(n), color(0), enabled(false), mask(15) {}
    ~Light() { vt = D_006A4508; }
};
struct AmbientLight : Light {
    AmbientLight(const Name &n) : Light(n) { vt = Scene_Ambient_vtable; }
};
struct DirectionalLight : Light {
    u128 direction;
    DirectionalLight(const Name &n) : Light(n), direction(0) { vt = Scene_DirLight_vtable; }
};
struct PointLight : Light {
    u128 position;
    PointLight(const Name &n) : Light(n), position(0) { vt = Scene_PointLight_vtable; }
};
struct SpotLight : Light {
    u128 position, direction;
    f32 inner, outer;
    /* matching device: the caller supplies the zero vector and the color is cleared last. */
    SpotLight(const Name &n, u128 zero)
    {
        name = n;
        enabled = false;
        position = zero;
        outer = inner = 0;
        direction = zero;
        color = zero;
        mask = 15;
        vt = Scene_SpotLight_vtable;
    }
};

/* A stored light seen through its virtual setters. */
struct Entry;
struct EntryVt {
    void *pad00[4];
    void (*setDirection)(Entry *, u128);
    void *pad14;
    void (*setPosition)(Entry *, u128);
    void *pad1C;
    void (*setParam)(Entry *, const char *, u128);
};
struct Entry {
    EntryVt *vt;
    u8 pad04[0x2C];
    u128 color;
    bool enabled;
    s32 mask;
};

struct Scene;
struct ColorKey { u8 r, g, b, a; f32 time; };
/* x: intensity, y: outer angle, z: difference between the outer and the inner angle. */
struct ParamKey { f32 time; u128 value; };

/* An animated light: its name, kind and key tracks. */
struct LightTrack {
    Name name;
    s32 kind, mask;
    u8 pad28[8];
    u8 transform[0x30];
    u8 colors[4], states[4], params[4];
};

extern "C" {
void *func_00281870() throw();
Scene *func_00281994(void *) throw();
Entry *func_0027CDB0(Scene *, LightTrack *) throw();
Entry *func_0027CCFC(Scene *, s32) throw();
s32 func_0027D2FC(Scene *, const Light &) throw();
s32 func_0027D194(Scene *, const Light &) throw();
s32 func_0027D248(Scene *, const Light &) throw();
s32 func_0027D478(Scene *, const Light &) throw();
void func_002810C4(Scene *) throw();
s32 func_00260000(void *, Matrix *, bool *, f32) throw();
s32 func_002601BC(void *, s32 *, f32) throw();
s32 func_00260374(void *, ColorKey *, bool, f32) throw();
s32 func_0026059C(void *, ParamKey *, f32) throw();
}

/* Each helper returns the id of the added light. */
static inline s32 addAmbient(Scene *scene, const Name &n) { return func_0027D2FC(scene, AmbientLight(n)); }
static inline s32 addDirectional(Scene *scene, const Name &n) { return func_0027D194(scene, DirectionalLight(n)); }
static inline s32 addPoint(Scene *scene, const Name &n) { return func_0027D248(scene, PointLight(n)); }
static inline s32 addSpot(Scene *scene, const Name &n, u128 zero)
{
    return func_0027D478(scene, SpotLight(n, zero));
}

/* Creates the light on first use, then applies its tracks at the given time. */
extern "C" void func_00512CCC(LightTrack *self, f32 time)
{
    /* matching device: one variable for two values keeps the zero out of the block-local registers. */
    u128 work;
    Scene *scene = func_00281994(func_00281870());
    if (!func_0027CDB0(scene, self)) {
        s32 id;
        switch (self->kind) {
        case 0:
            id = addAmbient(scene, self->name);
            func_0027CCFC(scene, id)->mask = self->mask;
            break;
        case 1:
            id = addDirectional(scene, self->name);
            func_0027CCFC(scene, id)->mask = self->mask;
            break;
        case 2:
            id = addPoint(scene, self->name);
            func_0027CCFC(scene, id)->mask = self->mask;
            break;
        case 3:
            work = zeroBits();
            id = addSpot(scene, self->name, work);
            func_0027CCFC(scene, id)->mask = self->mask;
            break;
        }
        func_002810C4(scene);
    }
    Entry *entry = func_0027CDB0(scene, self);
    if (!entry)
        return;

    Matrix m;
    bool moved;
    func_00441F40(&m);
    if (func_00260000(self->transform, &m, &moved, time)) {
        entry->vt->setPosition(entry, m.w);
        entry->vt->setDirection(entry, m.z);
    }
    ColorKey rgba;
    func_00260374(self->colors, &rgba, moved, time);
    Vec4 color;
    work = pair(rgba.r, rgba.g);
    color.q = (u128)__builtin_mips5900_vmulf(
        15, (Vec)__builtin_mips5900_ppacw((Words)pair(rgba.b, rgba.a), (Words)work), 0.00392156839f, unit);
    if (self->kind)
        color[3] = zeroFloat();
    s32 state;
    if (func_002601BC(self->states, &state, time))
        entry->enabled = state == 0;
    switch (self->kind) {
    case 2: {
        ParamKey key;
        if (func_0026059C(self->params, &key, time)) {
            f32 k = getX(key.value);
            color.q = (u128)__builtin_mips5900_vmulf(15, (Vec)color.q, k * k, unit);
            entry->color = color.q;
        }
        break;
    }
    case 3: {
        ParamKey key;
        if (func_0026059C(self->params, &key, time)) {
            f32 k = getX(key.value);
            f32 y = getY(key.value);
            f32 z = getZ(key.value);
            color.q = (u128)__builtin_mips5900_vmulf(15, (Vec)color.q, k * k, unit);
            entry->color = color.q;
            Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
            entry->vt->setDirection(entry, (u128)__builtin_mips5900_vsub(15, zero, (Vec)m.z, zero));
            entry->vt->setParam(entry, "innerAngle", setX(0, y - z));
            entry->vt->setParam(entry, "outerAngle", setX(0, y));
        }
        break;
    }
    default:
        entry->color = color.q;
        break;
    }
}
