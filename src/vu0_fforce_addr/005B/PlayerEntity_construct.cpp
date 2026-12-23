#include "game/entity/PlayerEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic; -fforce-addr folds the member
   addresses into offsets from the player. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the identity row and the up direction. */
register Vec unit asm("vf0");

inline void *operator new(unsigned, void *p) { return p; }

struct Item;

struct Actor {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
};

struct Wall {
    u128 point;
    s32 pad10[7];
    bool hit;
};

struct Motion {
    s32 word0;
    s32 word4[2];
    s32 wordC[13];
    Actor *actor;
};

extern "C" {
extern void *PlayerEntity_vtable[], *D_006B3950[], *D_006B3960[], *D_006B3970[];
extern const char D_00712348[];
void Entity_construct_base(PlayerEntity *, const char *, s32, const simd::Octaword *, s32) throw();
void func_00221650(PlayerEntity *);
s32 func_00236878(void);
void func_0029023C(Wall *, Vec, Vec, s32, s32, s32);
Item *func_00321658(Motion *);
Item *func_0020B8F0(Item *);
Item *func_003216BC(void);
Item *func_0020BC3C(Item *, s32, f32);
s32 **AreaCameraEntity_create(void);
void func_0033F160(Motion *, Actor *);
void func_00350820(void);
Motion *func_003508DC(PlayerEntity *, s32, s32, u128, u128);
void func_0038168C(void *) throw();
void func_003825E8(void *) throw();
void func_00441F40(PlayerMatrix *) throw();
u128 func_0044BD3C(f32, f32, f32, f32) throw();
}

inline PlayerMatrix::PlayerMatrix()
{
    func_00441F40(this);
}

/* matching device: always_inline keeps the three resets in line, past the default inlining limit. */
__attribute__((always_inline)) static inline PlayerMatrix Identity()
{
    PlayerMatrix m;
    Pair zero = (Pair)(__int128_t)0;
    Pair w = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 y = (u128)__builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.w = (u128)w;
    m.y = y;
    m.x = x;
    m.z = z;
    return PlayerMatrix(m);
}

inline void PlayerTrack::clear()
{
    time = 0.0f;
    curve = 0;
    f32 zero = time;
    u128 origin = func_0044BD3C(zero, zero, zero, 1.0f);
    end = origin;
    start = origin;
    value = origin;
    matrix = Identity();
}

inline PlayerTrack::PlayerTrack()
{
    clear();
}

inline PlayerBar::PlayerBar()
{
    track.clear();
    pending = false;
    active = false;
    delay = 0.0f;
    speed = 0.0f;
}

inline PlayerZone::PlayerZone() : matrix(Identity())
{
    u128 origin = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    to = origin;
    from = origin;
    active = false;
}

inline PlayerItemCatcher::PlayerItemCatcher(PlayerEntity *player)
{
    owner = player;
    methods = D_006B3960;
}

inline PlayerForce::PlayerForce(PlayerEntity *player)
{
    methods = D_006B3950;
    owner = player;
}

inline PlayerHanger::PlayerHanger()
{
    func_0038168C(this);
    methods = D_006B3970;
    func_003825E8(rope);
}

inline void PlayerDashBall::clear()
{
    first = 0;
    count = 0;
    for (u32 i = 0; i < 32; i++)
        entries[i] = 0;
}

static inline Vec WithY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec Up()
{
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
}

extern "C" void PlayerEntity_construct(PlayerEntity *self, const simd::Octaword *name, s32 kind, s32 variant, u128 at, u128 facing)
{
    Entity_construct_base(self, D_00712348, sizeof(PlayerEntity), name, ENTITY_PLAYER);
    *(void ***)self = PlayerEntity_vtable;
    new (&self->itemCatcher) PlayerItemCatcher(self);
    new (&self->bar) PlayerBar;
    new (&self->zone) PlayerZone;
    new (&self->force) PlayerForce(self);
    new (&self->hanger) PlayerHanger;
    self->dashBall.clear();
    self->heroSwitch = 0;
    func_00221650(self);
    func_00350820();
    if (func_00236878()) {
        Vec rise = __builtin_mips5900_vmulf(15, Up(), 15.0f, rise);
        Wall result;
        Vec from, to;
        Vec start = (Vec)at;
        to = __builtin_mips5900_vsub(15, start, rise, to);
        from = __builtin_mips5900_vadd(15, start, rise, from);
        func_0029023C(&result, from, to, 0, 0, 0);
        if (result.hit)
            at = result.point;
    }

    Motion *motion = func_003508DC(self, kind, variant, at, facing);
    self->motion = motion;
    self->player = motion->word4;
    self->mainPlayer = motion->wordC;
    self->position = WithY((Vec)motion->actor->position, motion->actor->height);
    func_0020B8F0(func_00321658(motion));
    func_0020BC3C(func_003216BC(), 0, 0.0f);
    AreaCameraEntity_create();
    func_0033F160((Motion *)self->motion, ((Motion *)self->motion)->actor);
}
