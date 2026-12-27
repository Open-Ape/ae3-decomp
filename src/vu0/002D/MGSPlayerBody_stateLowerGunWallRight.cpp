#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xEE];
    u128 q210;
    v4sf v220, v230;
    u8 pad240[0x100];
    v4sf v340;
    u8 pad350[16];
    u128 q360;
    u8 pad370[0x384];
    s32 flags;
    u8 pad6F8[0x24];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};

extern "C" {
extern Name D_006FDBC0;
extern f32 game_pictureTime;
void MGSPlayerBody_stateWallLookRight(Self *);
s32 MGSPlayerBody_reactToHit(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
}

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* State of the player: lowers the banana gun and steps back behind the wall on whose right end he stood. */
extern "C" void MGSPlayerBody_stateLowerGunWallRight(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FDBC0, 1.0f, 0);
        self->duration -= game_pictureTime;
        self->v220 = __builtin_mips5900_vmulf(15, self->v220, -1.0f, self->v220);
    } else {
        self->b121 = true;
    }
    self->flags |= 0x122;
    if (!MGSPlayerBody_reactToHit(self)) {
        self->timer += game_pictureTime;
        self->weight = 1.0f - self->timer / self->duration;
        if (self->timer < game_pictureTime * 21.0f) {
            v4sf a = normalized(self->v340);
            v4sf up;
            up = __builtin_mips5900_vsub(13, vz, vz, up);
            up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
            v4sf x = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, up), up, a);
            x = __builtin_mips5900_vmulf(15, x, 10.0f, x);
            x = __builtin_mips5900_vmulf(15, x, 0.049999997f, x);
            self->v230 = __builtin_mips5900_vadd(15, self->v230, x, self->v230);
        }
        if (self->duration <= self->timer) {
            self->q210 = self->q360;
            self->weight = 0;
            self->timer = 0;
            self->flags |= 0x10;
            self->next = MGSPlayerBody_stateWallLookRight;
        }
    }
}
