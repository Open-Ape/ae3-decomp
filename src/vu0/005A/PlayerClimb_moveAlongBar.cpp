#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector subtraction. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* The two positions and the fraction are inferred from the distance calculation. */
struct Path {
    f32 fraction;
    u8 pad4[12];
    Vec start;
    Vec end;
};
struct Self {
    u8 pad0[0x20];
    void *body;
    u8 pad24[0x38 - 0x24];
    Path *path;
};

extern "C" {
Vec PlayerBody_getLeft(void *);
f32 Vector_dot(Vec, Vec);
extern f32 game_pictureTime;
}

static inline f32 GetZ(Vec v)
{
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0);
    f32 z;
    /* matching device: read the low word of the upper half. */
    __asm__("sll %0,%1,0" : "=r"(z) : "r"(high));
    return z;
}

/* Moves the grip in proportion to stick input and the supplied speed in units per second, returning true only when
 * clamping movement past either end. */
extern "C" s32 PlayerClimb_moveAlongBar(Self *self, f32 scale)
{
    s32 done = 0;
    f32 speed = GetZ(PlayerBody_getLeft(self->body));
    if (speed != 0.0f) {
        Path *path = self->path;
        Vec start = path->start;
        /* matching device: finish reading the start vector before loading the end. */
        __asm__("" : "+j"(start) : : "memory");
        Vec d = __builtin_mips5900_vsub(15, path->end, start, path->end);
        f32 length = __builtin_sqrtf(Vector_dot(d, d));
        f32 upper = 1.0f;
        if (length > 0.0f) {
            Path *current = self->path;
            f32 fraction = current->fraction - speed * (scale * game_pictureTime / length);
            if (fraction < 0.0f) {
                fraction = 0.0f;
                done = 1;
            } else if (fraction > upper) {
                fraction = upper;
                done = 1;
            }
            current->fraction = fraction;
        }
    }
    return done;
}
