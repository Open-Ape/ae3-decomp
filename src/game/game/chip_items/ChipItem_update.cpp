/*
 * Four functions of src/game/game/chip_items.cpp.
 *
 * matching device: ChipItem_throw matches only without the register variable `unit` of vector_math.h, and the other two only with other options: ChipItem_update with
 * -fforce-addr. -fno-optimize-sibling-calls keeps the last call of ChipItem_enterShape from becoming a jump.
 */
#include "game/game/chip_items.h"
#include "game/entity/parts.h"
#include "m2c_ee_packed.h"

typedef simd::Floats Vec;

struct ShineKey;
struct View;

static const f32 DROPPED_SECONDS = 7.0f;
static const f32 COMBO_SECONDS = 2.0f;

extern "C" {
extern u8 gameRandom[];             /* the random numbers */
extern f32 game_pictureTime;              /* seconds per frame */
extern f32 D_0070C5B8;              /* the radius of the genie when it is full */
extern View *D_0064943C;            /* the camera */
extern u8 chipTimeRuns;
extern ShineKey chipShine[];

s32 Random_int(void *random, s32 low, s32 high);     /* low to high - 1 */
f32 Random_float(void *random, f32 low, f32 high);
s128 randomDirectionInSpace();               /* a random direction, 1 long */
s32 ZoneTracker_update(void *cellSearch, u128 position);     /* the part of the area in which the position is */
void Scene_deleteModel(void *group, ItemModel *model);      /* removes a model */
void boss_ColorFlash_start(ModelShine *, const ShineKey *keys, f32, f32);   /* begins */
void boss_ColorFlash_update(ModelShine *);   /* one frame on */
void collision_addSphere(s32, u128 position, f32 radius, Entity *object, s32 shape);
bool shadow_getPlaceBelow(u128 position, void *place, f32 *opacity, f32 depth);    /* where a shadow falls */
s32 SceneCamera_isVisible(View *, u128 sphere, f32 *distance);  /* is it in the picture? */

void ChipItem_begin(ChipItem *self, const simd::Octaword *takenKey, u128 position, s32 kind);
void ChipItem_throw(ChipItem *self, s32 how, s128 position, s128 direction, s32 kind, s32 dropper, f32 untouchable);
void ChipItem_makeModel(ChipItem *self, u32 kind);
void ChipItem_enterShape(ChipItem *self, Entity *manager, s32 number);
s32 ChipItem_update(ChipItem *self);
void ChipItem_updateShaking(ChipItem *self, GeniePart *genie);
void ChipItem_upgrade(ChipItem *self);
void ChipItem_fly(ChipItem *self);
}

static inline bool isChip(s32 kind) { return (u32)kind < CHIP_100; }
static inline bool isEnergy(s32 kind) { return (u32)(kind - CHIP_ENERGY) < 2; }

static inline s128 scaled(s128 v, f32 s) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, s, (Vec)v); }

static inline f32 getY(s128 v)
{
    s128 rotated = m2c_ee_prot3w(v);
    f32 y;
    /* matching device: take the low word of a vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

static inline f32 absolute(f32 x)
{
    f32 r;
    /* matching device: abs.s as an asm, which shortens the path of the scheduler to what follows. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* The vector without its y part. */
static inline s128 horizontal(s128 v)
{
    s128 xy;
    /* matching device: replaces y and keeps x, z and w. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

void ChipItem_throw(ChipItem *self, s32 how, s128 position, s128 direction, s32 kind, s32 dropper, f32 untouchable)
{
    simd::Octaword noKey;
    noKey.lo = 0;
    noKey.hi = 0;
    ChipItem_begin(self, &noKey, position, kind);
    self->timeLeft = DROPPED_SECONDS;
    self->unknown_12A = false;
    self->dropped = true;
    self->dropper = dropper;
    self->flies = true;
    self->untouchable = untouchable;

    switch (how) {
    case DROP_STRAIGHT:
        self->velocity = (Vec)direction;
        break;
    case DROP_AROUND:
    default: {
        s128 random = randomDirectionInSpace();
        f32 half = 0.5f;
        /* The bounds are set here so that their loads come before the load of 1.5. */
        f32 low = 0.3f, high = 0.7f;
        s128 spread = scaled(random, half);
        *(s128 *)&self->velocity = random;
        f32 y = absolute(getY(random));
        /* matching device: keep the random vector in use until the product is ready, so the
         * scaled vector gets its own register. */
        asm("" : "+r"(random) : "r"(spread));
        y *= 1.5f;
        asm("" : "+f"(y) : "r"(random));
        /* matching device: add.s as an asm; the C addition moves the load of 0.5 behind prot3w. */
        asm("add.s %0,%0,%1" : "+f"(y) : "f"(half));
        s128 xy;
        /* matching device: insert the Y lane; the extra operand keeps this before the upper copy. */
        asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(spread), "j"(half));
        *(s128 *)&self->velocity = m2c_ee_pcpyld(m2c_ee_pcpyud(spread, spread), xy);
        s128 push = horizontal(direction);
        /* matching device: finish the horizontal vector before the call. */
        asm("" : "+r"(push) : "m"(*(Vec *)&self->velocity));
        Vec offset = (Vec)scaled(push, Random_float(gameRandom, low, high));
        Vec velocity = self->velocity;
        self->velocity = __builtin_mips5900_vadd(15, velocity, offset, velocity);
        break;
    }
    }
    self->up = (Vec)randomDirectionInSpace();
    self->turn = Random_float(gameRandom, 0.0f, 1.0f);
    self->turnSpeed = Random_float(gameRandom, 5.0f, 15.0f);
    if (!Random_int(gameRandom, 0, 2))
        self->turnSpeed = -self->turnSpeed;
}

static inline s128 makeOffset(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: as makeVector, with the first half first. */
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* From now on until the end of the frame somebody can touch it. */
void ChipItem_enterShape(ChipItem *self, Entity *manager, s32 number)
{
    Vec center;
    f32 zero = 0.0f;
    f32 untouchable = self->untouchable;
    if (self->life > 0)
        return;
    if (self->vanishFrames > 0)
        return;
    if (untouchable > zero)
        return;
    center = __builtin_mips5900_vadd(15, self->position, (Vec)makeOffset(zero, 2.0f, zero, zero), center);
    collision_addSphere(1, (u128)center, self->radius, manager, number);
}

static inline f32 withoutWhole(f32 x)
{
    f32 whole;
    /* matching device: truncate in the FPU without a general register transfer. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(x));
    /* matching device: keep the value in f1 through the subtraction. */
    register f32 r asm("$f1") = x;
    asm("sub.s %0,%0,%1" : "+f"(r) : "f"(whole));
    return r;
}

static inline s128 stretch(f32 x, f32 y)
{
    return m2c_ee_vec4_bits(x, y, 1.0f, 0.0f);
}

static inline s128 sphereAround(s128 center)
{
    /* matching device: put the radius into the high word. */
    s128 pair = m2c_ee_ppacw_bits(10.0f, center);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), center);
}

/* One frame. 0: it is over. */
s32 ChipItem_update(ChipItem *self)
{
    if (--self->delay > 0)
        return 1;

    f32 seconds = game_pictureTime;
    --self->life;
    self->untouchable -= seconds;
    if (self->untouchable < 0.0f)
        self->untouchable = 0.0f;
    f32 turn = self->turn + (self->turnSpeed + self->extraTurnSpeed) * seconds;
    self->turn = withoutWhole(turn);

    if (self->vanishFrames > 0) {
        if (--self->vanishFrames == 0)
            return 0;
        self->position = __builtin_mips5900_vadd(15, self->position, self->velocity, self->position);
        return 1;
    }

    self->cell = ZoneTracker_update(self->cellSearch, self->position);
    if (self->dropped && chipTimeRuns) {
        self->timeLeft -= seconds;
        if (self->timeLeft < 0.0f)
            return 0;
    }
    if (self->kind != self->firstKind && chipTimeRuns) {
        self->comboTime -= seconds;
        if (self->comboTime < 0.0f) {
            if (self->model)
                Scene_deleteModel(self->group, self->model);
            self->kind = self->firstKind;
            ChipItem_makeModel(self, self->kind);
        }
    }
    if (self->animates) {
        if (isChip(self->kind)) {
            s128 frames[8];
            frames[0] = stretch(1.0f, 1.0f);
            frames[1] = stretch(0.6f, 1.5f);
            frames[2] = stretch(0.2f, 2.0f);
            frames[3] = stretch(0.8f, 1.5f);
            frames[4] = stretch(1.6f, 1.0f);
            frames[5] = stretch(2.0f, 0.6f);
            frames[6] = stretch(1.5f, 0.8f);
            frames[7] = stretch(1.0f, 1.0f);
            self->scale = (u128)frames[self->animationFrame++];
            if (self->animationFrame >= 8)
                self->animates = false;
        }
        if (isEnergy(self->kind)) {
            if (self->animationTime == 0.0f)
                self->extraTurnSpeed = 0.0f;
            else if (self->animationTime < 0.1f)
                self->extraTurnSpeed += seconds * 40.0f;
            if (self->animationTime >= 0.5f) {
                self->extraTurnSpeed -= seconds * 8.0f;
                if (self->extraTurnSpeed <= 0.0f) {
                    self->extraTurnSpeed = 0.0f;
                    self->animates = false;
                }
            }
            self->animationTime += seconds;
        }
    }
    ++self->ticks;
    s32 mask = self->dropped ? 63 : 127;
    if (!(self->ticks & mask))
        boss_ColorFlash_start(&self->shine, chipShine, 1.0f, 1.0f);
    boss_ColorFlash_update(&self->shine);
    if (!self->cell) {
        self->visible = false;
        return 1;
    }

    f32 distance;
    s32 inPicture = SceneCamera_isVisible(D_0064943C, sphereAround((s128)(Vec &)self->position), &distance);
    self->visible = true;
    if (!inPicture || distance >= 500.0f)
        self->visible = false;
    else if (distance >= 400.0f) {
        self->visible = true;
        self->shade = 1.0f - (distance - 400.0f) * 0.01f;
    } else {
        self->visible = true;
        self->shade = 1.0f;
    }
    if (self->dropped && self->flies)
        ChipItem_fly(self);
    if (!self->flies && !self->shadowSearched) {
        self->hasShadowPlace = shadow_getPlaceBelow(self->position, self->shadowPlace, &self->shadowOpacity, 30.0f);
        self->shadowSearched = true;
    }
    return 1;
}

/* An item near the genie jumps while the genie shakes the ground, and becomes a better one. */
void ChipItem_updateShaking(ChipItem *self, GeniePart *genie)
{
    if (genie) {
        f32 radius = genie->radius;
        if (radius > 0.0f) {
            if (self->shaking == SHAKING_NONE && (u8)genie->contains(self->position))
                self->shaking = SHAKING_JUMPS;
            if (self->shaking == SHAKING_JUMPS) {
                f32 seconds = game_pictureTime;
                self->timeLeft = DROPPED_SECONDS;
                self->comboTime = COMBO_SECONDS;
                if (self->jump == 0.0f) {
                    self->jumpSpeed = Random_float(gameRandom, 50.0f, 100.0f);
                    self->gravity = 980.0f;
                }
                self->jump += self->jumpSpeed * seconds;
                self->jumpSpeed -= self->gravity * seconds;
                if (self->jump <= 0.0f)
                    self->jump = 0.0f;
                if (radius == D_0070C5B8) {
                    ChipItem_upgrade(self);
                    self->shaking = SHAKING_DONE;
                }
            }
        } else {
            if (self->shaking == SHAKING_JUMPS)
                ChipItem_upgrade(self);
            self->shaking = SHAKING_NONE;
        }
    } else {
        self->shaking = SHAKING_NONE;
        self->jump = 0.0f;
        self->jumpSpeed = 0.0f;
        self->gravity = 0.0f;
    }
}
