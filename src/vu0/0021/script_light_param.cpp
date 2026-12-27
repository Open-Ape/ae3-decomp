#include "common.h"
#include "game/entity/parts.h"

typedef long long Pair __attribute__((vector_size(16)));

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    f32 last() const;
    void set(f32 value) const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;

    Lane operator[](s32 i) { return Lane(this, i); }
};

/* matching device: float vector halves give the retail copy order for a name. */
typedef float Half __attribute__((vector_size(16)));
struct Name { Half low, high; };

struct Light {
    Name name;
    Vec4 color, fade, direction;

    Light();
};

struct ServiceTable { void *unk0, *unk4; void *(*find)(Entity *, u128); };

extern "C" {
extern char D_006E0AB8[];
extern u128 D_006E30B0; /* "iLightHolder" */
extern char D_006E30C0[], D_006E30C8[], D_006E30D0[], D_006E30D8[];
extern char D_006E30E0[], D_006E30E8[], D_006E30F0[], D_006E30F8[];
extern char D_006E3100[], D_006E3108[], D_006E3110[], D_006E3118[];
void LightParam_construct(Light *);
Name script_getName(void *, int, const char *, const char *);
f32 script_getNumber(void *, int, const char *, f32);
Entity *getTrapSingle();
void LightHolder_add(void *, Light *);
u128 simd_Vector_with(u128, s32, f32);
}

inline Light::Light() { LightParam_construct(this); }

/* matching device: the lane is shifted down with the quadword funnel shift, as in the shared
   lane helpers; the nops are the padding those helpers carry before the shift amount is set. */
__attribute__((always_inline)) inline Lane::operator f32() const
{
    u128 t;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    s32 i;
    asm("sll %0,%1,0" : "=r"(i) : "r"(t));
    union { s32 i; f32 f; } v;
    v.i = i;
    return v.f;
}

/* matching device: same read, but the early clobber keeps the word out of the register of a
   lane index that ends here. */
__attribute__((always_inline)) inline f32 Lane::last() const
{
    u128 t;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    s32 i;
    asm("sll %0,%1,0" : "=&r"(i) : "r"(t));
    union { s32 i; f32 f; } v;
    v.i = i;
    return v.f;
}

inline void Lane::operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, index, value); }

/* The first lane update is expanded in place; the others call the shared copy. */
inline void Lane::set(f32 value) const
{
    register Pair mask asm("t7"); /* matching device: fixes the mask register */
    Pair word;
    union { f32 f; s32 i; } v;
    v.f = value;
    mask = (Pair)(u128)0xFFFFFFFF;
    asm("pand %0,%1,%2" : "=r"(word) : "r"(v.i), "r"(mask));
    s32 shift = 16 - index * 4;
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)vector->q, mask), word);
}

/* Adds a light described by the table at stack index 1; missing fields keep the defaults. */
extern "C" s32 script_light_param(void *L)
{
    Light light;
    s32 table = 1;
    light.name = script_getName(L, table, D_006E0AB8, 0);

    Vec4 color = light.color;
    light.color[0].set(script_getNumber(L, table, D_006E30C0, color[0]));
    light.color[1] = script_getNumber(L, table, D_006E30C8, color[1]);
    light.color[2] = script_getNumber(L, table, D_006E30D0, color[2]);
    light.color[3] = script_getNumber(L, table, D_006E30D8, color[3]);

    Vec4 fade = light.fade;
    light.fade[0] = script_getNumber(L, table, D_006E30E0, fade[0]);
    light.fade[1] = script_getNumber(L, table, D_006E30E8, fade[1]);
    light.fade[2] = script_getNumber(L, table, D_006E30F0, fade[2]);
    light.fade[3] = script_getNumber(L, table, D_006E30F8, fade[3]);

    Vec4 direction = light.direction;
    light.direction[0] = script_getNumber(L, table, D_006E3100, direction[0].last());
    light.direction[1] = script_getNumber(L, table, D_006E3108, direction[1].last());
    light.direction[2] = script_getNumber(L, table, D_006E3110, direction[2].last());
    light.direction[3] = script_getNumber(L, table, D_006E3118, direction[3].last());

    Entity *service = getTrapSingle();
    LightHolder_add(service->query(D_006E30B0), &light);
    return 0;
}
