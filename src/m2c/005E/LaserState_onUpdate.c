/* The two timers select the effect and its follow-up action. Field names are inferred. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/objects/LaserState.h"

typedef struct { s128 a, b; } Name;
typedef int v4si __attribute__((vector_size(16)));

void *_Znwj(u32);
void EffectHandle_setLayer(u16 *, s32, f32);
void *effects_playAlong(void *, s128 *, s128, s128, s128);
void screenDarkness_start(f32, f32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
void *EntityStateMachine_getStateName(void *, void **);
s32 isInsideSpan(f32, f32, f32);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
f32 luaParam_getNumber(const char *, f32);
Name luaParam_getName(const char *, const char *);
void luaParam_setNamespace(const char *);
void LaserState_fireStraight(void *);
void LaserState_fireAtPlayer(void *);
typedef struct Vec { u128 v; } Vec;
typedef struct Obj Obj;
Vec *HugeSpecterEntity_getLaserStart(Vec *, Obj *);
extern f32 game_pictureTime;
extern M2C_UNK HugeSpecter_IdleState_vtable;
extern char D_00718B08[], D_00718B28[], D_00718BB0[], D_00718BC0[];
extern char D_00718CB8[], D_00718CC8[], D_00718CE0[], D_00718CF8[];
extern char D_00718D08[], D_00718D20[];

/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define PackPair(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
/* matching device: pack the four word comparisons into the name equality flag. */
static inline s32 SameHalf(s128 a, s128 b)
{
    return sameName(a, b);
}

void LaserState_onUpdate(LaserState *self)
{
    u8 scratch[0xC0] __attribute__((aligned(16)));
    M2C_UNK **effect;
    f32 angle;
    f32 step;
    f32 value;
    f32 elapsed;
    f32 secondValue;
    f32 secondElapsed;
    s128 scale;
    s32 mode;
    s32 equal;
    void *actor;
    void *target;
    f32 *timer;
    void *updated;

    luaParam_setNamespace(D_00718B08);
    actor = self->actor;
    self->unknown_44 = (s32) (self->unknown_44 + 1);
    M2C_FIELD(actor, f32 *, 0x1F0) = (f32) (M2C_FIELD(actor, f32 *, 0x1F0) + (luaParam_getNumber(D_00718CB8, 0) * game_pictureTime));
    updated = self->actor;
    angle = M2C_FIELD(updated, f32 *, 0x1F0);
    if (angle > 6.2831855f) {
        M2C_FIELD(updated, f32 *, 0x1F0) = (f32) (angle - 6.2831855f);
    }
    Timer_advance((u8 *)self + 0x40, 1.0f);
    target = self->actor;
    M2C_FIELD(target, f32 *, 0x1A0) = luaParam_getNumber(D_00718CC8, 0);
    if (self->unknown_48 == 0) {
        timer = &self->unknown_4C;
        Timer_advance(timer, 1.0f);
        step = game_pictureTime;
        if (isInsideSpan(Timer_get(timer), 0.2f, step) != 0) {
            value = luaParam_getNumber(D_00718CE0, 0);
            screenDarkness_start(value, luaParam_getNumber(D_00718CF8, 0));
            *(Name *)(scratch + 0x30) = luaParam_getName(D_00718D08, D_00718BC0);
            /* matching device: keep constructor arguments in call order. */
            register const char *str asm("a1") = (const char *)(scratch + 0x30);
            /* matching device: leave the source move in the delay slot. */
            __asm__("" : "+r"(str));
            Octaword_fromText((Name *)(scratch + 0x10), str);
            HugeSpecterEntity_getLaserStart((Vec *)(scratch + 0x50), self->actor);
            s128 xyPair = PackPair(1.0f, 1.0f);
            s128 zwPair = PackPair(0.0f, 1.0f);
            scale = (s128)__builtin_mips5900_ppacw((v4si)zwPair, (v4si)xyPair);
            effects_playAlong(scratch, &M2C_FIELD(scratch, s128 *, 0x10), (s128)M2C_FIELD(scratch, Vec *, 0x50).v, scale, scale);
            EffectHandle_setLayer((u16 *)scratch, 1, 0.0f);
        }
        elapsed = Timer_get(timer);
        if ((luaParam_getNumber(D_00718CE0, 0) + 0.2f) < elapsed) {
            self->unknown_48 = 1U;
            self->frame = 0;
            self->count = 0;
            self->unknown_4C = 0.0f;
            self->clock = 0.0f;
        }
    } else {
        Timer_advance(&self->clock, 1.0f);
        self->frame = (s32) (self->frame + 1);
        luaParam_setNamespace(D_00718B08);
        secondValue = luaParam_getNumber(D_00718D20, 0);
        screenDarkness_start(secondValue, luaParam_getNumber(D_00718CF8, 0));
        mode = self->unknown_54;
        if (mode == 0) {
            LaserState_fireAtPlayer(self);
        } else if (mode == 1) {
            LaserState_fireStraight(self);
        }
        luaParam_setNamespace(D_00718B08);
        secondElapsed = self->clock;
        if (luaParam_getNumber(D_00718D20, 0) < secondElapsed) {
            self->unknown_4C = 0.0f;
            self->unknown_48 = 0U;
        }
    }
    EntityStateMachine_getStateName(&M2C_FIELD(scratch, s128 *, 0x30), M2C_FIELD(self->actor, void ***, 0x190));
    Octaword_fromText((Name *)(scratch + 0x10), D_00718BB0);
    equal = 0;
    if (SameHalf(M2C_FIELD(scratch, s128 *, 0x30), M2C_FIELD(scratch, s128 *, 0x10)) != 0) {
        equal = SameHalf(M2C_FIELD(scratch, s128 *, 0x40), M2C_FIELD(scratch, s128 *, 0x20)) != 0;
    }
    if (equal == 0) {
        effect = _Znwj(0x50);
        Octaword_fromText((Name *)(scratch + 0x30), D_00718B28);
        EntityState_construct_base(effect, (Name *)(scratch + 0x30));
        *effect = &HugeSpecter_IdleState_vtable;
        Timer_set((void *)effect + 0x40, 0);
        EntityState_changeTo(self, effect);
    }
}
