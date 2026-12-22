#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: name the VU constant register for the unused lanes of a multiply. */
register Vec unit asm("vf0");

/* A reference to one element of a vector, by index. */
struct Vec4;
struct ElemRef {
    Vec4 *const vector;
    const s32 index;
    ElemRef(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: shift the selected element down with mtsab and qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Words pair(f32 x, f32 y)
{
    Words v;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}

static inline Vec makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words low = pair(x, y);
    Words high = pair(z, w);
    return (Vec)__builtin_mips5900_ppacw(high, low);
}

struct ColorKey {
    u8 r, g, b, a;
    f32 time;
};

struct ParamKey {
    f32 time;
    Vec4 value;
};

/* Layouts and names are inferred from the accesses. The settings go to the object at 0x4C of the scene. */
struct SceneTracks {
    u8 colors[4];
    u8 params[4];
};

struct SceneSettings {
    Vec color;
    f32 unk10, unk14, unk18, unk1C;
    SceneSettings(Vec c, f32 a, f32 b, f32 d, f32 e) : color(c), unk10(a), unk14(b), unk18(d), unk1C(e) {}
};

extern "C" {
s32 func_00260374(void *, ColorKey *, bool, f32);
s32 func_0026059C(void *, ParamKey *, f32);
void *func_00281870();
void *func_00281994(void *);
void func_0027EFE4(void *, const SceneSettings *);
}

/* Applies the colour and the four parameters of the tracks at a given time to the current scene. */
extern "C" void func_00264F60(SceneTracks *self, f32 time)
{
    ColorKey key;
    ParamKey param;
    Vec4 &value = param.value;
    func_00260374(self->colors, &key, false, time);
    func_0026059C(self->params, &param, time);
    SceneSettings settings(__builtin_mips5900_vmulf(15, makeVec(key.r, key.g, key.b, 0.0f), 0.0039215684f, unit),
                           value[0], value[2], value[1], value[3]);
    func_0027EFE4(func_00281994(func_00281870()), &settings);
}
