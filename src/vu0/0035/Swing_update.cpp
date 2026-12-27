/* Updates a walking actor: tracks its turns, picks the next state and starts the dust effects. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "motion_time.h"

/* Layouts inferred from the accesses in this function. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
struct Random;
/* The two fields are cleared as integers and read as floats. */
union Number { s32 i; f32 f; };
struct Motion { u8 pad[0xD8]; Number time; u8 padDC[4]; Number speed; };
struct PlayedMotion { u8 pad[0x30]; f32 time; };
struct Node { u8 pad[0x148]; PlayedMotion *motion; };
struct Handle { u8 pad[8]; Node *node; };
struct Actor {
    s32 pad0;
    void *kind;
    u8 pad8[0xD8];
    s128 front;
    f32 padF0, padF4;
    u8 padF8[8];
    f32 angle, angleFrom, angleTo;
    u8 pad10C[0x1F4];
    s128 floor, normal;
    u8 pad320[0xFC];
    Motion *motion;
    u8 pad420[0x6C];
    s32 flags;
    u8 pad490[0x230];
    s128 foot;
};
struct Walk {
    Actor *actor;
    s32 state;
    u8 pad8[8];
    s128 eye;
    u8 pad20[0x50];
    bool seen;
    bool done;
    u8 pad72[2];
    s32 target;
    u8 flags;
    u8 phase;
    u8 pad7A[6];
    s128 goal, heading, last;
    u8 padB0[8];
    f32 attackRange, time, turn;
    s32 delay, wait, turned, still;
    f32 slope;
    s32 count, tries;
    u8 padE0[12];
    f32 seeRange, walkRange, walkEnd;
    s32 patience;
    f32 dustRange;
    bool dusty;
    u8 pad101[3];
    f32 delayLow, delayHigh;

    bool mustStop(Actor *actor);
    s32 getFlags() const { return flags; }

    void finish()
    {
        count++;
        wait = delay;
        done = true;
        phase = 0;
        dusty = false;
        state = 0;
    }
};
struct Request { s32 target; f32 speed; s32 kind; };
struct Hit { s128 point, normal; u8 pad20[8]; s32 surface; bool found; };
struct Delay { f32 low, high; };

extern "C" {
extern f32 game_pictureRate, game_pictureTime;
extern Random gameRandom;
extern void *D_00697CF8;
f32 PlayerBody_getRightLength(Actor *);
f32 PlayerBody_getMotionFrame(Actor *);
/* matching device: the caller passes an argument that the definition does not take. */
s32 Costume_hasEnergy(void *);
s32 mayPutCostumeOn(Actor *);
/* matching device: the result is declared as s32; the definition returns a pointer. */
s32 Dress_create(Actor *);
void Trail_startAtFrame(s128 *, f32);
s128 PlayerBody_getRightDirection(Actor *);
Handle *PlayerBody_getMotion(Actor *);
s32 PlayerBody_hasInput(Actor *, s32);
s32 PlayerBody_isMotionOver(Actor *);
s32 Random_int(Random *, s32, s32);
f32 Random_float(Random *, f32, f32);
void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);
void *getWallAttribute(s32);
void playerEffects_playSurfaceHit(s128, s128, void *, u8, u8);
void FrameRange_construct(Delay *, f32, f32);
void *_Znwj(u32);
void SwingHit_construct(void *, Actor *, Walk *, Delay *);
void HitList_add(void *, void *);
s32 PlayerBody_isInAir(Actor *);
/* matching device: the last argument is declared as s32, without a second mask; the definition takes u8. */
s32 playerState_createResting(Actor *, s32, s32);
/* matching device: the result is declared as s32; the definition returns a pointer. */
s32 playerState_createFromInput(Actor *, Request *);
void PlayerBody_startSlide(Actor *, f32);
void PlayerBody_turnToRight(Actor *, f32);
s32 Swing_update(Walk *self);
}

/* matching device: use VU0 and the unit W component of vf0. */
register Vec unit asm("vf0");

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: read the low word of the lanes as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(Vec v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }
static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX(d);
}
static inline Vec cross(Vec a, Vec b)
{
    /* matching device: the product is formed in vf2. */
    register Vec r asm("vf2") = a;
    asm("vopmula.xyz ACC,%0,%1\n\tvopmsub.xyz %0,%1,%0" : "+j"(r) : "j"(b));
    return r;
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: the byte in a struct is not widened, which keeps the branch around its store. */
struct Flag { u8 value; };
inline bool Walk::mustStop(Actor *actor)
{
    Flag stop = { false };
    if (turn != 0 || dot((Vec)PlayerBody_getRightDirection(actor), (Vec)actor->front) < 0) {
        if (++tries > 5)
            stop.value = true;
    }
    return stop.value;
}

s32 Swing_update(Walk *self)
{
    Actor *actor = self->actor;
    bool moving = true;
    self->time += game_pictureTime;
    if (!(PlayerBody_getRightLength(actor) >= 0.9f))
        moving = false;
    s32 phase = self->phase;
    /* matching device: test the low byte of the phase again. */
    asm("" : "+r"(phase));
    if (phase == 0 && moving)
        self->phase = 1;
    else if ((u8)phase == 1 && !moving)
        self->phase = 2;
    f32 distance = PlayerBody_getMotionFrame(actor);
    if (Costume_hasEnergy(actor->kind) && mayPutCostumeOn(actor))
        return Dress_create(actor);
    Trail_startAtFrame(&self->eye, distance);
    if (self->seeRange >= 0 && self->seeRange < distance && moving && self->phase == 2) {
        self->heading = PlayerBody_getRightDirection(actor);
        self->seen = true;
    }
    bool turned = false;
    if (moving) {
        s128 now = PlayerBody_getRightDirection(actor);
        /* matching device: keep the two directions in vf2 and vf3. */
        register Vec facing asm("vf2") = (Vec)now;
        register Vec before asm("vf3");
        before = *(Vec *)&self->last;
        if (dot(facing, before) < 0.99939102f)
            turned = true;
        if (self->flags & 2) {
            before = *(Vec *)&actor->front;
            if (dot(facing, before) < 0.642788f)
                turned = true;
        }
        if (turned) {
            self->still = 0;
            self->turned++;
            if (self->turned >= (s32)(game_pictureRate * 0.116667f))
                self->turn = getY(cross((Vec)now, before));
        }
    }
    if (!turned) {
        self->turned = 0;
        self->turn = 0;
        self->still++;
    }
    if (self->walkRange >= 0 && self->state == 0 && moving && !self->seen && self->patience > 0
        && self->walkEnd - 0.1f <= distance && self->count == 0) {
        self->still = 0;
        self->state = 1;
    }
    if (self->state == 1 && self->walkRange < distance)
        PlayerBody_getMotion(actor)->node->motion->time = motionTime(self->walkRange);
    if (self->state == 1 || self->state == 2) {
        if (moving) {
            if (self->phase == 2) {
                self->state = 2;
            } else {
                if (self->mustStop(actor)) {
                    s128 facing = PlayerBody_getRightDirection(actor);
                    self->heading = facing;
                    self->finish();
                    self->goal = facing;
                    return 0;
                }
                PlayerBody_turnToRight(actor, 1.0471973f);
            }
        } else {
            f32 angle = actor->angle;
            actor->angleTo = angle;
            actor->angleFrom = angle;
            actor->padF4 = 0;
            actor->padF0 = 0;
            if (self->still >= self->patience && self->state != 2)
                self->state = 2;
        }
    }
    if (self->state != 1) {
        if (self->attackRange >= 0 && self->attackRange <= distance) {
            if (self->seen && PlayerBody_hasInput(actor, 4)) {
                self->finish();
            } else {
                Request request;
                request.target = self->target;
                request.speed = -1.0f;
                request.kind = 9;
                s32 result = playerState_createFromInput(actor, &request);
                if (result) {
                    Motion *motion = actor->motion;
                    motion->speed.i = 0;
                    motion->time.i = 0;
                    PlayerBody_startSlide(actor, motion->speed.f * -78.0f);
                    return result;
                }
            }
        }
        if (PlayerBody_isMotionOver(actor)) {
            if (self->seen)
                self->finish();
            else
                return playerState_createResting(actor, 14, self->getFlags() & 1);
        }
    }
    if (self->dustRange >= 0 && self->dustRange <= distance && !self->dusty) {
        s32 number = Random_int(&gameRandom, 1, 3);
        Vec from = (Vec)actor->foot;
        Vec direction = normalize(sub((Vec)self->eye, from));
        f32 far = 15.0f;
        for (s32 i = 0; i < number; i++) {
            far += Random_float(&gameRandom, -3.0f, -7.0f);
            Vec point = add(from, scaled(direction, far));
            Hit hit;
            LineHit_construct(&hit, add(point, (Vec)pack(0, 1.0f, 0, 0)), add(point, (Vec)pack(0, -4.0f, 0, 0)), 0, 0, 0);
            if (hit.found) {
                s128 at = hit.point;
                s128 up = hit.normal;
                bool first = !self->dusty;
                playerEffects_playSurfaceHit(at, up, getWallAttribute(hit.surface), 1, first);
                self->dusty = true;
            }
        }
    }
    if (self->delayLow >= 0 && self->wait > 0) {
        Delay delay;
        FrameRange_construct(&delay, self->delayLow, self->delayHigh);
        void *task = _Znwj(0x70);
        SwingHit_construct(task, actor, self, &delay);
        HitList_add(D_00697CF8, task);
    }
    if (!PlayerBody_isInAir(actor)) {
        if (getY((Vec)actor->floor) < getY((Vec)actor->normal)) {
            self->slope += game_pictureTime;
            if (self->slope >= 0.1f)
                actor->flags &= ~0x80;
        } else {
            self->slope = 0;
        }
    }
    self->last = PlayerBody_getRightDirection(actor);
    return 0;
}
