// Updates the radar of a searchlight: moves its sound to the beam, picks the loop sound and the colour of the effect
// (red once a target is found, blue while it turns) and eases the sound pitch towards the target distance.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

struct Name { s128 key[2]; };
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; Vec *position, *direction; };
struct Actor {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x370];
    u8 sound[4];
};
struct Light {
    u8 pad[0x6C];
    Actor *actor;
    u8 pad70[0x10];
    s32 state;
    Handle handle;
    f32 volume, pitch, distance;
    u8 pad94[0x3C];
    Vec beam;
    Vec position, direction;
};

extern "C" {
extern const char D_0070F068[], D_0070F080[], D_0070F098[], D_0070F0B0[];
void func_00349DF4(void *, u128, s32);
void func_00349C1C(void *, const char *, u128, s32);
void func_00349D7C(void *, s32, f32);
void func_00349CB8(void *, s32);
void func_00165220(Handle *);
Name Octaword_fromText(const char *);
void *func_00165578(Handle *, const Name *, u128);
Effect *func_0016533C(Handle *);
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 clamp(f32 v, f32 low, f32 high)
{
    /* matching device: the EE max and min instructions, one after the other in the same register. */
    asm("max.s %0,%0,%1" : "+f"(v) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(v) : "f"(high));
    return v;
}
static inline f32 atMost(f32 v, f32 high)
{
    /* matching device: the EE min instruction in place. */
    asm("min.s %0,%0,%1" : "+f"(v) : "f"(high));
    return v;
}
/* Starts the named effect and keeps its handle. */
static inline void setEffect(Handle &out, const char *text)
{
    Handle handle;
    Name name = Octaword_fromText(text);
    func_00165578(&handle, &name, 0);
    out = handle;
}

extern "C" void func_00336C38(Light *self, u8 active, u8 found)
{
    Actor *actor = self->actor;
    Vec reach = __builtin_mips5900_vmulf(15, self->beam, 30.0f, self->beam);
    u128 position = (u128)__builtin_mips5900_vadd(15, (Vec)setY(actor->position, actor->height), reach, reach);
    func_00349DF4(actor->sound, position, 0);
    if (found) {
        if (active && self->state != 2) {
            func_00349C1C(self->actor->sound, D_0070F068, position, 0);
            func_00165220(&self->handle);
            setEffect(self->handle, D_0070F080);
            self->state = 2;
        }
        f32 far = clamp((self->distance - 50.0f) * 0.000999999931f, 0.0f, 1.0f);
        self->volume = atMost(self->volume + 0.1f, 1.0f);
        f32 goal = (1.0f - far) * 0.4f + 1.0f;
        self->pitch = self->pitch * 0.8f + goal * 0.2f;
        func_00349D7C(self->actor->sound, 0, self->pitch);
    } else {
        self->volume = (self->volume - 0.1f) >? 0.0f;
        if (active && self->state != 1) {
            func_00349C1C(self->actor->sound, D_0070F098, position, 0);
            func_00165220(&self->handle);
            setEffect(self->handle, D_0070F0B0);
            self->state = 1;
        }
    }
    if (active) {
        Handle *handle = &self->handle;
        Effect *effect = func_0016533C(handle);
        effect->duration = -1;
        effect->frame = 0;
        func_0016533C(handle)->position = &self->position;
        func_0016533C(handle)->direction = &self->direction;
    } else {
        func_00349CB8(self->actor->sound, 0);
        func_00165220(&self->handle);
        self->state = 0;
    }
}
