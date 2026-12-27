#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct State {
    v4sf pos;
    char pad[0x80];
    v4sf first, second;
};

/* matching device: form each coordinate pair with ppacw. */
static inline v4si Pack(f32 hi, f32 lo)
{
    v4si r;
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

/* Moves the camera slowly closer to the robot while it kills the player. */
extern "C" void MGSMetalBody_cameraCloseIn(State *self, f32 t)
{
    v4sf p = self->pos;
    f32 z = -60.0f;
    v4si xy = Pack(40, 0);
    v4si zw = Pack(0, z);
    /* matching device: preserve the register used for a. */
    register v4sf a asm("t7") = (v4sf)__builtin_mips5900_ppacw(zw, xy);
    self->second = __builtin_mips5900_vadd(15, p, a, a);
    f32 d = 1.0f - t * 0.049999997f;
    z = z - d * d * 100.0f;
    v4sf b = (v4sf)__builtin_mips5900_ppacw(Pack(0, z), xy);
    self->first = __builtin_mips5900_vadd(15, p, b, b);
    /* matching device: separate adjacent operations. */
    __asm__ volatile("" : : : "memory");
}
