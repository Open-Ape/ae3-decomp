#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
#include "random_range.h"

void screenGhost_start(f32, f32);
void screenGhost_setRandomScale(f32, f32);
void cameraPunch_start(f32, f32, f32);
void cameras_shake(f32, f32, f32, f32);
s32 PlayerBody_isInAir(void *);
s32 PlayerEffects_getCameraZoom();
s32 stage_isZeroA();
s32 catching_countMonkeysLeft(void);
void playerParry_advanceCounters(void);
void CatchTarget_strike(void *, s32);
s32 catching_rollSpecialEscape(f32);
M2C_UNK CatchAction_shiftCamera();
f32 catching_angleOfZX(f32, f32);
int player_getCostume(void);
void playerParry_setInterval(s32);
s32 playerParry_getInterval(void);
s32 PlayerState_updateAll();
extern f32 game_pictureRate;
extern f32 game_pictureTime;
extern s32 D_00697224;
typedef struct { s32 a, b; } Pair;
extern Pair D_00712BC8;
extern M2C_UNK easeLinear;

/* matching device: move a packed float lane without numeric conversion. */
static inline f32 low(s128 v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* matching device: use the EE scalar minimum. */
static inline f32 minf(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* matching device: keep the truncated quotient in the FPU. */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

/* Prepares the current target and camera for a strike, rolling for a special escape if the target and game mode allow
 * it. */
s32 CatchAction_stepBeginStrike(void *self)
{
    s32 mode;
    M2C_UNK *entry;
    f32 duration;
    f32 angle;
    f32 negative;
    f32 positive;
    f32 wrapped;
    f32 zero;
    f32 x, z;
    s128 v;
    f32 *heading;
    s32 belowTwo;
    s32 belowFour;
    void *list;
    void *motion;
    void *state;
    void *owner;

    state = self;
    owner = M2C_FIELD(self, void **, 0x20);
    M2C_FIELD(owner, s32 *, 0x48C) = (s32) (M2C_FIELD(owner, s32 *, 0x48C) | 0x100);
    CatchAction_shiftCamera(self);
    list = M2C_FIELD(owner, void **, 0x40C);
    entry = *(M2C_UNK **)((M2C_FIELD(list, s32 *, 0x1C) * 4) + M2C_FIELD(list, s32 *, 4));
    M2C_FIELD(entry, s32 *, 0x7C) = M2C_FIELD(state, s32 *, 0x180);
    CatchTarget_strike(entry, 0);
    if ((M2C_FIELD(M2C_FIELD(entry, void **, 0), s32 (**)(M2C_UNK *), 0x14)(entry) & 0xFF) &&
        !(M2C_FIELD(owner, s32 *, 0x470) & 0x200) && (stage_isZeroA() == 0) && (player_getCostume() == 0)) {
        belowTwo = catching_countMonkeysLeft() < 2;
        belowFour = catching_countMonkeysLeft() < 4;
        s32 status = playerParry_getInterval();
        /* matching device: compare the boolean result as a signed word. */
        __asm__("" : "+r"(status));
        if (((status <= 0) || (belowTwo != 0)) &&
            (catching_rollSpecialEscape(M2C_FIELD(M2C_FIELD(entry, void **, 0), f32 (**)(M2C_UNK *), 0x18)(entry)) != 0)) {
            M2C_FIELD(state, s32 *, 0x180) = 3;
            M2C_FIELD(entry, s32 *, 0x7C) = 3;
            playerParry_setInterval(6);
        }
        playerParry_advanceCounters();
        if (belowFour != 0) {
            s32 next = D_00697224 + 1;
            s32 result = next % 4;
            D_00697224 = result;
        }
    } else {
        D_00697224 = 0;
    }
    zero = 0.0f;
    motion = (void *)PlayerEffects_getCameraZoom(owner + 0x3D0);
    M2C_FIELD(motion, f32 *, 0xC) = zero;
    M2C_FIELD(motion, f32 *, 0x14) = zero;
    M2C_FIELD(motion, f32 *, 0x10) = zero;
    M2C_FIELD(motion, f32 *, 4) = zero;
    M2C_FIELD(motion, f32 *, 0) = zero;
    duration = randomRange(0.35f, 0.55f);
    f32 scale = game_pictureTime * 20.0f;
    /* matching device: the initial clear precedes the clamped store. */
    M2C_FIELD(state, volatile f32 *, 0x128) = zero;
    M2C_FIELD(state, f32 *, 0x134) = zero;
    M2C_FIELD(state, f32 *, 0x138) = zero;
    M2C_FIELD(state, f32 *, 0x12C) = scale;
    M2C_FIELD(state, f32 *, 0x128) = minf(zero, scale);
    M2C_FIELD(state, M2C_UNK **, 0x130) = &easeLinear;
    M2C_FIELD(state, f32 *, 0x13C) = duration;
    M2C_FIELD(state, f32 *, 0x58) = (f32) ((Random_int(&gameRandom, 0, 2) * 2) - 1);
    M2C_FIELD(state, f32 *, 0x60) = randomRange(35.0f, 80.0f);
    M2C_FIELD(state, f32 *, 0x64) = randomRange(1.0f, 20.0f);
    heading = (f32 *)(state + 0x54);
    v = M2C_FIELD(owner, s128 *, 0xE0);
    M2C_FIELD(state, s32 *, 0x6C) = 0;
    f32 turn = randomRange(-1.0f, 1.0f);
    x = low(v);
    v = m2c_ee_pcpyud(v, 0);
    z = low(v);
    angle = turn * 1.745329f + catching_angleOfZX(-z, -x);
    if (angle < 0.0f) {
        negative = angle - 3.1415927f;
        wrapped = (negative - (Trunc(negative / 6.2831855f) * 6.2831855f)) + 3.1415927f;
    } else {
        positive = angle + 3.1415927f;
        wrapped = (positive - (Trunc(positive / 6.2831855f) * 6.2831855f)) - 3.1415927f;
    }
    *heading = wrapped;
    if (PlayerBody_isInAir(owner) == 0) {
        M2C_FIELD(state, f32 *, 0x5C) = randomRange(-0.5235987f, 0.5235987f);
        M2C_FIELD(state, f32 *, 0x54) = randomRange(-1.0471973f, 1.0471973f);
    } else {
        M2C_FIELD(state, f32 *, 0x5C) = randomRange(-0.8726645f, 0.8726645f);
        M2C_FIELD(state, f32 *, 0x54) = randomRange(-0.5235987f, 0.5235987f);
    }
    if ((stage_isZeroA() == 0) &&
        ((mode = M2C_FIELD(state, s32 *, 0x180), (mode == 2)) ||
         (mode == 3))) {
        cameraPunch_start(1.5f, 5.0f, -5.0f);
        screenGhost_start(1.5f, 0.5f);
        cameras_shake(-0.4f, 3.0f, 3.0f, 0.0f);
        s32 updated = M2C_FIELD(state, s32 *, 0x180);
        if (updated == 2) {
            screenGhost_setRandomScale(1.025f, 1.03f);
            M2C_FIELD(owner, s32 *, 0x828) = updated;
            M2C_FIELD(owner, s32 *, 0x824) = updated;
            M2C_FIELD(owner, s32 *, 0x820) = (s32) (game_pictureRate * 0.6f);
        }
    }
    M2C_FIELD(M2C_FIELD(state, void **, 0), void (**)(void *), 0x1C)(state);
    s32 first = D_00712BC8.a;
    s32 second = D_00712BC8.b;
    M2C_FIELD(state, s32 *, 0x140) = first;
    M2C_FIELD(state, s32 *, 0x144) = second;
    return PlayerState_updateAll(state);
}
