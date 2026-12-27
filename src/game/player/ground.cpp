/*
 * The player on the ground: the states "Stand", "Running" and "LieDown". The two with which a stage begins and ends, "Warpin" and
 * "Clear", belong to the same original file. The constructors of the states and PlayerRunning::makeSteps are in the folder ground,
 * because they match with other options only.
 *
 * All three ask playerState_createFromInput in each frame whether something else is wanted: a jump, a swing, lying down. Running
 * ends when the stick is let go, LieDown when L3 has not been held for 12 frames.
 */
#include "game/player/player.h"
#include "game/player/ground.h"
#include "game/player/jump.h"
#include "motion_time.h"
#include "random_range.h"

extern "C" {
void *_Znwj(u32 size);

f32 fastCos(f32 angle);
void cameras_shake(f32 strength, f32 speed, f32 seconds, f32);
void *playerCamera_findInterface();                                      /* the camera that is used now */
s32 PlayerBody_wantsToPush(PlayerBody *body);                        /* something to push stands in front of him */
PlayerState *PlayerPush_create(PlayerBody *body);               /* "Push" */
}

/* The camera that is used now (playerCamera_findInterface), as far as it is needed here. */
struct ViewCamera {
    virtual void virtual_00();
    virtual void setYaw(f32 angle);                         /* 0x04: radians */
    virtual void setPitch(f32 angle);                       /* 0x08 */
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void follow(s32 on);                            /* 0x14 */
    virtual void virtual_18();
    virtual void virtual_1C(s32 on);
};

/* An effect that was started: its number in the table of effects. */
struct EffectHandle {
    u16 index, serial;
};

struct EffectTimes {
    s32 duration, frame;        /* frames */
    const u128 *follows;        /* 0x08: the effect stays at this point */
};

struct EffectEntry {
    u8 pad00[4];
    s32 unknown_04;
    f32 speed;                  /* 0x08 */
};

extern "C" {
void Octaword_fromText(simd::Octaword *name, const char *text);
void *effects_playScaled(EffectHandle *handle, const simd::Octaword *name, u128 position, u128 size);
void effects_setPaused(s32);
void screenGhost_setRandomScale(f32, f32);
void screenGhost_setColor(s64 color);
s32 colorFlash_getWhiteKeys();
void boss_ColorFlash_start(void *color, s32, f32, f32);
void ModelNode_setMaterial(ModelNode *node, s32 layer);
void PlayerEffects_blowWind(PlayerEffects *effects, f32);
void *effects_playAlong(EffectHandle *handle, const simd::Octaword *name, u128 position, u128 size, Vec direction);
EffectTimes *EffectHandle_following(EffectHandle *handle);
EffectEntry *EffectHandle_playback(EffectHandle *handle);
f32 PlayerBody_getMotionLength(PlayerBody *body);
}

static const ShortName STAND = { "Stand" };
static const ShortName RUNNING = { "Running" };
static const ShortName LIE_DOWN = { "LieDown" };

static inline f32 atLeast(f32 a, f32 b)
{
    f32 r;
    /* matching device: the larger one in this order of the operands. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 atMost(f32 a, f32 b)
{
    f32 r;
    /* matching device: the smaller one, in the same way. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline Vec opposite(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, vecUnit, vecUnit, vecUnit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* The same as updatesOf for a whole number of frames that is only known when the game runs. */
static inline s32 roundedUpdatesOf(s32 frames)
{
    return (s32)(((f32)frames + 0.499999f) * game_pictureRate * 0.016666666f);
}

/* A costume, if its button was pressed and he may put one on; otherwise 0. */
static inline PlayerState *createDress(PlayerBody *body)
{
    PlayerState *next;
    if (mayPutCostumeOn(body))
        next = Dress_create(body);
    else
        next = 0;
    return next;
}

/*
 * The view of LieDown
 */

void PlayerLieDownCamera::apply(void *camera)
{
    CameraNumbers *numbers = (CameraNumbers *)camera;
    s32 action = body->action;
    if (action != ACTION_STAND) {
        bool moves = action != ACTION_LIE && action != ACTION_HIDE;
        f32 height = moves ? 10.0f : 12.0f;
        f32 distance = moves ? 12.0f : 15.0f;
        numbers->limits.distance = distance;
        numbers->limits.height = height;
        numbers->limits.heightSpeed = 0.1f;
        numbers->limits.distanceSpeed = 0.1f;
        numbers->limits.heightSpeed2 = 0.2f;
        numbers->limits.distanceSpeed2 = 0.2f;
        numbers->limits.unknown_20 = 0.5f;
        numbers->limits.unknown_1C = 40.0f;
    }
}

extern "C" PlayerLieDownCamera *PlayerLieDownCamera_create(PlayerBody *body)
{
    return new PlayerLieDownCamera(body);
}

/* The motion of standing: the one for the hand with the gadget if this costume has no other. On a rope he balances. */
extern "C" void PlayerBody_playStanding(PlayerBody *body, s32 blendFrames)
{
    MotionClip clip;
    const char *name = body->onRope ? "std_?_04" : "std_?_01";
    if (playerMotion_findWhole(&clip, PlayerBody_getMotionName(body, name, -1))) {
        MotionPlayer_queueMotion(PlayerBody_getMotion(body)->layers, clip, blendFrames, 1.0f);
    } else {
        name = !body->stepPhase ? "std_?_hand1" : "std_?_hand3";
        MotionClip hand = playerMotion_makeWhole(PlayerBody_getMotionName(body, name, -1));
        MotionPlayer_queueMotion(PlayerBody_getMotion(body)->layers, hand, blendFrames, 1.0f);
    }
    PlayerBody_getMotion(body);
}

inline PlayerStand::PlayerStand(PlayerBody *body, s32 blendFrames)
    : PlayerState(STAND, body), step(&PlayerStand::begin), blendFrames(blendFrames), idles(false)
{
}

inline PlayerRunning::PlayerRunning(PlayerBody *body, s32 blendFrames)
    : PlayerState(RUNNING, body), step(&PlayerRunning::begin), blendFrames(blendFrames), lastStepFrame(-1.0f), pushSpeed(0.0f),
      pushFrames(0)
{
}

inline PlayerLieDown::PlayerLieDown(PlayerBody *body, bool again)
    : PlayerState(LIE_DOWN, body), step(&PlayerLieDown::begin), again(again), blendFrames(4), noGadgetFrames(0), getUpFrames(0),
      camera(PlayerLieDownCamera_create(body))
{
}

extern "C" PlayerState *PlayerStand_create(PlayerBody *body, s32 blendFrames)
{
    return new PlayerStand(body, blendFrames);
}

extern "C" PlayerState *PlayerRunning_create(PlayerBody *body, s32 blendFrames)
{
    return new PlayerRunning(body, blendFrames);
}

/* again: he was lying before, for example after a swing. */
extern "C" PlayerState *PlayerLieDown_create(PlayerBody *body, bool again)
{
    return new PlayerLieDown(body, again);
}

/*
 * "Warpin". (The constructors of this state and of "Clear" are in ground/constructors.cpp.)
 */

extern "C" PlayerState *PlayerWarpin_create(PlayerBody *body, f32 time)
{
    return new PlayerWarpin(body, time);
}

/* He is lifted by 10 units and hidden. */
PlayerState *PlayerWarpin::begin()
{
    Frame frame;
    PlayerBody *body = this->body;
    f32 zero = 0.0f;
    Vec position = add((Vec)body->position(), (Vec)makeVec(zero, 10.0f, zero, zero));

    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_NO_HOLD | STATE_NO_FALL;
    body->setFlatPosition(Vector_withHeight((u128)position, zero));
    f32 height = simd_getY((u128)position);
    PlayerCostume *costume = body->costume;
    body->setHeight(height);
    body->warping = true;
    body->visible = false;
    Costume_showWeapon(costume, false);
    flashFrames = updatesOf(20.499998f);
    lightFrames = updatesOf(38.499996f);
    appearFrames = updatesOf(70.49999f);
    dropFrames = updatesOf(90.49999f);
    effects_setPaused(0);
    step = &PlayerWarpin::appear;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerWarpin::appear()
{
    PlayerBody *body = this->body;
    if (--flashFrames == 0) {
        screenDarkness_start(1.0f, 0.7f);
        PlayerEffects_playSound(&body->effects, "COM2_SYS_Warp_in2");
        screenGhost_start(0.5f, 0.5f);
    }
    if (--lightFrames == 0) {
        EffectHandle handle;
        simd::Octaword name;
        /* matching device: the unit value is loaded before the name is made. */
        f32 one = 1.0f;
        u128 position = body->position();
        Octaword_fromText(&name, "fx_pl_com_warpin");
        u128 offset = makeVecHighFirst(0.0f, 14.0f, 0.0f, 0.0f);
        u128 size = makeVec(one, one, one, 0.0f);
        Vec point = add((Vec)position, (Vec)offset);
        effects_playScaled(&handle, &name, (u128)point, size);
        PlayerEffects *effects = &body->effects;
        PlayerEffects_playSound(effects, "COM2_SYS_Warp_in1");
        PlayerEffects_blowWind(effects, 2.0f);
    }
    if (--appearFrames == 0) {
        s32 on = true;
        ModelNode *node = body->model->node;
        ModelNode_setMaterial(node, 11);
        void *color = node->color;
        boss_ColorFlash_start(color, colorFlash_getWhiteKeys(), 1.0f, 1.0f);
        body->visible = on;
        MotionClip clip = playerMotion_make("jp1_s", MotionPart(1.0f, 6.0f));
        started(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 0, 0.5f))->once = on;
        body->mover.scale.flat.value = makeVec(0.05f, 1.0f, 0.05f, 0.0f);
        VectorTween_start(&body->mover.scale.flat, makeVec(1.0f, 1.0f, 1.0f, 0.0f), easeInOutEarly, 0.27f);
        body->mover.scale.height.value = 4.0f;
        body->mover.scale.height.time = 0.0f;
        body->mover.scale.height.end = 1.0f;
        body->mover.scale.height.duration = 0.4f;
        body->mover.scale.height.start = body->mover.scale.height.value;
        body->mover.scale.height.time = atMost(body->mover.scale.height.time, 0.4f);
        body->mover.scale.height.curve = easeInOutEarly;
        PlayerEffects_playSound(&body->effects, "COM2_SYS_Warp_in5");
        Costume_showWeapon(body->costume, true);
        cameraPunch_start(0.4f, 3.0f, 3.0f);
    }
    if (--dropFrames == 0) {
        body->stateFlags &= ~STATE_NO_FALL;
        screenGhost_start(0.5f, 0.2f);
        cameras_shake(0.7f, 1.0f, 0.9f, 0.0f);
        ModelNode_setMaterial(body->model->node, -1);
        body->warping = false;
        if (!(body->stageFlags & 0x20))
            PlayerEffects_say(&body->effects, Random_int(&gameRandom, 0, 10) >= 5);
        return PlayerFall_create(body, true, 0.0f, 24.0f);
    }
    return 0;
}

/*
 * "Clear"
 */

extern "C" PlayerState *PlayerClear_create(PlayerBody *body)
{
    return new PlayerClear(body);
}

/* Holds a number at one value and then lets it run to another.
 * matching device: a macro, so that all fields are counted from the start of the state. */
#define START_TWEEN(tween, from, to, seconds) \
    do { \
        (tween).time = (tween).duration = 0.0f; \
        (tween).start = (tween).end = (tween).value = (from); \
        (tween).end = (to); \
        (tween).duration = (seconds); \
        (tween).time = atMost((tween).time, (seconds)); \
        (tween).curve = easeInOutEarly; \
    } while (0)

/* Slow motion and light; the camera moves in from 100 units to 30, from a side that is different each time. */
PlayerState *PlayerClear::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_CATCH | STATE_KEEPS_COSTUME | STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_NO_HOLD | STATE_KEEPS_LANDING
        | STATE_NO_FALL | STATE_NO_LEDGE;
    body->slowCount = 2;
    body->slowEvery = 2;
    body->action = ACTION_PERFORM;
    body->slowFrames = 0;
    PlayerFace_setMood(&body->face, 1);
    body->lookParts = 3;
    body->lookSpeed = 1.0f;
    PlayerEffects *effects = &body->effects;
    PlayerEffects_playSoundAtBody(effects, "COM2_SYS_Warp_in2");
    unknown_68 = 50.0f;
#ifdef VERSION_SCPS_15096
    smileFrame = Random_int(&gameRandom, 0, 2) ? 75 : 120;
#else
    smileFrames = roundedUpdatesOf(Random_int(&gameRandom, 0, 2) ? 75 : 120);
    sparkFrames = roundedUpdatesOf(12);
#endif
    START_TWEEN(distance, 100.0f, 30.0f, 0.75f);
    f32 from = randomRange(-1.0471973f, 1.0471973f);
    f32 to = randomRange(-0.1745329f, 0.1745329f);
    START_TWEEN(turn, from, to, 0.75f);
    screenGhost_start(0.5f, 0.6f);
    screenGhost_setRandomScale(1.18f, 1.22f);
    screenGhost_setColor(0x80808080);
    cameras_shake(0.5f, 4.0f, 1.5f, 0.0f);
    step = &PlayerClear::land;
    return PlayerState_updateAll(this);
}

/* If he was in the air he falls first. */
PlayerState *PlayerClear::land()
{
    PlayerBody *body = this->body;
    Tween *distance = &this->distance;
    Mover *mover = &body->mover;
    if (falls) {
        body->setRiseSpeed(body->mover.velocity.height.value + -8.0f);
        if (!PlayerBody_isInAir(body)) {
            f32 zero = 0.0f;
            MotionClip clip = playerMotion_makeWhole(PlayerBody_getMotionName(body, "jp1_?_land", -1));
            PlayerEffects *effects = &body->effects;
            started(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 0, 0.2f))->once = true;
            PlayerBody_playStanding(body, 4);
            PlayerEffects_makeStep(effects, STEP_LAND);
            PlayerEffects_playSoundAtBody(effects, "COM2_Landing_L");
            cameras_shake(0.5f, 4.0f, 0.7f, zero);
            Mover_turnToCamera(mover, 10.471973f, zero);
            body->setRiseSpeed(zero);
            body->air = AIR_NONE;
            falls = false;
        }
    }
    Tween_update(distance);
    Tween_update(&turn);
    if (Tween_getPart(distance, this->distance.time) >= 1.0f) {
        step = &PlayerClear::startPose;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* A place of the stage that has a name (PlaceholderTable_find). */
struct StagePlace {
    u8 pad00[0x20];
    Vec position;
    Vec rotation;               /* 0x30: radians */
};

/* The first thing that a line through the stage hits. */
struct LineHit {
    Vec position;
    u8 pad10[0x1C];
    bool found;                 /* 0x2C */
};

/* A name of up to 31 letters as eight words. */
struct NameWords {
    VecWords words[2];
};

/* The rows of a matrix as vectors. */
struct VecMatrix {
    Vec row[4];
};

extern "C" {
extern void *stagePlaceholders;                                    /* the places of the stage */
StagePlace *PlaceholderTable_find(void *places, const NameWords &name);
extern const NameWords D_0070FDE0;                          /* "player_clear" */
extern const NameWords D_0070FE00;                          /* "player_default" */
VecMatrix *Matrix_fromQuaternion(VecMatrix *matrix, Vec angles);    /* turned by three angles */
void LineHit_construct(LineHit *hit, Vec from, Vec to, s32, s32, s32);
f32 Random_nextFloat(Random *random);                          /* 0.0 to 1.0 */
s32 stage_isSpecter();
void *playerCamera_find();
void cameras_change(void *camera, s32, f32);
}

static inline Vec negated(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, vecUnit, vecUnit, v);
    return __builtin_mips5900_vsub(15, zero, v, v);
}

/* A direction turned by a matrix. */
static inline Vec turned(const VecMatrix &m, Vec v)
{
    Vec sum = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], v, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, m.row[3], v, 8, v);
}

static inline void setPosition(PlayerBody *body, Vec position)
{
    body->setFlatPosition(Vector_withHeight((u128)position, 0.0f));
    body->setHeight(simd_getY((u128)position));
}

/*
 * He is put on the place "player_clear" of the stage, or "player_default" turned round, and on the ground there. In normal clothes he has
 * the net in his hand. The pose begins, he laughs or shouts, and the camera looks at him.
 */
PlayerState *PlayerClear::startPose()
{
    NameWords name;
    VecMatrix turn, made;
    LineHit hit;

    name = D_0070FDE0;
#ifdef VERSION_SCPS_15096
    frame = 0;
#else
    time = 0;
#endif
    musicStarted = false;
    PlayerBody *body = this->body;
    bool backwards = false;
    StagePlace *place = PlaceholderTable_find(stagePlaceholders, name);
    if (!place) {
        name = D_0070FE00;
        backwards = true;
        place = PlaceholderTable_find(stagePlaceholders, name);
    }
    if (place) {
        setPosition(body, place->position);
        Vec front = backwards ? negated(forwardAxis()) : forwardAxis();
        Vec angles = place->rotation;
        Matrix_construct(&made);
        const VecMatrix *rows = Matrix_fromQuaternion(&made, angles);
        turn.row[0] = rows->row[0];
        turn.row[1] = rows->row[1];
        turn.row[2] = rows->row[2];
        turn.row[3] = rows->row[3];
        Vec facing = turned(turn, front);
        Heading_set(&body->mover.facing, (u128)facing);
    }

    Vec position = (Vec)body->position();
    Vec up = __builtin_mips5900_vmulf(15, upAxis(), 15.0f, position);
    Vec bottom = __builtin_mips5900_vsub(15, position, up, position);
    Vec top = __builtin_mips5900_vadd(15, position, up, position);
    Mover *mover = &body->mover;
    LineHit_construct(&hit, top, bottom, 0, 0, 0);
    if (hit.found)
        setPosition(body, hit.position);
    Mover_reset(mover);
    if (!player_getCostume())
        Costume_selectGadget(body->costume, GADGET_NET);

#ifdef VERSION_SCPS_15096
    MotionClip poseClip = playerMotion_make("clr_s_b", MotionPart(1.0f, 1.0f, 250.0f));
#else
    const char *poseName = player_getCostume() == COSTUME_MAGICIAN ? "clr_s_b" : PlayerBody_getMotionName(body, "clr_?_b", -1);
    MotionClip poseClip = playerMotion_make(poseName, MotionPart(1.0f, 1.0f, 250.0f));
#endif
    const char *startName = PlayerBody_getMotionName(body, "jp1_?", -1);
    MotionClip startClip = playerMotion_make(startName, MotionPart(0.25f, 1.0f, 4.0f));
    MotionPlayer *player = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), poseClip, 0, 1.0f);
    started(player)->once = true;
    player = MotionPlayer_queueMotion(player, startClip, 3, 1.0f);
    started(player)->once = true;
#ifdef VERSION_SCPS_15096
    s32 mood = Random_nextFloat(&gameRandom) < 0.4f ? 7 : 1;
#else
    s32 mood;
    if (!player_getCostume() || player_getCostume() == COSTUME_MAGICIAN)
        mood = Random_nextFloat(&gameRandom) < 0.4f ? 7 : 1;
    else
        mood = 1;
#endif
    PlayerFace_setMood(&body->face, mood);
    if (!stage_isSpecter())
        PlayerEffects_say(&body->effects, Random_nextFloat(&gameRandom) < 0.5f ? 22 : 14);
    if (playerCamera_find()) {
        cameras_change(playerCamera_find(), 0, 0.0f);
        ViewCamera *camera = (ViewCamera *)playerCamera_findInterface();
        camera->follow(true);
        camera->setYaw(2.7052598f);
        camera->setPitch(0.261799335f);
    }
#ifndef VERSION_SCPS_15096
    stage = 0;
#endif
    step = &PlayerClear::pose;
    return PlayerState_updateAll(this);
}

/* The genie of the magician, as far as it is needed here. */
struct GeniePart {
    void *const *methods;
};
struct GenieObject {
    struct Methods {
        void *unknown_00[2];
        GeniePart *(*query)(GenieObject *, u128 name);
    } *methods;
};
struct GeniePartMethods {
    void *unknown_00[4];
    void (*setTime)(GeniePart *, f32 seconds);
};

extern "C" {
extern void *D_006981D8;                                    /* the sounds that are loaded */
s32 SoundBdLoader_isIdle(void *sounds);                            /* probably: nothing plays any more */
s32 sound_play(const NameWords &name);                   /* plays a sound */
Vec randomDirectionInSpace();                                        /* a random direction */
GenieObject *getGenie();                               /* the genie, 0: there is none */
extern const NameWords D_0070FE60;                          /* "Clear" */
extern const u128 D_0070FE80;                               /* "genie" */
}

/* The point (0, 0, 0) of something with these axes: its position. */
static inline Vec originOf(Vec x, Vec y, Vec z, Vec position)
{
    Vec sum;
    sum = __builtin_mips5900_vmulbc(15, x, vecUnit, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, y, vecUnit, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, z, vecUnit, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, position, vecUnit, 8, sum);
}

/* Shortly before the warp: the picture shakes, three sounds. */
static inline void announceWarp(PlayerBody *body)
{
    cameras_shake(0.7f, 1.0f, 0.9f, 0.0f);
    PlayerEffects_playSound(&body->effects, "COM2_SYS_Warp_in3");
    PlayerEffects_playSoundAtBody(&body->effects, "COM2_Saru_Get6");
    PlayerEffects_playSoundAtBody(&body->effects, "COM2_Saru_Get7");
}

/* The warp: one more sound, and light 30 units above him. */
static inline void warp(PlayerBody *body, simd::Octaword *name, EffectHandle *handle)
{
    PlayerEffects_playSoundAtBody(&body->effects, "COM2_Saru_Get2");
    screenDarkness_start(1.0f, 0.5f);
    screenGhost_start(0.5f, 0.6f);
    Octaword_fromText(name, "fx_pl_com_warpin");
    Vec position = (Vec)body->position();
    Vec offset = (Vec)makeVec(0.0f, 30.0f, 0.0f, 0.0f);
    u128 size = makeVec(2.0f, 2.0f, 2.0f, 0.0f);
    Vec point = add(position, offset);
    effects_playScaled(handle, name, (u128)point, size);
    EffectHandle_playback(handle)->unknown_04 = 6;
    cameras_shake(0.5f, 4.0f, 3.0f, 0.0f);
}

#ifdef VERSION_SCPS_15096
/* matching device: the remainder without the check for a divisor of 0. */
static inline s32 remainder(s32 value, s32 divisor)
{
    register s32 rest asm("t6") = divisor;
    asm("div $0,%1,%0\n\tmfhi %0" : "+r"(rest) : "r"(value) : "hi", "lo");
    return rest;
}
#endif

/*
 * He poses. Sparks fly from him every 12 frames, after half a second the genie goes, after 4.2 seconds the warp is announced and comes at
 * 4.3. When the pose is over he jumps, gets thin and long, and is gone.
 */
PlayerState *PlayerClear::pose()
{
    simd::Octaword name;
    PlayerBody *body = this->body;
    if (!musicStarted && SoundBdLoader_isIdle(D_006981D8)) {
        *(NameWords *)&name = D_0070FE60;
        sound_play(*(NameWords *)&name);
        musicStarted = true;
    }

    setVelocity(body, 0);
    if (PlayerBody_isMotionOver(body)) {
        if (!rises) {
            rises = true;
            const char *motion = PlayerBody_getMotionName(body, "jp1_?", -1);
            MotionClip clip = playerMotion_make(motion, MotionPart(0.5f, 6.0f, 16.0f));
            MotionPlayer *player = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 0, 1.0f);
            /* matching device: this order of the statements gives the order of loads and stores. */
            f32 liftSeconds = 0.3f;
            f32 lift = body->mover.offset.height.value;
            body->mover.offset.height.start = lift;
            body->mover.turn.way = ANGLE_AS_GIVEN;
            body->mover.offset.height.duration = liftSeconds;
            body->mover.offset.height.end = 15.0f;
            body->mover.offset.height.curve = easeIn;
            body->mover.offset.height.time = 0.0f;
            f32 turnSeconds = 0.4f;
            f32 angle = body->mover.turn.value;
            body->mover.turn.time = 0.0f;
            body->mover.turn.duration = turnSeconds;
            f32 turnTime = atMost(0.0f, turnSeconds);
            f32 liftTime = atMost(0.0f, liftSeconds);
            body->mover.offset.height.time = liftTime;
            body->mover.turn.start = angle;
            body->mover.turn.curve = easeInOutEarly;
            body->mover.turn.time = turnTime;
            body->mover.turn.end = 9.0757103f;
            started(player)->once = true;
            f32 scaleSeconds = 0.45f;
            VectorTween_start(&body->mover.scale.flat, 0, easeInOutEarly, scaleSeconds);
            body->mover.scale.height.end = 3.0f;
            body->mover.scale.height.duration = scaleSeconds;
            body->mover.scale.height.start = body->mover.scale.height.value;
            body->mover.scale.height.time = atMost(0.0f, scaleSeconds);
            body->mover.scale.height.curve = easeInOutEarly;
        } else {
            PlayerCostume *costume = body->costume;
            body->visible = false;
            Costume_showWeapon(costume, false);
        }
    }

    EffectHandle handle;
    /* matching device: the rows of the matrix are loaded together, in these registers. */
    register Vec x asm("vf4") = *(const Vec *)&body->joints[JOINT_CHEST].x;
    register Vec y asm("vf5") = *(const Vec *)&body->joints[JOINT_CHEST].y;
    register Vec z asm("vf2") = *(const Vec *)&body->joints[JOINT_CHEST].z;
    register Vec w asm("vf3") = *(const Vec *)&body->joints[JOINT_CHEST].position;
    Vec origin = originOf(x, y, z, w);
    /* matching device: the last row stays in use, so that the sum gets another register. */
    PlayerBody *same = body;
    asm("" : : "j"(w));
#ifdef VERSION_SCPS_15096
    if (PlayerBody_getMotion(same)->layers[0].unknown_151 && remainder(frame, 12) == 0) {
        Vec v = randomDirectionInSpace();
        v = scale(v, 20.0f);
        Vec point = __builtin_mips5900_vadd(15, origin, v, v);
        f32 size = randomRange(0.8f, 2.0f);
        /* matching device: these variables give the order of the arguments. */
        register const char *effect asm("a1") = "fx_com_FireWork";
        EffectHandle *out = &handle;
        Octaword_fromText(&name, effect);
        simd::Octaword *effectName = &name;
        u128 sizes = makeVec(size, size, size, 0.0f);
        effects_playScaled(out, effectName, (u128)point, sizes);
    }
    if (frame == 30) {
        if (getGenie()) {
            GenieObject *genie = getGenie();
            GeniePart *part = genie->methods->query(genie, D_0070FE80);
            /* matching device: the number is loaded before the table of the methods. */
            register f32 seconds asm("$f12");
            for (;;) {
                seconds = -1.0f;
                break;
            }
            ((GeniePartMethods *)part->methods)->setTime(part, seconds);
        }
    }
    if (frame == smileFrame)
        PlayerFace_setMood(&body->face, 1);
    if (frame == 260)
        warp(body, &name, &handle);
    if (frame == 250)
        announceWarp(body);
    frame++;
#else
    if (PlayerBody_getMotion(same)->layers[0].unknown_151) {
        if (--sparkFrames == 0) {
            /* matching device: these registers for the direction, the distance and the offset. */
            register Vec v asm("vf2") = randomDirectionInSpace();
            register s32 bits asm("t7") = 0x41A00000;       /* 20.0f */
            f32 far;
            asm("" : "=r"(far) : "0"(bits));
            register Vec offset asm("vf1") = __builtin_mips5900_vmulf(15, v, far, v);
            Vec point = __builtin_mips5900_vadd(15, origin, offset, origin);
            f32 size = randomRange(0.8f, 2.0f);
            Octaword_fromText(&name, "fx_com_FireWork");
            effects_playScaled(&handle, &name, (u128)point, makeVec(size, size, size, 0.0f));
            sparkFrames = updatesOf(12.499998f);
        }
    }
    if (--smileFrames == 0)
        PlayerFace_setMood(&body->face, 1);

    if (stage == 0 && time >= 0.5f) {
        if (getGenie()) {
            GenieObject *genie = getGenie();
            GeniePart *part = genie->methods->query(genie, D_0070FE80);
            ((GeniePartMethods *)part->methods)->setTime(part, -1.0f);
        }
        stage = 1;
    }
    if (stage == 1 && time >= 4.16666698f) {
        announceWarp(body);
        stage = 2;
    }
    if (stage == 2 && time >= 4.33333302f) {
        warp(body, &name, &handle);
        stage = 3;
    }
    time += game_pictureTime;
#endif
    return 0;
}

/*
 * "Stand"
 */

PlayerState *PlayerStand::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_KEEPS_LANDING;
    body->action = ACTION_STAND;
    PlayerFace_setMood(&body->face, 0);
    f32 angle = body->mover.facingAngle.value;
    body->lying = false;
    body->lookParts = 3;
    body->lookSpeed = 1.0f;
    /* matching device: volatile, because the angle is stored again although it is the same. */
    *(volatile f32 *)&body->mover.facingAngle.value = angle;
    body->mover.facingAngle.end = angle;
    body->mover.facingAngle.start = angle;
    body->mover.facingAngle.duration = 0.0f;
    body->mover.facingAngle.time = 0.0f;
    PlayerBody_resetAir(body);
    if (!playerFile_hasPart(PlayerBody_getMotion(body)->layers->newest, 9, "std")) {
        PlayerBody_getMotionPlayer(body);
        PlayerBody_playStanding(body, blendFrames);
    }
    f32 wait = randomRange(9.0f, 13.0f);
    idleTime = this->body->noInputTime + wait;
    step = &PlayerStand::stand;
    return PlayerState_updateAll(this);
}

/* He slows down until he stands still. After 9 to 13 seconds without a button he plays around, with empty hands. */
PlayerState *PlayerStand::stand()
{
    PlayerBody *body = this->body;

    if (mayPutCostumeOn(body))
        return Dress_create(body);
    PlayerState *next = playerState_createFromInput(body, StateRequest(REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE, -1.0f, 0));
    if (next)
        return next;
    f32 factor = 0.985f;
    if (body->ground.attribute != 4)
        factor = (1.0f - playerSettings->runFriction) >? 0.8f;
    PlayerBody_slowDown(body, factor);
    if (!idles) {
        if (body->noInputTime >= idleTime) {
            idles = true;
            playOnce(body, playerMotion_makeWhole("idl_s_01"), 6, 1.0f);
            Costume_showWeapon(body->costume, false);
            body->stepPhase = 0;
            body->lookParts = 0;
            PlayerFace_setMood(&body->face, 1);
        }
    } else if (PlayerBody_isMotionOver(body) || !PlayerBody_hasInput(body, INPUT_NOTHING)) {
        MotionPlayer_clearQueue(PlayerBody_getMotion(body)->layers);
        PlayerBody_playStanding(body, 10);
        f32 wait = randomRange(9.0f, 13.0f);
        idleTime = this->body->noInputTime + wait;
        Costume_showWeapon(body->costume, true);
        body->lookParts = 0;
        idles = false;
    }
    return 0;
}

/*
 * "Running"
 */

PlayerState *PlayerRunning::begin()
{
    PlayerBody *body = this->body;
    accel = 0.0f;
    body->stateFlags = STATE_KEEPS_LANDING;
    speed = 0.0f;
    turning = 0.0f;
    PlayerBody_resetAir(body);
    if (gaitOf(this->body) == GAIT_SNEAK)
        step = &PlayerRunning::startSneaking;
    else
        step = &PlayerRunning::startRunning;
    return PlayerState_updateAll(this);
}

/* The new motion begins with the foot that is in front. */
typedef StepTable StepTables[STEPS_COUNT];

static inline void startWithFoot(PlayerRunning *self, const u8 *table, s32 motion)
{
    PlayerBody *body = self->body;
    /* matching device: the place in the table is counted in numbers of 4 bytes. */
    s32 number = player_getCharacter() * (sizeof(StepTables) / 4) + motion * (sizeof(StepTable) / 4) + body->stepPhase;
    s32 offset = number * 4;
    f32 frame = *(const f32 *)(table + offset + 0x4C);
    playing(body)->time = motionTime(frame);
}

PlayerState *PlayerRunning::startSneaking()
{
    const u8 *table = (const u8 *)D_00710190;
    PlayerBody *body = this->body;
    body->action = ACTION_SNEAK;
    const char *wanted = body->onRope ? "swk_?_04" : "swk_?_01";
    MotionClip clip;
    if (playerMotion_find(&clip, PlayerBody_getMotionName(body, wanted, -1), MotionPart(1.0f, 1.0f))) {
        /* matching device: for the scheduler: this register was used before. */
        asm("" : : : "$f13");
        play(body, clip, 20, 1.0f);
    } else {
        play(body, playerMotion_make(PlayerBody_getMotionName(body, "swk_?", -1), MotionPart(1.0f, 1.0f)), 20, 1.0f);
    }
    startWithFoot(this, table, STEPS_SNEAK);
    step = &PlayerRunning::sneak;
    body->runTime = 0.0f;
    lastStepFrame = -1.0f;
    return PlayerState_updateAll(this);
}

/* The motion runs as fast as the stick is pushed. */
PlayerState *PlayerRunning::sneak()
{
    PlayerBody *body = this->body;
    if (body->getAir() != AIR_NONE && body->getAir() != AIR_TAKE_OFF)
        return 0;
    if (gaitOf(body) != GAIT_SNEAK) {
        step = &PlayerRunning::startRunning;
        return PlayerState_updateAll(this);
    }
    f32 factor = playerSettings->sneakFactor;
    accel = getAccel() * factor;
    speed = getSpeed() * factor;
    MotionPlayer *layers = PlayerBody_getMotion(body)->layers;
    f32 pushed = PlayerBody_getLeftLength(body);
    layers->current->speed = pushed * 0.83333325f + 0.5f;
    return move();
}

/* Starts a motion with the time for blending that the maker of the state gave. */
static inline MotionPlayer *blendInto(PlayerRunning *self, PlayerBody *body, const MotionClip &clip, f32 speed)
{
    return MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, self->blendFrames, speed);
}

/* On a rope he has no motion of his own for running: he sneaks three times as fast. */
PlayerState *PlayerRunning::startRunning()
{
    const u8 *table = (const u8 *)D_00710190;
    ClipSpace sneaking;
    PlayerBody *body = this->body;
    body->action = ACTION_START_RUN;
    if (body->onRope) {
        playerMotion_makeWholeInto(&sneaking, "swk_s_01");
        blendInto(this, body, sneaking, 3.0f);
    } else {
        f32 rate = player_getCostume() == COSTUME_NINJA && player_getCharacter() == CHARACTER_GIRL ? 1.5f : 1.0f;
        ClipSpace clip;
        PlayerBody *owner = body;
        /* matching device: a copy of the pointer, so that it is handed over last. */
        asm("" : "+r"(owner));
        playerMotion_makeWholeInto(&clip, PlayerBody_getMotionName(owner, "run_?_start", -1));
        started(blendInto(this, body, clip, rate))->once = true;
    }
    pushSpeed = 0.0f;
    if (player_getCostume() == COSTUME_HERO)
        pushFrames = updatesOf(28.499998f);
    startWithFoot(this, table, STEPS_START);
    step = &PlayerRunning::speedUp;
    lastStepFrame = -1.0f;
    return PlayerState_updateAll(this);
}

static inline bool isSlippery(PlayerBody *body) { return body->ground.attribute == 4; }
static inline bool isNinja() { return player_getCostume() == COSTUME_NINJA; }

/* Until the motion of the first steps is over. From standing he cannot run backwards at once: he turns round first. */
PlayerState *PlayerRunning::speedUp()
{
    Frame frame;
    PlayerBody *body = this->body;
    if (body->getAir() != AIR_NONE && body->getAir() != AIR_TAKE_OFF)
        return 0;
    if (gaitOf(body) == GAIT_SNEAK) {
        step = &PlayerRunning::startSneaking;
        return PlayerState_updateAll(this);
    }
    accel = getAccel();
    speed = getSpeed();
    if (PlayerBody_isMotionOver(body)) {
        step = &PlayerRunning::startFullRun;
        return PlayerState_updateAll(this);
    }
    if (!isSlippery(body)) {
        f32 now = length((Vec)withY(withY(body->mover.velocity.flat.value, body->mover.velocity.height.value), 0.0f));
        f32 ahead = dot((Vec)PlayerBody_getLeftDirection(body), *(Vec *)&body->mover.facing);
        if (PlayerBody_hasInput(body, INPUT_MOVE) && now < 0.5f && ahead < fastCos(0.3490658f)) {
            PlayerBody_slowDown(body, 0.8f);
            accel *= 0.6f;
            speed *= 0.6f;
        }
        PlayerBody_slowDown(body, 0.9f);
    }
    brakeOnTurns(body);
    body->runTime += game_pictureTime;
    PlayerBody_lean(body, isNinja() ? 0.6108651f : 0.40142566f, 0.25f, 8.0f, 0.06f);
    return move();
}

PlayerState *PlayerRunning::startFullRun()
{
    PlayerBody *body = this->body;
    s32 ninja = player_getCostume() == COSTUME_NINJA;

    if (!body->onRope) {
        const char *name = PlayerBody_getMotionName(body, "run_?", -1);
        MotionClip clip = playerMotion_make(name, MotionPart(1.0f, 1.0f));
        if (ninja) {
            if (!player_getCharacter())
                MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 0, 0.89f);
            else
                MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 5, 1.4f);
        } else {
            f32 rate = player_getCostume() == COSTUME_HERO ? 1.2f : 1.0f;
            MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 0, rate);
        }
    }
    body->action = ACTION_RUN;
    step = &PlayerRunning::run;
    lastStepFrame = -1.0f;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerRunning::run()
{
    PlayerBody *body = this->body;
    if (body->getAir() != AIR_NONE && body->getAir() != AIR_TAKE_OFF)
        return 0;
    if (gaitOf(body) == GAIT_SNEAK) {
        step = &PlayerRunning::startSneaking;
        return PlayerState_updateAll(this);
    }
    accel = getAccel();
    speed = getSpeed();
    brakeOnTurns(body);
    body->runTime += game_pictureTime;
    if (isNinja()) {
        PlayerEffects_addSmoke(&body->effects, 0.03f);
        if (!body->onRope)
            PlayerBody_lean(body, 0.6108651f, 0.1f, 5.0f, 0.06f);
    } else {
        PlayerBody_lean(body, 0.26179934f, 0.15f, 8.0f, 0.06f);
    }
    return move();
}

/* The first settings by number, in the order of PlayerSettings. */
enum RunSetting {
    RUN_SPEED,
    RUN_ACCEL,
    RUN_SPEED_NINJA,
    RUN_ACCEL_NINJA,
    RUN_SPEED_HERO,
    RUN_ACCEL_HERO
};

static inline f32 settingOf(s32 number) { return ((const f32 *)playerSettings)[number]; }

/* The ninja is always faster than the others, the hero only with the stick pushed all the way. */
f32 PlayerRunning::getSpeed()
{
    s32 costume = player_getCostume();
    s32 number = RUN_SPEED;
    if (costume == COSTUME_NINJA)
        number = RUN_SPEED_NINJA;
    else if (costume == COSTUME_HERO)
        number = (number = gaitOf(body)) ? RUN_SPEED_HERO : RUN_SPEED;
    return settingOf(number);
}

f32 PlayerRunning::getAccel()
{
    s32 number = RUN_ACCEL;
    s32 costume = player_getCostume();
    if (costume == COSTUME_NINJA)
        number = RUN_ACCEL_NINJA;
    else if (costume == COSTUME_HERO)
        number = gaitOf(body) ? RUN_ACCEL_HERO : number;
    return settingOf(number);
}

/* The stick turned by more than 4 degrees since the last frame: `turning` grows by 0.2, otherwise it falls by 0.07 per frame. */
void PlayerRunning::brakeOnTurns(PlayerBody *body)
{
    StickInput *sticks = body->sticks;
    f32 same = dot(*(Vec *)&sticks->leftBefore, *(Vec *)&sticks->left);
    if (same < fastCos(0.06981316f))
        turning = atMost(turning + 0.2f, 1.0f);
    if (turning >= 0.5f) {
        f32 factor = !isSlippery(body) ? 0.95f - turning * 0.1f : 0.98f;
        PlayerBody_slowDown(body, factor);
    }
    turning = atLeast(turning - 0.07f, 0.0f);
}

/*
 * "LieDown"
 */

PlayerState *PlayerLieDown::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_KEEPS_LANDING;
    /* matching device: one variable for both keeps the number in a register. */
    s32 one = true;
    *(u8 *)&body->lying = one;
    body->lookParts = 3;
    body->stepPhase = 0;
    if (body->air == one)       /* AIR_TAKE_OFF */
        body->air = AIR_NONE;
    landed = false;
    if (!again)
        step = &PlayerLieDown::startDropping;
    else
        step = &PlayerLieDown::startLying;
    return PlayerState_updateAll(this);
}

/* He lets himself fall. For 8 frames he cannot use his gadget. */
PlayerState *PlayerLieDown::startDropping()
{
    PlayerBody *body = this->body;
    body->action = ACTION_LIE;
    body->stateFlags |= STATE_NO_GADGET;
    MotionClip clip;
    if (!playerMotion_findWhole(&clip, PlayerBody_getMotionName(body, "lie_?_start", -1)))
        playerMotion_findWhole(&clip, "lie_s_start");
    playOnce(body, clip, 1, 1.0f);
    PlayerBody_slowDown(body, 0.2f);
    if (!player_getCostume())
        PlayerBody_holdChain(body, 0, true);
    step = &PlayerLieDown::drop;
    noGadgetFrames = updatesOf(8.499998f);
    return PlayerState_updateAll(this);
}

/* If the right stick is pushed already, he hurries so that the swing can begin. */
PlayerState *PlayerLieDown::drop()
{
    PlayerBody *body = this->body;

    if (--noGadgetFrames == 0) {
        body->stateFlags &= ~STATE_NO_GADGET;
    } else if (noGadgetFrames > 0) {
        body->aimFrames = 0;
        if (PlayerBody_getRightLength(body) > 0.5f)
            playing(body)->speed = 1.25f;
    }
    if (!landed && PlayerBody_getMotionFrame(body) >= 16.0f) {
        PlayerEffects_makeStep(&body->effects, STEP_LAND);
        landed = true;
    }
    if (PlayerBody_isMotionOver(body)) {
        step = &PlayerLieDown::startLying;
        return PlayerState_updateAll(this);
    }
    return createDress(this->body);
}

PlayerState *PlayerLieDown::startLying()
{
    f32 rate = 1.0f;
    PlayerBody *body = this->body;
    body->action = ACTION_LIE;
    body->lookParts = 1;
    if (player_getCostume() != COSTUME_KUNGFU)
        rate = 0.5f;
    MotionClip clip = playerMotion_makeWhole(PlayerBody_getMotionName(body, "lie_?_std", -1));
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, blendFrames, rate);
    ViewCamera *camera = (ViewCamera *)playerCamera_findInterface();
    camera->virtual_1C(true);
    step = &PlayerLieDown::lie;
    return PlayerState_updateAll(this);
}

/* The left stick lets him crawl. When L3 has been let go for 12 frames he gets up. */
PlayerState *PlayerLieDown::lie()
{
    PlayerBody *body = this->body;
    PlayerBody_slowDown(body, 0.0f);
    PlayerState *next = checkInput();
    if (next)
        return next;
    if (PlayerBody_hasInput(body, INPUT_MOVE)) {
        step = &PlayerLieDown::startCrawling;
        return PlayerState_updateAll(this);
    }
    if (body->lieReleasedFrames >= 12) {
        step = &PlayerLieDown::startGettingUp;
        return PlayerState_updateAll(this);
    }
    return createDress(this->body);
}

PlayerState *PlayerLieDown::startGettingUp()
{
    PlayerBody *body = this->body;
    body->action = ACTION_STAND;
    body->lying = false;
    MotionClip clip;
    if (!playerMotion_findWhole(&clip, PlayerBody_getMotionName(body, "lie_?_end", 0)))
        playerMotion_findWhole(&clip, PlayerBody_getMotionName(body, "lie_?_end", 1));
    playOnce(body, clip, 5, 1.0f);
    step = &PlayerLieDown::getUp;
    getUpFrames = updatesOf(23.499998f);
    return PlayerState_updateAll(this);
}

PlayerState *PlayerLieDown::getUp()
{
    PlayerBody *body = this->body;
    if (PlayerBody_isMotionOver(body) || --getUpFrames == 0) {
        PlayerEffects_makeStep(&body->effects, STEP_LAND);
        return PlayerStand_create(body, 8);
    }
    return createDress(this->body);
}

PlayerState *PlayerLieDown::startCrawling()
{
    PlayerBody *body = this->body;
    body->action = ACTION_CRAWL;
    PlayerFace_setMood(&body->face, 0);
    body->lookParts = 1;
    MotionClip clip;
    if (playerMotion_findWhole(&clip, PlayerBody_getMotionName(body, "crp_?_01", -1))) {
        play(body, clip, 8, 1.0f);
    } else {
        play(body, playerMotion_makeWhole(PlayerBody_getMotionName(body, "crp_?", -1)), 8, 1.0f);
    }
    step = &PlayerLieDown::crawl;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerLieDown::crawl()
{
    PlayerBody *body = this->body;
    f32 speed = playerSettings->crawlSpeed;
    f32 accel = playerSettings->crawlAccel;
    PlayerState *next = checkInput();
    if (next)
        return next;
    if (!PlayerBody_hasInput(body, INPUT_MOVE)) {
        step = &PlayerLieDown::startLying;
        blendFrames = 4;
        return PlayerState_updateAll(this);
    }
    PlayerBody_accelerate(body, accel, speed);
    PlayerBody_turnToLeft(body, 6.2831845f);
    return createDress(this->body);
}

/* What he can do from lying and from crawling: hide with R3 (not as a monkey), a somersault with the jump button, a costume. */
PlayerState *PlayerLieDown::checkInput()
{
    PlayerBody *body = this->body;
    if (PlayerBody_hasInput(body, INPUT_HIDE) && player_getCostume() != COSTUME_MONKEY) {
        step = &PlayerLieDown::startHiding;
        return PlayerState_updateAll(this);
    }
    if (PlayerBody_hasInput(body, INPUT_JUMP))
        return PlayerSomersault_create(body);
    return createDress(this->body);
}

/* High up and far away. */
void PlayerWarpinCamera::apply(void *camera)
{
    CameraNumbers *numbers = (CameraNumbers *)camera;
    f32 zero = 0.0f;
    numbers->limits.flags &= ~0xCA;
    numbers->limits.unknown_20 = zero;
    numbers->limits.heightSpeed = zero;
    numbers->limits.heightSpeed2 = zero;
    numbers->limits.distanceSpeed = zero;
    numbers->limits.height = 11.0f;
    numbers->limits.distanceSpeed2 = zero;
    numbers->limits.distance = 27.0f;
    numbers->limits.unknown_1C = 50.0f;
}

/*
 * The view of "Clear". matching device: here the numbers of the camera and of the state are plain fields, and the step is compared
 * as the compiler does it: function and offset. Written as `owner->step == &PlayerClear::land` the function has the same length,
 * but the stores are in another order.
 */
struct ClearStep {
    PlayerState *(*function)(PlayerClear *);
    s32 offset;
};

struct ClearNumbers {
    u8 pad00[0x2C];
    ClearStep step;
    u8 pad34[0xC];
    f32 distance;               /* 0x40: PlayerClear::distance.value */
    u8 pad44[0x14];
    f32 turn;                   /* 0x58: PlayerClear::turn.value */
    u8 pad5C[0xC];
    f32 unknown_68;
};

struct ClearView {
    u8 pad00[0xC];
    ClearNumbers *owner;
};

struct ClearCameraNumbers {
    u8 pad000[0x180];
    AngleTween yaw, pitch;
    u8 pad1B8[0x1D4 - 0x1B8];
    f32 time, duration;         /* 0x1D4: CameraNumbers::unknown_1D4 */
    u8 pad1DC[4];
    f32 value, start, end;
    u8 pad1EC[0x204 - 0x1EC];
    CameraLimits limits;
    f32 unknown_228, unknown_22C;
};

extern "C" {
extern const ClearStep PlayerClear_Step_Land;      /* &PlayerClear::land */
PlayerState *PlayerClear_land(PlayerClear *self);
}

/* First it follows the two tweens of the state. During the pose it turns slowly around him. */
void PlayerClearCamera::apply(void *numbers)
{
    ClearView *self = (ClearView *)this;
    ClearCameraNumbers *camera = (ClearCameraNumbers *)numbers;
    AngleTween *yaw = &camera->yaw;
    CameraLimits *limits = &camera->limits;
    ClearNumbers *owner = self->owner;
    /* matching device: the two addresses are calculated first. */
    asm("" : "+r"(self));
    if (owner->step.function == PlayerClear_land && (owner->step.offset == PlayerClear_Step_Land.offset || owner->step.function == 0)) {
        f32 zero = 0.0f;
        camera->limits.unknown_1C = owner->distance;
        camera->limits.unknown_20 = zero;
        camera->limits.flags &= ~0x40;
        camera->limits.heightSpeed = 0.1f;
        camera->limits.distanceSpeed = 0.1f;
        camera->limits.height = 11.0f;
        camera->limits.heightSpeed2 = zero;
        camera->limits.distanceSpeed2 = zero;
        camera->limits.distance = 4.0f;
        camera->unknown_228 = owner->turn;
        camera->unknown_22C = zero;
        camera->start = camera->end = camera->value = owner->distance;
        camera->duration = zero;
        camera->time = zero;
    } else {
        f32 zero = 0.0f;
        limits->unknown_1C = owner->unknown_68;
        limits->unknown_20 = zero;
        limits->heightSpeed = zero;
        limits->height = 16.0f;
        limits->distanceSpeed = zero;
        limits->heightSpeed2 = 0.1f;
        limits->distanceSpeed2 = 0.1f;
        limits->distance = 10.0f;
        limits->flags &= ~0xCA;
        AngleTween_turn(&camera->yaw, 0.12217303f, -3.1415927f, 3.1415927f);
        AngleTween_turn(&camera->pitch, -0.061086517f, -3.1415927f, 3.1415927f);
    }
}

/*
 * What each step of running does in the end: another state if one is wanted (without the stick: Stand), the turn towards the stick, the
 * speed, the sounds of the feet. The hero gets his push here.
 */
PlayerState *PlayerRunning::move()
{
    s32 wanted = REQUEST_JUMP;
    PlayerBody *body = this->body;
    if (!gaitOf(body))
        wanted = REQUEST_JUMP | REQUEST_LIE;
    if (mayPutCostumeOn(body))
        return Dress_create(body);
    PlayerState *next = playerState_createFromInput(body, StateRequest(wanted, -1.0f, 0));
    if (next)
        return next;
    if (PlayerBody_wantsToPush(body))
        return PlayerPush_create(body);
    if (!PlayerBody_hasInput(body, INPUT_MOVE)) {
        body->runTime = 0.0f;
        return PlayerStand_create(body, Random_int(&gameRandom, 2, 5));
    }
    f32 least = 0.3f;
    PlayerBody_turnToLeft(body, atLeast(PlayerBody_getLeftLength(body), least) * 11.3446388f);
    f32 accel = this->accel;
    if (body->ground.attribute == 4)
        accel *= 0.15f;
    PlayerBody_accelerate(body, accel, speed + pushSpeed);
    makeSteps(body);
    if (player_getCostume() == COSTUME_HERO) {
        pushSpeed *= 0.9f;
        if (--pushFrames == 0) {
            cameras_shake(0.2f, 5.0f, 0.7f, 0.0f);
            screenGhost_start(0.4f, least);
            cameraPunch_start(1.0f, 0.0f, -1.5f);
            body->mover.tilt.curve = easeBump;
            body->mover.tilt.value = 0.0f;
            body->mover.tilt.start = 0.0f;
            body->mover.tilt.duration = 0.2f;
            body->mover.tilt.time = atMost(0.0f, 0.2f);
            body->mover.tilt.end = 0.436332256f;
            EffectHandle handle;
            simd::Octaword name;
            Octaword_fromText(&name, "fx_pl_hro_sonicwave");
            Vec back = opposite(*(Vec *)&body->mover.facing);
            Vec position = add((Vec)body->position(), scale(*(Vec *)&body->mover.facing, 35.0f));
            effects_playAlong(&handle, &name, (u128)position, makeVec(1.0f, 1.0f, 1.0f, 0.0f), back);
            Octaword_fromText(&name, "fx_pl_hro_dash");
            u128 *foot = &body->joints[JOINT_ROOT].position;
            effects_playAlong(&handle, &name, *foot, makeVec(0.5f, 0.5f, 0.5f, 0.0f), opposite(*(Vec *)&body->mover.facing));
            EffectHandle_following(&handle)->follows = foot;
            EffectTimes *times = EffectHandle_following(&handle);
            times->duration = 30;
            times->frame = 0;
            EffectHandle_playback(&handle)->speed = 2.0f;
            PlayerEffects_playSoundAtBodyWithVolume(&body->effects, "COM3_HR_Dush_Jump3", 0.6f);
            pushSpeed = 80.0f;
        }
    }
    return 0;
}

/* makeSteps is in ground/steps/PlayerRunning_makeSteps.cpp. */

/* Under his arms nobody sees him: ACTION_HIDE is the lowest of all actions. His gadget is hidden too. */
PlayerState *PlayerLieDown::startHiding()
{
    s32 on = true;
    PlayerBody *body = this->body;
    body->action = ACTION_HIDE;
    body->lookParts = 0;
    MotionClip clip;
    MotionPlayer *player;
    if (playerMotion_findWhole(&clip, "hid_w_01")) {
        player = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 0, 1.0f);
    } else {
        MotionClip other = playerMotion_makeWhole("hid_s_01");
        player = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), other, 0, 1.0f);
    }
    started(player)->once = on;
    if (player_getCostume() == COSTUME_NORMAL) {
        /* matching device: the argument is prepared inside of the condition. */
        asm volatile("" : "+r"(body));
        PlayerBody_hideGadget(body);
        if (player_getCharacter() == CHARACTER_BOY)
            PlayerBody_holdChain(body, 0, true);
    }
    hideTime = 0.0f;
    step = &PlayerLieDown::hide;
    return PlayerState_updateAll(this);
}

/* As long as R3 is held; the ninja for half a second at least. */
PlayerState *PlayerLieDown::hide()
{
    hideTime += game_pictureTime;
    PlayerBody *body = this->body;
    PlayerBody_slowDown(body, 0.0f);
    s32 ninja = player_getCostume() == COSTUME_NINJA;
    if (!PlayerBody_hasInput(body, INPUT_HIDE) && (!ninja || hideTime >= 0.5f)) {
        PlayerBody_showGadget(body);
        PlayerBody_holdChain(body, 0, false);
        step = &PlayerLieDown::startCrawling;
        return PlayerState_updateAll(this);
    }
    return createDress(this->body);
}

/* The executable has this number behind the others of the file, and no function uses it. */
extern const f32 playerGroundLastNumber = 4.0f;
