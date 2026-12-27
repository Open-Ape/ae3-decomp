#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}


extern "C" u128 mgsPlayer_getPosition();

struct State {
    
    v4sf first, second;
};

/* Calculates the camera place for the last fight, probably against the Ocelot monkey: 60 units behind the player and
 * 40 above. */
extern "C" void MGSBossCamera_followNear(State *self)
{
    v4sf p = (v4sf)mgsPlayer_getPosition();
    v4sf b = (v4sf)MakeVec4(0, 10, 0, 0);
    v4sf a = (v4sf)MakeVec4(0, 40, -60, 0);
    self->second = __builtin_mips5900_vadd(15, p, b, b);
    self->first = __builtin_mips5900_vadd(15, p, a, a);
}
