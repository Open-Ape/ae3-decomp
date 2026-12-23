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
Handle *func_00165578(Handle *, const Name *, s128);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
Name Octaword_fromText(const char *);
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
f32 Timer_get(f32 *);
f32 func_0037B960(const char *, f32);
s32 func_0037BA5C(const char *, s32);
Name func_0037BDC8(const char *, const char *);
void func_0037C0D8(const char *);
s128 func_005BD628(Self *, f32);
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
    return GetY(func_005BD628(self, Timer_get(&self->counter))) + self->radius;
}

static inline void Spawn(Self *self, const Name &key, const char *scaleName)
{
    s128 position = self->origin;
    Handle handle;
    func_00165578(&handle, &key, SetY(position, Height(self) - self->radius));
    if (func_001651E4(&handle)) {
        f32 scale = func_0037B960(scaleName, 1.0f);
        *(s128 *)((u8 *)func_001652A8(&handle) + 0x40) = MakeVec4(scale, scale, scale, 1.0f);
    }
}

extern "C" void func_005BE7C8(Self *self)
{
    self->height = Height(self);
    self->speed = -self->speed * self->bounce;
    func_0037C0D8(D_00715C20);
    if (self->hits < func_0037BA5C(D_00715E08, 3)) {
        if (Abs(self->speed) > func_0037B960(D_00715E18, 0.3f)) {
            Name effect = func_0037BDC8(D_00715E48, D_00715E30);
            Name key = Octaword_fromText((const char *)&effect);
            Spawn(self, key, D_00715E60);
            Name sound = func_0037BDC8(D_00715E78, D_00715DC8);
            func_0036252C(sound, self->origin, 64, 64, 0, 0, 0, 1.0f);
            self->hits++;
        }
    } else if (Abs(self->speed) < func_0037B960(D_00715E18, 0.3f)) {
        if (self->hits % (s32)func_0037B960(D_00715E88, 4.0f) == 0) {
            Name effect = func_0037BDC8(D_00715E98, D_00715E30);
            Name key = Octaword_fromText((const char *)&effect);
            Spawn(self, key, D_00715EA8);
        }
        self->hits++;
    }
}
