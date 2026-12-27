#include "common.h"
#include "game/entity/SaruCar2Entity.h"

typedef struct { u8 bytes[4]; } Handle;
typedef struct { s128 a, b; } Name;
typedef int Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
extern const char D_00719B60[];
Name *Octaword_fromText(Name *, const char *);
Handle *effects_playAt(Handle *, const Name *, s128);

static inline s128 point(s128 v)
{
    s128 packed;

    /* matching device: pack the homogeneous coordinate from a scalar. */
    __asm__("ppacw %0,%1,%2" : "=&r"(packed) : "r"(0x3F800000), "r"(v));
    s128 zw = (s128)__builtin_mips5900_prot3w((Vec)packed);
    return (s128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

/* Starts the two tail lamp effects in the first update of the car and only counts the updates after that. */
void SaruCar2Entity_startTailLamps(SaruCar2Entity *self)
{
    Handle handle;
    Name name;
    s32 frame = ++self->fC20;
    if (self->fC0C && frame == 1) {
        s128 position = self->position;
        Octaword_fromText(&name, D_00719B60);
        s128 pos = point(position);
        effects_playAt(&handle, &name, pos);
        *(Handle *)&self->fC24 = handle;
        Octaword_fromText(&name, D_00719B60);
        effects_playAt(&handle, &name, pos);
        *(Handle *)((u8 *)&self->fC24 + 4) = handle;
    }
}
