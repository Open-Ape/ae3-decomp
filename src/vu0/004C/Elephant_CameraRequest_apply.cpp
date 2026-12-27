/* Finds the first marked object ahead of the camera, runs the hold timer and passes the chosen settings on. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct Name {
    u128 lo, hi;
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
};

struct Entry { Entity *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };

/* The two waits and the lens values are inferred from the timer and from the copies. */
struct Settings {
    u8 pad00[0x30];
    f32 nearZ, farZ, idle, held, width, height, angle, x, y;
};
struct Watcher {
    u8 pad00[0xC];
    Settings *settings;
    f32 timer, wait;
};
struct Lens {
    f32 angle, x, y, wait, width, height;
    u32 flags;
    f32 nearZ, farZ;

    void setCenter(f32 cx, f32 cy) { x = cx; y = cy; }
    void setSize(f32 w, f32 h) { width = w; height = h; }
};
struct Owner { u8 pad00[0x204]; Lens lens; };

extern "C" {
extern f32 game_pictureTime;
extern const s128 D_006D56D0; /* "enemy" */
extern const Name D_006D63F0;
s128 cameras_getEye();
s128 cameras_getTarget();
/* matching device: this caller passes two whole vectors and a float radius; the definition is written with integers. */
void FoundObjects_constructInCapsule(List *, s128, s128, f32, void *, s32);
void EntityHitList_destruct(List *);
}

static inline f32 getY(s128 v)
{
    f32 f;
    /* matching device: read the rotated lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(m2c_ee_prot3w(v)));
    return f;
}

/* Puts the first point at the height of the second. */
static inline s128 levelWith(s128 v, s128 other)
{
    s128 hi = m2c_ee_pcpyud(v, v);
    /* matching device: interleave the new height without a memory round trip. */
    asm("pextlw %0,%1,%2" : "=r"(v) : "r"(getY(other)), "r"(v), "r"(hi));
    return m2c_ee_pcpyld(hi, v);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

extern "C" void Elephant_CameraRequest_apply(Watcher *self, Owner *owner)
{
    Lens *lens = &owner->lens;
    s128 target = cameras_getEye();
    s128 eye = cameras_getTarget();
    s128 level = levelWith(target, eye);
    Vec from = (Vec)eye;
    Vec dir = normalized(__builtin_mips5900_vsub(15, (Vec)level, from, from));
    f32 reach = 15.0f;
    dir = __builtin_mips5900_vmulf(15, dir, reach, dir);
    List hits;
    FoundObjects_constructInCapsule(&hits, level, (s128)__builtin_mips5900_vadd(15, from, dir, from), reach, 0, 4);
    for (s32 i = 0; i < hits.count;) {
        Entity *hit = hits.items[i++].target;
        EnemyPart *enemy = (EnemyPart *)hit->query(D_006D56D0);
        Name key;
        if (enemy && *(const Name *)enemy->type() == (key = D_006D63F0)) {
            self->timer = 1.0f;
            break;
        }
    }
    self->timer -= game_pictureTime;
    if (self->timer < 0.0f)
        self->timer = 0.0f;
    f32 &wait = self->wait;
    wait = self->timer != 0.0f ? self->settings->held : self->settings->idle;
    lens->flags &= ~0x10;
    lens->nearZ = self->settings->nearZ;
    lens->farZ = self->settings->farZ;
    lens->angle = self->settings->angle;
    lens->wait = self->wait;
    lens->setCenter(self->settings->x, self->settings->y);
    lens->setSize(self->settings->width, self->settings->height);
    EntityHitList_destruct(&hits);
}
