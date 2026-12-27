/* matching device: -mno-check-zero-division drops the divide-by-zero trap. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };
struct Handle { s32 word[4]; };

/* Layout shared with the other handlers of this object. Field roles are inferred. */
struct Self {
    u8 pad0[0x5C];
    f32 counter;
    u8 pad60[0x104 - 0x60];
    f32 bounce;
    f32 radius;
    u8 pad10C[0x158 - 0x10C];
    f32 height;
    f32 speed;
    u8 pad160[0x170 - 0x160];
    s128 origin;
    u8 pad180[0x274 - 0x180];
    s32 hits;
};

extern "C" {
extern const char D_00715C20[], D_00715DC8[], D_00715E08[], D_00715E18[], D_00715E30[], D_00715E48[], D_00715E60[];
extern const char D_00715E78[], D_00715E88[], D_00715E98[], D_00715EA8[];
Handle *effects_playAt(Handle *, const Name *, s128);
s32 EffectHandle_isAlive(Handle *);
void *EffectHandle_placement(Handle *);
Name Octaword_fromText(const char *);
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
f32 Timer_get(f32 *);
f32 luaParam_getNumber(const char *, f32);
s32 luaParam_getInteger(const char *, s32);
Name luaParam_getName(const char *, const char *);
void luaParam_setNamespace(const char *);
s128 BarrelEntity_findGroundAt(Self *, f32);
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 GetY(s128 v)
{
    f32 y;
    /* matching device: read the low word of the rotated lanes as a float. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((v4si)v)));
    return y;
}

static inline s128 SetY(s128 v, f32 y)
{
    v2di high = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    v2di low;
    /* matching device: insert the height into the second lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(high, low);
}

static inline f32 Abs(f32 v)
{
    f32 result;
    /* matching device: abs.s as a helper keeps the limit load ahead of it. */
    __asm__("abs.s %0,%1" : "=f"(result) : "f"(v));
    return result;
}

static inline f32 Height(Self *self)
{
    return GetY(BarrelEntity_findGroundAt(self, Timer_get(&self->counter))) + self->radius;
}

static inline void Spawn(Self *self, const Name &key, const char *scaleName)
{
    s128 position = self->origin;
    Handle handle;
    effects_playAt(&handle, &key, SetY(position, Height(self) - self->radius));
    if (EffectHandle_isAlive(&handle)) {
        f32 scale = luaParam_getNumber(scaleName, 1.0f);
        *(s128 *)((u8 *)EffectHandle_placement(&handle) + 0x40) = MakeVec4(scale, scale, scale, 1.0f);
    }
}

/* Lets the barrel jump off the ground, with effect and sound for the first hard bounces, later with dust from time to
 * time as it rolls. */
extern "C" void BarrelEntity_bounce(Self *self)
{
    self->height = Height(self);
    self->speed = -self->speed * self->bounce;
    luaParam_setNamespace(D_00715C20);
    if (self->hits < luaParam_getInteger(D_00715E08, 3)) {
        if (Abs(self->speed) > luaParam_getNumber(D_00715E18, 0.3f)) {
            Name effect = luaParam_getName(D_00715E48, D_00715E30);
            Name key = Octaword_fromText((const char *)&effect);
            Spawn(self, key, D_00715E60);
            Name sound = luaParam_getName(D_00715E78, D_00715DC8);
            sound_playAt(sound, self->origin, 64, 64, 0, 0, 0, 1.0f);
            self->hits++;
        }
    } else if (Abs(self->speed) < luaParam_getNumber(D_00715E18, 0.3f)) {
        if (self->hits % (s32)luaParam_getNumber(D_00715E88, 4.0f) == 0) {
            Name effect = luaParam_getName(D_00715E98, D_00715E30);
            Name key = Octaword_fromText((const char *)&effect);
            Spawn(self, key, D_00715EA8);
        }
        self->hits++;
    }
}
