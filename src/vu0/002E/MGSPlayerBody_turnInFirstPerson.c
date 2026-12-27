#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline f32 GetX(v4si v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
typedef struct {
    u8 pad[0x250];
    v4sf turn;
    u8 pad260[0x430];
    v4si input;
    u8 pad6A0[0x34];
    f32 speed;
    u8 pad6D8[0x78];
#ifndef VERSION_SCPS_15096
    f32 scale; /* not in the Japanese version */
#endif
} State;

/* Turns the owner by the X part of the input. */
void MGSPlayerBody_turnInFirstPerson(State *self) {
#ifdef VERSION_SCPS_15096
    f32 angle = -(GetX(self->input) * self->speed * 0.01745329052f);
#else
    f32 angle = -(GetX(self->input) * self->scale * self->speed * 0.01745329052f);
#endif
    self->turn = __builtin_mips5900_vadd(15, self->turn, (v4sf)Vec4(0.0f, angle, 0.0f, 0.0f), self->turn);
}
