#include "common.h"

typedef int v4si_2EA5F4 __attribute__((vector_size(16)));
static inline v4si_2EA5F4 Vec4_2EA5F4(f32 x, f32 y, f32 z, f32 w)
{
    v4si_2EA5F4 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { u8 pad[0x210]; v4si_2EA5F4 v; } S_2EA5F4;
extern S_2EA5F4 *D_00693D28;

/* Gives other objects the position of the player, or the origin if there is no player. */
v4si_2EA5F4 mgsPlayer_getPosition(void) {
    if (D_00693D28 == NULL) {
        return Vec4_2EA5F4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    return D_00693D28->v;
}
