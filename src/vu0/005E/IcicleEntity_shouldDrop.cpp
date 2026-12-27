#include "common.h"

typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

struct Name {
    u128 lo, hi;
};

struct Target {
    u8 pad0[0x30];
    v4sf pos;
};

struct Self {
    u8 pad0[0x30];
    v4sf pos;
    u8 pad40[0xE0 - 0x40];
    f32 radius;
    u8 padE4[8];
    u8 mode;
    u8 padED[0x1A8 - 0xED];
    u8 list[1];
};

extern "C" {
extern char D_00718F60[];
Target *getPlayer(void);
f32 Vector_dot(v4sf, v4sf);
void Octaword_fromText(Name *, const char *);
s32 MessagePipe_take(void *, Name *);
}

/* matching device: the y lane is replaced by zero with pextlw, as retail */
static inline v4sf FlattenY(v4sf v)
{
    v2di lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), lo);
}

static inline bool IsNear(f32 dist, f32 radius)
{
    return dist < radius;
}

static inline s32 HasName(Self *self)
{
    Name name;
    Octaword_fromText(&name, D_00718F60);
    return MessagePipe_take(self->list, &name) != 0;
}

/* Mode 1: 0 without a target, 1 within the horizontal radius. Otherwise, or when farther: whether the list has the name. */
extern "C" s32 IcicleEntity_shouldDrop(Self *self)
{
    if (self->mode == 1) {
        Target *target = getPlayer();
        if (target == NULL) {
            return 0;
        }
        v4sf d = __builtin_mips5900_vsub(15, FlattenY(target->pos), FlattenY(self->pos), d);
        if (IsNear(__builtin_sqrtf(Vector_dot(d, d)), self->radius)) {
            return 1;
        }
        return HasName(self);
    }
    return HasName(self);
}
