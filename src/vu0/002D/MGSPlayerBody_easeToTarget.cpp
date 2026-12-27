#include "common.h"

/* Turns an actor towards its stored direction and moves it to its stored place while a timer runs.
   Field names are inferred and follow MGSPlayerBody_stateWallStartForwards and MGSPlayerBody_stateWallStartBackwards, which call this. */

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Self {
    u8 pad0[0x210];
    v4si position;
    v4sf facing;
    u8 pad230[0x110];
    v4sf direction;
    u8 pad350[0x10];
    v4si place;
    u8 pad370[0x3AC];
    f32 timer;
    u8 pad720[0xC];
    f32 duration;
};

extern "C" {
extern f32 game_pictureTime;
void MGSPlayerBody_easeToTarget(Self *self, f32 sign);
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Scale(v4sf v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    /* matching device: interleave the replacement W lane */
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Undoes the previous step of the blend, then blends again for the new time.
   matching device: a macro, because the target is computed again at each use. */
#define EASE(from, to) \
    Add(Scale(Add(Scale(Sub(from, to), remaining - step), to), remaining), Scale(to, t))

/* Glides the player to the stored spot at a wall or ledge and turns him straight towards the wall or away from it
 * while the state's motion runs. */
void MGSPlayerBody_easeToTarget(Self *self, f32 sign)
{
    f32 t = self->timer / self->duration;
    f32 step = game_pictureTime / self->duration;
    if (t >= 1.0f) {
        self->facing = Scale(self->direction, sign);
        self->position = SetW(self->place, 1.0f);
    } else {
        f32 remaining = 1.0f - t;
        self->facing = EASE(self->facing, Scale(self->direction, sign));
        self->position = SetW((v4si)EASE((v4sf)self->position, (v4sf)self->place), 1.0f);
        self->facing = Normalized(self->facing);
    }
}
