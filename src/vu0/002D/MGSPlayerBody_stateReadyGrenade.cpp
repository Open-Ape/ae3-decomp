#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Actor {
    u8 pad[0x11D];
    bool landed;
    u8 pad11E[0xF2];
    s128 pos;
    v4sf v220;
    u8 pad230[0xB0];
    v4sf v2E0;
    v4si v2F0;
    u8 pad300[0x3D8];
    f32 speed;
    u8 pad6DC[0x18];
    int flags;
    u8 pad6F8[0x24];
    f32 timer, f720;
    u8 pad724[8];
    f32 duration;
    u8 pad730[0x10];
    void (*next)(Actor *);
};

extern "C" {
extern f32 game_pictureTime;
extern Name D_006FDE60;
extern Name D_006FDE80;
extern char D_006FDEA0[];
extern char D_006FDEB8[];
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
int MGSPlayerBody_reactToHit(Actor *);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
int sound_playAt(const Name &, s128, int, int, int, int, int, f32);
void MGSPlayerBody_stateThrowGrenade(Actor *);
void MGSPlayerBody_stateStandOrRun(Actor *);
}

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    /* matching device: interleave the replacement W lane */
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    /* matching device: lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* State of the player: lifts a pineapple grenade and waits; letting the stick go quickly throws it, letting it go
 * slowly gives up; a hit makes him drop it. */
extern "C" void MGSPlayerBody_stateReadyGrenade(Actor *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FDE60, 1.0f, 0);
        self->duration -= game_pictureTime;
        self->f720 = 0;
    }
    self->flags |= 0x40;
    if (MGSPlayerBody_reactToHit(self)) {
        Matrix_00277E6C m = Puppet_markMatrixByName(self, Name(D_006FDE80));
        self->v2F0 = SetW((v4si)m.r[3], 2.0f);
        if (self->flags & 0x800000)
            self->v2E0 = (v4sf)MakeVec4(0, 10.0f, 0, 0);
        else
            self->v2E0 = Normalized(__builtin_mips5900_vadd(15, self->v220, (v4sf)MakeVec4(0, 10.0f, 0, 0), self->v220));
        self->flags |= 0x400;
        return;
    }
    if (self->timer >= game_pictureTime * 4.0f && self->timer < game_pictureTime * 5.0f)
        sound_playAt(Name(D_006FDEA0), self->pos, 64, 64, 0, 0, 0, 1.0f);
    if (self->timer > game_pictureTime * 5.0f) {
        f32 k = 1.0f;
        f32 s = self->speed;
        if (k <= s)
            self->f720 = 0;
        if (s <= 0) {
            if (self->f720 < game_pictureTime * 20.0f) {
                self->timer = 0;
                self->next = MGSPlayerBody_stateThrowGrenade;
                self->flags |= 0x10;
                sound_playAt(Name(D_006FDEB8), self->pos, 64, 64, 0, 0, 0, k);
            } else {
                self->timer = 0;
                self->next = MGSPlayerBody_stateStandOrRun;
                self->flags |= 0x10;
            }
            return;
        }
        self->timer -= game_pictureTime;
        self->landed = true;
    }
    self->f720 += game_pictureTime;
    self->timer += game_pictureTime;
}
