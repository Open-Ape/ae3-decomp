#ifndef GAME_GADGETS_NET_H
#define GAME_GADGETS_NET_H

/*
 * The Monkey Net: the net in the hand (Net), the three ways to swing it (NetStanding, NetJumping, NetLying) and what follows
 * from it: catching a monkey, or not (NetCatch). docs/game/gadgets/net.md tells the whole story.
 *
 * The names NetStanding, NetJumping and NetLying are the original ones.
 */

#include "game/gadgets/camera.h"
#include "motion_time.h"
#include "random_range.h"

/* The two joints of the handle, by which it bends. */
enum { NET_HANDLE_JOINTS = 2 };

/* The net in the player's hand. */
struct Net : Gadget {
    TextureScroll shine;            /* 0x80: moves over the bag of the net */
    HitSpheres spheres;             /* 0xC0: two, at the left side of the rim and at the hand */
    WorldPoint rim[2];              /* 0xD0: rimLeft and rimRight of the last attach, for the white trail */
    EffectHandle smoke[2];          /* 0xF0: smoke that follows the net when there is something to catch */
    f32 bend[3];                    /* 0xF8: how far the handle bends at its joints, radians */
    f32 bendSpeed[3];               /* 0x104 */
    f32 pull;                       /* 0x110: how hard the net is pulled at; it bends the handle */
    f32 bagSize;                    /* 0x114: 1 is normal, comes back to 1 by itself */
    Matrix hold;                    /* 0x120: where a caught monkey hangs: under the bag, not turned */
    u128 rimRight, rimLeft;         /* 0x160: 3 units to both sides of the bag's joint */
    u128 bagEnd;                    /* 0x180 */
    u128 front;                     /* 0x190: 10 units in front of the hand */
    u128 lastFront;                 /* 0x1A0: the same in the last frame; 0: not known */

    inline Net(PlayerBody *owner);
    inline virtual ~Net();
    virtual void onSelect();
    virtual void onDeselect();
    virtual void attach();
    virtual void onUpdate();
    inline virtual void setModelVisible(bool visible);

    /* matching device: the constructor uses this for the member in front of spheres, because the compiler has to see its fields as
     * offsets from the net. */
    u32 clearShine(f32 zero, u32 sphereCount)
    {
        shine.object = 0;
        shine.offset[1] = zero;
        shine.offset[0] = zero;
        shine.speed[1] = zero;
        shine.speed[0] = zero;
        shine.step[1] = zero;
        shine.step[0] = zero;
        return sphereCount;
    }

    void pullTo(u128 point, f32 strength);
    inline void startSmoke(s32 count) NOT_INLINED;
};                                  /* 0x1B0 */

/* The net, or 0. */
extern "C" Net *theNet;

/*
 * The catch with the net. It is the inner state of one of the three swings, plays the motion of the player and says at the end who
 * has been caught. Monkeys in reach are looked for once, at the start, which chooses the motion; when the net comes down it is
 * only tested whether they are still in reach.
 * If nobody was there the first time or nobody is left the second time, nothing is caught.
 */
struct NetCatch : CatchAction {
    Vector recoilDirection;         /* 0x1A0: from the end of the bag to the rim, along the ground, length 1 */
    EffectHandle unknown_1B0;
    Tween recoil;                   /* 0x1B4: how far the player's picture is moved away from the monkey in the release, units */
    s32 updatesToStrike;            /* 0x1CC: counts down; at 0 the net is down */
    s8 inAir;                       /* 0x1D0: CATCH_AIR and its two sides */
    s8 lying;                       /* 0x1D1: CATCH_LYING */
    s8 thrownUp;                    /* 0x1D2: in the release the player has left the ground */
    s8 hasTarget;                   /* 0x1D3: there was a monkey in reach at the start */
    s32 updatesToMiss;              /* 0x1D4: counts down; at 0.85 seconds the player stumbles */
    s32 step;                       /* 0x1D8: number of the swing in a row of them; nothing reads it */
    s32 blendFrames;                /* 0x1DC: from the last motion into this one */
    Tween missRate;                 /* 0x1E0: speed of the motion after a miss */
    f32 updatesToFlinch;            /* 0x1F8: counts down; at 0 the player flinches (motion "dmg_s_zero") */
    f32 updatesToVoice;             /* 0x1FC: counts down; at 0 the player says something */
    f32 missTime;                   /* 0x200: seconds since the monkey got away */

    inline NetCatch(PlayerBody *player, const SearchCone &cone, s32 wanted, s32 kind, s32 updates, s32 swingStep, s32 blend)
        NOT_INLINED;
    inline virtual ~NetCatch();
    inline virtual void beginApproach();
    inline virtual s32 updateApproach();
    inline virtual void beginStrike();
    inline virtual s32 updateStrike();
    inline virtual void beginSuccess();
    inline virtual void updateSuccess(s32 stage, f32 left);
    inline virtual void aimSuccess(FollowCamera *camera);
    inline virtual void beginRelease();
    inline virtual PlayerState *updateRelease();
    inline virtual void aimRelease(FollowCamera *camera);
    inline virtual void beginFailure();
    inline virtual PlayerState *updateFailure();
    inline virtual void aimFailure(FollowCamera *camera);

    inline void findMonkeys(const SearchCone &cone, s32 wanted, s32 kind) NOT_INLINED;
    void playSwing(s32 kind);       /* net/NetCatch_playSwing.cpp */
    inline void swingOn(PlayerBody *player);
    inline void beginMiss() NOT_INLINED;
    inline void updateMiss(u8 stumbles) NOT_INLINED;
};                                  /* 0x210 */

/* A swing while the player lies on the ground. */
struct NetLying : SwingAction {
    inline NetLying(PlayerBody *player);
    inline virtual ~NetLying();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
};                                  /* 0x170 */

/* A swing in the air. If the stick is still held when the player comes down, a NetStanding follows. */
struct NetJumping : SwingAction {
    /* Made by NetJumping_create, without a constructor of its own. */
    NetJumping(PlayerBody *player);
    inline virtual ~NetJumping();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
    inline virtual PlayerState *land();
};                                  /* 0x170 */

/* A swing on the ground. Pushing the stick again makes a row of swings: straight, to one side, straight, ... */
struct NetStanding : SwingAction {
    s32 firstBlend;                 /* 0x168: blend frames of the first swing */
    u8 held;                        /* 0x16C: the net is already down from a swing in the air: the motion waits at its end */
    s32 firstStep;                  /* 0x170: number of the first swing, for the count of the whole row */

    inline NetStanding(PlayerBody *player, s32 blend, u8 isHeld, s32 stepsBefore) NOT_INLINED;
    inline virtual ~NetStanding();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
};                                  /* 0x180 */

extern "C" {
Net *Net_create(PlayerBody *player);
PlayerState *net_createSwing(const PlayerState *state);
NetCatch *NetCatch_create(PlayerBody *player, const SearchCone &cone, s32 wanted, s32 kind, s32 updates, s32 step, s32 blend);
NetLying *NetLying_create(PlayerBody *player);
NetJumping *NetJumping_create(PlayerBody *player);
NetStanding *NetStanding_create(PlayerBody *player, s32 blend, u8 held, s32 stepsBefore);
PlayerState *net_standIfPutAway(PlayerBody *player);
s32 net_getSide(const PlayerBody *player, u128 direction);
f32 net_wrapAngle(f32 angle);
f32 net_getAngle(f32 x, f32 y);
WatchedTarget *PlayerCameraTarget_get(PlayerBody *); /* the player, as something that a camera follows */
}

/* The rest of this file is the functions that the original had inside the classes. They stand in the order of the
 * executable. */

/* The names of the bag's texture and of the three states (net.cpp). */
extern const Name32 BAG_TEXTURE;
extern const Name16 NET_LYING, NET_JUMPING, NET_STANDING;
/* These texts stand right behind the numbers of a function; alignment to 4 leaves no gap between them. */
static const char NET_SMOKE[] __attribute__((aligned(4))) = "fx_com_SmokeTrail";    /* the effect */
static const char NET_SOUND[] __attribute__((aligned(4))) = "GmcAmiSwing";          /* the sound of every swing */

/* While lying the player does not turn, and lies again at the end. The net hits between the frames 10 and 14 of the motion. */
inline NetLying::NetLying(PlayerBody *player) : SwingAction(NET_LYING.name, player)
{
    swing.flags = SWING_LIES_AGAIN;
    f32 none = 0.0f;
    swing.turnSpeed = none;
    swing.brake = 2.0f;
    setHits(10.0f, 14.0f, none);
    swing.hitPoints = theNet->spheres.spheres;
    swing.trailLine = &theNet->rim[0].position;
    setTrail("fx_pl_com_whiteblur", 6.0f, 15.0f, 1.0f);
}

/* Made by the player's clothes with all other gadgets; from here on it is theNet. The light moves over the bag by 0.035 of the
 * texture in each frame. */
inline Net::Net(PlayerBody *owner)
    : Gadget(gadget_getModelName("net"), owner, GADGET_NET), spheres(clearShine(popSize, 2))
{
    simd::Octaword unused; /* matching device: the original had a second name here */
    simd::Octaword texture;
    texture.lo = BAG_TEXTURE.name.lo;
    texture.hi = BAG_TEXTURE.name.hi;
    theNet = this;
    shine.object = model->object;
    shine.texture = texture;
    shine.speed[1] = 0.035f;
    shine.step[1] = 0.0f;
}

/* The smoke ends with the net. */
inline Net::~Net()
{
    EffectHandle_following(&smoke[0])->frames = 0;
    EffectHandle_following(&smoke[1])->frames = 0;
    theNet = 0;
}

/* Shows or hides the net when it is taken, put away or lost. */
inline void Net::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
}

/* `stepsBefore` counts the swings before this one in the row; `isHeld` comes from NetJumping::land. */
inline NetStanding::NetStanding(PlayerBody *player, s32 blend, u8 isHeld, s32 stepsBefore)
    : SwingAction(NET_STANDING.name, player), firstBlend(blend), held(isHeld), firstStep(stepsBefore)
{
    if (isHeld)
        swing.holdState = HOLD_WAITS;
    swing.brake = 2.0f;
    swing.flags = SWING_TURNS_WITH_STICK;
}

/* The swinging part of the player's model that beginSwing held still (PlayerBody_holdChain) moves by itself again. Which part it
 * is, is not known. */
inline NetLying::~NetLying()
{
    PlayerBody_holdChain(body, 0, 0);
}

/* Looks 22 units ahead, 30 in boss stages. The net is down after 10 frames. */
inline void NetLying::beginSwing()
{
    PlayerBody *player = this->body;
    player->lookParts = 0;
    if (!player_getCharacter())
        PlayerBody_holdChain(player, 0, 1);
    forgetCatch(player);
    u128 direction = (u128)player->mover.facing;
    f32 range = player->stageFlags & STAGE_BOSS ? 30.0f : 22.0f;
    s32 step = swing.step;
    s32 updates = updatesOf(10.499998f);
    SearchCone cone(0, direction, SEARCH_MONKEYS, range, 50.0f * DEGREE, 15.0f);
    PlayerState_setInner(this, NetCatch_create(player, cone, 1, CATCH_LYING, updates, step, 4));
}

/* The buttons may change the gadget again. */
static inline void freeGadget(PlayerBody *player)
{
    player->stateFlags = (player->stateFlags & ~STATE_KEEPS_GADGET) | STATE_UNKNOWN_0400;
}

/* Goes on until the motion is over, or until the player takes another gadget. */
inline PlayerState *NetLying::updateSwing()
{
    freeGadget(body);
    return net_standIfPutAway(body);
}

inline NetJumping::~NetJumping() {}

/* Looks 20 units ahead (30 in boss stages) and 25 up and down. The net is down after 6 frames. */
inline void NetJumping::beginSwing()
{
    PlayerBody *player = this->body;
    u128 direction = swing.direction;
    player->action = ACTION_JUMP;
    forgetCatch(player);
    f32 range = player->stageFlags & STAGE_BOSS ? 30.0f : 20.0f;
    PlayerState_setInner(this, NetCatch_create(player, SearchCone(0, direction, SEARCH_MONKEYS, range, 45.0f * DEGREE, 25.0f), 1,
                                        CATCH_AIR, updatesOf(6.49999857f), swing.step, 4));
}

/* The same in the air. Without a monkey the player is drawn 3 units higher. */
inline PlayerState *NetJumping::updateSwing()
{
    PlayerBody *player = this->body;
    PlayerState *caught = inner;
    freeGadget(player);
    if (!caught)
        setVector(player->mover.shift, makeVecHighFirst(0.0f, 3.0f, 0.0f, 0.0f));
    return net_standIfPutAway(player);
}

/* With the right stick still pushed further than 0.9 a NetStanding goes on from here. If the motion has reached frame 8, the net
 * is down already and stays there (held). */
inline PlayerState *NetJumping::land()
{
    PlayerBody *player = this->body;
    if (PlayerBody_getRightLength(player) > 0.9f) {
        u8 held = 8.0f <= PlayerBody_getMotionFrame(player);
        return NetStanding_create(player, held ? 2 : 1, held, 0);
    }
    return 0;
}

/* Bends the net in the hand (Net::pullTo). */
static inline void pullNet(const u128 &point, f32 strength)
{
    Net *net = (Net *)*(s32 *)&theNet;
    net->pullTo(point, strength);
}

/* A random number that all versions take from the shared function. */
static inline f32 randomBetween(f32 low, f32 high) { return Random_float(&gameRandom, low, high); }

/* `updates`: until the net is down. `blend`: frames of 1/60 second. */
inline NetCatch::NetCatch(PlayerBody *player, const SearchCone &cone, s32 wanted, s32 kind, s32 updates, s32 swingStep, s32 blend)
    : CatchAction(player)
{
    updatesToStrike = updates;
    step = swingStep;
    blendFrames = blend;
    CLEAR_TWEEN(recoil);
    CLEAR_TWEEN(missRate);
    findMonkeys(cone, wanted, kind);
}

/* Looks for up to `wanted` monkeys. How the player swings depends on where the first one is; without any it is `kind`. */
inline void NetCatch::findMonkeys(const SearchCone &cone, s32 wanted, s32 kind)
{
    PlayerBody *player = this->body;
    hasTarget = PlayerBody_findCatchTargets(player, cone, wanted, kind);
    if (hasTarget)
        kind = targetsOf(player)->items[targetsOf(player)->current]->kind;
    targetsOf(player)->kind = kind;
    inAir = (u32)(kind - CATCH_AIR) < 3U;
    lying = kind == CATCH_LYING;
    hold = &theNet->hold;
    shoves = true;
}

/* As ~NetLying. */
inline NetStanding::~NetStanding()
{
    PlayerBody_holdChain(body, 0, 0);
}

/* Looks 25 units ahead, 30 in boss stages. The net is down after 6 frames. The swings of a row take turns: straight down, from
 * one side (which one depends on how the stick was turned), straight down, ... Each one takes the player a step ahead.
 *
 * The first swing can be held: the motion waits at frame 18 while the stick is pushed. A NetStanding that begins held looks for
 * nobody and catches nothing. */
inline void NetStanding::beginSwing()
{
    PlayerBody *player = this->body;
    u8 held = this->held;
    s32 step = swing.step;
    s32 first = step == 0;
    if (first || held || !firstBlend)
        forgetCatch(player);
    u128 direction = swing.direction;
    s32 wanted = !held;
    f32 range = player->stageFlags & STAGE_BOSS ? 30.0f : 25.0f;
    s32 blend, kind;
    if (step == 0) {
        blend = firstBlend;
        kind = CATCH_SWING;
    } else if (step % 2 == 0) {
        kind = CATCH_SWING;
        blend = 2;
    } else {
        kind = CATCH_LEFT_DOWN;
        if (!(swing.stickTurn > 0.0f))
            kind = CATCH_RIGHT_DOWN;
        blend = 6;
    }
    PlayerState_setInner(this, NetCatch_create(player, SearchCone(direction, SEARCH_MONKEYS, range, 45.0f * DEGREE, 15.0f), wanted,
                                        kind, updatesOf(6.49999857f), firstStep + step, blend));
    if (targetsOf(player)->kind - CATCH_SWING < 2 && (held || first)) {
        setHold(swing.holdFrame, swing.holdFromFrame, 18.0f, -1.0f);
        swing.holdUpdates = 4;
        swing.dustFrame = 12.0f;
        swing.hitFrom = 10.0f;
        swing.hitTo = 13.0f;
        *(s32 *)&swing.power = 0;
        swing.hitPoints = theNet->spheres.spheres;
        swing.trailLine = &theNet->rim[0].position;
        swing.trail.effect = "fx_pl_com_whiteblur";
        swing.trail.started = false;
        swing.trail.startFrame = 4.0f;
        swing.trail.duration = -1.0f;
        swing.trail.width = 1.0f;
    } else {
        holdAt(swing, -1.0f, -1.0f);
        swing.holdUpdates = 0;
        swing.trail.started = false;
        f32 *__restrict__ hitFrom = &swing.hitFrom;
        swing.dustFrame = -1.0f;
        *hitFrom = -1.0f;
        swing.trail.startFrame = 4.0f;
    }
    if (!held)
        PlayerBody_startPush(player, (Vector)swing.direction, easeIn, 9.4f, 0.25f);
    this->held = 0;
}

/* While the motion waits at frame 18, the net bends (only with the first hero). From 30 % of the motion on, pushing the stick again
 * asks for the next swing of the row; from 60 % on, a flick starts a new row (NetStanding_create); from 55 % on, the player may
 * also walk, jump or lie down. */
inline PlayerState *NetStanding::updateSwing()
{
    PlayerBody *player = this->body;
    CatchList *targets = targetsOf(player);
    player->stateFlags &= ~STATE_NO_FALL;
    if (targets->count == 0)
        freeGadget(player);
    else
        player->stateFlags = (player->stateFlags | STATE_KEEPS_GADGET) & ~STATE_UNKNOWN_0400;

    if (targets->kind - CATCH_SWING < 2U && swing.step == 0 && swing.holdState == HOLD_WAITS) {
        MotionTrack *motion = playedMotion(player);
        motion->time = motionTime(18.0f);
        if (!player_getCharacter()) {
            Vector ahead = scale((Vector)player->mover.facing, 10.0f);
            Vector place = (Vector)player->position();
            /* matching device: the sum stays in vf2 until it is handed over. */
            register Vector point asm("vf2") = __builtin_mips5900_vadd(15, place, ahead, ahead);
            asm("" : "+j"(point));
            theNet->pullTo((u128)point, 1.0f);
        }
    } else {
        theNet->pullTo(0, 0.0f);
    }

    f32 length = PlayerBody_getMotionLength(player);
    swing.nextFrame = length * 0.3f;
    f32 nextSwing = length * 0.6f;
    PlayerState *next;
    if (nextSwing <= PlayerBody_getMotionFrame(player) && PlayerBody_hasInput(player, INPUT_SWING)) {
        s32 step = swing.step;
        next = NetStanding_create(player, 4, 0, firstStep + step);
    } else {
        swing.nextAction = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
        swing.cancelFrame = length * 0.55f;
        next = net_standIfPutAway(player);
    }
    return next;
}

/* The net is not pulled at any more, and a player on the ground stands still. */
inline NetCatch::~NetCatch()
{
    f32 still = 0.0f;
    pullNet(0, still);
    PlayerBody *player = this->body;
    if (!PlayerBody_isInAir(player))
        player->setRiseSpeed(still);
}

/* The first phase begins with the motion that findMonkeys has chosen. */
inline void NetCatch::beginApproach()
{
    playSwing(body->targets->kind);
}

/* Gives the motion its normal speed. */
inline void NetCatch::swingOn(PlayerBody *player)
{
    f32 part = inAir ? 0.75f : 1.0f;
    playedMotion(player)->speed = scene.motionRate * part;
}

/* Counts down until the net is down. Then a monkey that is still in reach goes on to the strike, which decides at decideFrame
 * whether it is caught; without one it is over. Until then the player is drawn to the monkey. */
inline s32 NetCatch::updateApproach()
{
    PlayerBody *player = this->body;
    s32 result = APPROACH_OVER;
    if (hasTarget) {
        Target *target;
        CatchList *targets;
        if (--updatesToStrike == 0 && (targets = targetsOf(player), target = targets->items[targets->current])) {
            PlayerBody_updateCatchTargets(player);
            s32 place = AimList_indexOf(targets, AimTarget_getEntity(target));
            if (place >= 0) {
                targets->current = place;
                result = APPROACH_STRIKE;
            } else if (targets->count > 0) {
                targets->current = 0;
                result = APPROACH_STRIKE;
            } else {
                swingOn(player);
                result = APPROACH_OVER;
            }
        } else {
            if (updatesToStrike < 0) {
                updateMiss(false);
                swingOn(player);
            }
            CatchAction_pullToMonkey(this);
            result = APPROACH_GOES_ON;
        }
    }
    return result;
}

/* The last monkey of a stage, and one that will get away at the last moment, are caught in slow motion: 0.3 to 0.42 of slowRate, or
 * 0.5 to 0.62 for the one that gets away. The slow motion that CatchAction has begun is switched off for that. */
inline void NetCatch::beginStrike()
{
    PlayerBody *player = this->body;
    if (hasTarget)
        CatchAction_beginPull(this);
    if (!stage_isZeroA() && (getRank() == RANK_LAST || getRank() == RANK_ESCAPES)) {
        player->slowFrames = 0;
        player->slowCount = 2;
        player->slowEvery = 2;
        f32 slower = Random_float(&gameRandom, 0.3f, 0.42f);
        if (rank == RANK_ESCAPES)
            slower += 0.2f;
        scene.slowRate *= slower;
        effects_playFocusLines();
        PlayerEffects_playSound(&player->effects, "COM3_Glide_Cloth_Open");
    }
}

/* The monkey is in the net; the player is drawn to it. At scene.decideFrame it is caught unless it breaks free. */
inline s32 NetCatch::updateStrike()
{
    PlayerBody *player = this->body;
    setVelocity(player, 0);
    s32 result = STRIKE_OVER;
    if (player->costume->gadget == GADGET_NET) {
        CatchScene &scene = this->scene;
        f32 frame = PlayerBody_getMotionFrame(player);
        f32 rate;
        if (this->scene.slowFrom <= frame && frame <= this->scene.slowTo)
            rate = this->scene.slowRate;
        else
            rate = 1.0f;
        if (scene.slowTo < frame)
            rate = scene.motionRate * 1.25f;
        playedMotion(player)->speed = rate;
        CatchAction_pullToMonkey(this);

        player->stopTurning();
        f32 &yaw = scene.cameraYaw;
        f32 turned = wrapAngle(yaw + DEGREE);
        f32 decideFrame = scene.decideFrame;
        yaw = turned;
        if (decideFrame <= frame) {
            if (!CatchAction_breaksFree(this) && rank != RANK_ESCAPES) {
                playedMotion(player)->time = motionTime(this->scene.caughtFrame);
                result = STRIKE_CAUGHT;
            } else {
                CatchList_giveResult(targetsOf(player), 1, 0);
                result = STRIKE_ESCAPED;
            }
        } else {
            result = STRIKE_GOES_ON;
        }
    }
    return result;
}

/* Each success is seen from another side. The picture is tilted by up to 20 degrees, after a catch in the air by up to 70. */
inline void NetCatch::beginSuccess()
{
    if (inAir) {
        f32 lowest = -5.0f;
        scene.cameraRoll = randomRange(-70.0f * DEGREE, 70.0f * DEGREE);
        scene.cameraLift = randomRange(lowest, 15.0f);
    } else {
        f32 highest = 20.0f;
        scene.cameraRoll = randomRange(-20.0f * DEGREE, 20.0f * DEGREE);
        scene.cameraLift = randomRange(-13.0f, highest);
    }
    scene.cameraYaw = randomRange(-180.0f * DEGREE, 180.0f * DEGREE);
}

/* Every frame while the camera flies around the player: the monkey pulls at the net, less and less. The net is bigger than
 * normal: 1.25 times, in boss stages up to 3 times. */
inline void NetCatch::updateSuccess(s32 stage, f32 left)
{
    PlayerBody *player = this->body;
    HOLD_TWEEN(player->mover.offset.height, 0.0f);
    u128 point = scene.targetPosition;
    f32 strength = 1.0f;
    if (stage >= 2) {
        strength = 0.4f;
        if (stage != 2)
            strength = 0.0f;
    }
    theNet->pullTo(point, strength);
    f32 size = 1.25f;
    if (player->stageFlags & STAGE_BOSS)
        size = stage_getCatchScale();
    theNet->bagSize = size;
    setVelocity(player, 0);
    if (!PlayerBody_isInAir(player))
        player->setRiseSpeed(0.0f);
}

/* The monkey is on its way: the player slides back from the net, 3 to 5 units in 0.3 to 0.6 seconds (half as far after
 * net_s_swing). */
inline void NetCatch::beginRelease()
{
    CatchScene &scene = this->scene;
    this->scene.time = 0.0f;
    PlayerBody *player = this->body;
    CatchAction_leanRandomly(this);

    /* matching device: the address is taken before the first number and kept for the second. */
    Random *random = &gameRandom;
    f32 distance = randomRange(-5.0f, -3.0f);
    if (targetsOf(player)->kind - CATCH_SWING < 2)
        distance *= 0.5f;

    Vector back = subtract((Vector)hold->row[3], (Vector)theNet->bagEnd);
    recoilDirection = normalize((Vector)withY((u128)back, 0.0f));
    f32 seconds = Random_float(random, 0.3f, 0.6f);
    PlayerBody_startPush(player, recoilDirection, easeInOutEarly, distance, seconds);

    f32 recoilDistance = player_getCharacter() == 0 ? 3.0f : 2.0f;
    f32 length = game_pictureTime * 16.0f;
    START_TWEEN(recoil, 0.0f, valueOf(recoilDistance), length, easeLinear);

    scene.cameraDistance = randomRange(40.0f, 65.0f);
    thrownUp = false;
    if (!inAir) {
        player->stateFlags &= ~STATE_NO_FALL;
        this->scene.cameraLift = randomRange(-5.0f, 21.0f);
    } else {
        this->scene.cameraLift = randomRange(-15.0f, 24.0f);
    }

    CatchList *targets = targetsOf(player);
    targets->items[targets->current]->state = 0;
    theNet->startSmoke(2);
}

static inline bool isReached(const f32 &end, const f32 &now) { return end <= now; }

/* Half a second until the player stands again. After a catch in the air the player is thrown up after 0.2 seconds (130 to 180 units
 * per second), turns over and falls. */
inline PlayerState *NetCatch::updateRelease()
{
    PlayerBody *player = this->body;
    CatchScene &scene = this->scene;
    CatchList *targets = targetsOf(player);
    Entity *monkey = AimTarget_getEntity(targets->items[targets->current]);
    /* matching device: name the unit weight before the test so that its constant is formed there. */
    f32 one = 1.0f;
    this->scene.time += game_pictureTime;
    Vector away;
    if (monkey) {
        Vector way = subtract((Vector)((Matrix *)&player->joints[JOINT_CHEST])->row[3], monkey->position);
        away = normalize(__builtin_mips5900_vmul(15, way, (Vector)makeVecHighFirst(one, 1.5f, one, 0), way));
    } else {
        away = (Vector)player->mover.facing;
    }
    if (!isReached(recoil.duration, recoil.time)) {
        ((ModelParts *)player->model->chains)->offset = scale(away, recoil.value);
        Tween_update(&recoil);
    }

    if (inAir) {
        if (!thrownUp && 0.2f <= scene.time) {
            thrownUp = true;
            f32 up = randomRange(130.0f, 180.0f);
            f32 speed = randomRange(-20.0f, 40.0f);
            Vector push = scale(away, speed);
#ifdef VERSION_SCPS_15096
            /* matching device: the product stays a value of its own until the height is put in. */
            asm("" : "=j"(push) : "0"(push));
#else
            /* matching device: the same, with the height loaded in front of it. */
            asm("" : "=j"(push) : "0"(push), "r"(up));
#endif
            setVelocity(player, withY((u128)push, up));
            player->air = AIR_SECOND_JUMP;
            f32 pitch = Random_float(&gameRandom, -80.0f * DEGREE, 80.0f * DEGREE);
            START_TWEEN(player->mover.tilt, 0.0f, pitch, 0.6f, easeOut);
            f32 roll = Random_float(&gameRandom, -80.0f * DEGREE, 80.0f * DEGREE);
            START_TWEEN(player->mover.lean, 0.0f, roll, 0.5f, easeOut);
            f32 middle = Random_float(&gameRandom, 2.0f, 17.0f);
            player->mover.pivot = makeVec(0.0f, middle, 0.0f, 0.0f);
        }
        if (thrownUp) {
            PlayerBody_moveInAir(player);
            player->setRiseSpeed(player->mover.velocity.height.value + -3.0f);
        }
        player->lookHoldTime = 0.5f;
    }

    if (player->stageCleared) {
        if (!PlayerBody_isMotionOver(player)) {
            f32 rate = playedMotion(player)->speed;
            if (PlayerBody_isInAir(player))
                rate = lesser(rate + 0.045f, 0.8f);
            else
                rate = lesser(rate + 0.025f, 0.4f);
            playedMotion(player)->speed = rate;
        }
        HOLD_TWEEN(scene.light, 60.0f);
    } else {
        f32 rate = randomRange(0.5f, 0.6f);
        f32 slowSeconds = scene.unknown_9C;
        if (rank == RANK_LAST)
            rate *= 0.7f;
        if (scene.time < slowSeconds) {
            f32 left = (1.0f - lesser(scene.time / slowSeconds, 1.0f)) * 0.5f;
            rate = (left * left - left) * 0.5f;
        }
        u32 kind = targetsOf(player)->kind;
        if (!PlayerBody_isInAir(player) && !(kind - CATCH_SWING < 2) && kind != CATCH_LYING)
            rate *= !player_getCharacter() ? 0.85f : 1.25f;
        if (!PlayerBody_isMotionOver(player))
            playedMotion(player)->speed = rate;
        if (0.5f <= scene.time) {
            if (player->face.mood == 10)
                PlayerFace_setMood(&player->face, 1);
            /* matching device: keep the shared zero after the join, out of the branch delay slot. */
            asm("");
            theNet->pullTo(0, 0.0f);
            f32 from = player->mover.turn.value;
            player->mover.turn.time = 0.0f;
            player->mover.turn.duration = 0.2f;
            player->mover.turn.curve = easeInOutEarly;
            player->mover.turn.time = lesser(0.0f, 0.2f);
            player->mover.turn.end = 0.0f;
            player->mover.turn.start = valueOf(from);
            return PlayerDummy_create();
        }
    }
    return 0;
}

/* The monkey has got away. The motion goes on at another speed (missRate), and the player stumbles. */
inline void NetCatch::beginFailure()
{
    PlayerBody *player = this->body;
    playedMotion(player)->speed = 1.0f;
    PlayerBody_startSlide(player, -78.0f);
    scene.time = 0.0f;
    scene.cameraRoll = randomRange(-3.0f * DEGREE, 3.0f * DEGREE);
    START_TWEEN(scene.blur, 0.0f, 0.3f, 0.7f, easeBump);
    if (targetsOf(player)->kind - CATCH_16 >= 2) {
        f32 from = randomRange(0.3f, 1.0f);
        f32 to = randomRange(0.25f, 0.5f);
        f32 seconds = randomRange(0.4f, 0.6f);
        START_TWEEN(missRate, from, to, seconds, easeOut);
    }
    missTime = 0.0f;
    beginMiss();
    thrownUp = false;
}

/* Over when missRate has reached its end, but not before 0.4 seconds. */
inline PlayerState *NetCatch::updateFailure()
{
    PlayerBody *player = this->body;
    updateMiss(true);
    missTime += player->frameTime;
    Tween_update(&missRate);
    if (Tween_getPart(&missRate, missRate.time) < 1.0f) {
        playedMotion(player)->speed = missRate.value;
        return 0;
    }
    playedMotion(player)->speed = 1.0f;
    player->lookParts = 3;
    if (missTime >= 0.4f)
        return PlayerDummy_create();
    return 0;
}

/* Sets when the player stumbles, flinches and speaks after a miss. With CATCH_16 and CATCH_17 there is no stumbling. */
inline void NetCatch::beginMiss()
{
    PlayerBody *player = this->body;
    if (targetsOf(player)->kind - CATCH_16 < 2U) {
        player->setRiseSpeed(-40.0f);
        updatesToFlinch = 10.0f;
        updatesToMiss = 9999;
    } else {
        PlayerBody_startSlide(player, 0.4f);
        if (inAir) {
            player->setRiseSpeed(78.0f);
            player->air = AIR_JUMP;
        } else {
            PlayerBody_startSlide(player, -156.0f);
        }
        updatesToFlinch = 99999.0f;
        updatesToMiss = (s32)(game_pictureRate * 0.9f);
    }
    player->lookParts = 0;
    PlayerFace_setMood(&player->face, 10);
    updatesToVoice = (f32)(s32)(randomRange(0.15f, 0.4f) * game_pictureRate);
}

/* Random numbers. The Japanese version draws them in place, as randomRange() does, but reads the drawn number by a call here. */
#ifdef VERSION_SCPS_15096
extern "C" f32 simd_getX(Vector v);     /* the x of a vector */
/* matching device: one more step behind the smaller number, so that the length is loaded before the random range is applied. */
static inline f32 missLesser(f32 a, f32 b)
{
    f32 result = lesser(a, b);
    asm("" : "+f"(result));
    return result;
}
static inline f32 numberPart() { return simd_getX(RANDOM_DRAW()); }
static inline f32 numberBetween(f32 low, f32 high) { return partOfRange(low, high, numberPart()); }
static inline f32 numberUpTo(f32 high) { return numberPart() * high; }
#else
static inline f32 numberBetween(f32 low, f32 high) { return Random_float(&gameRandom, low, high); }
#define numberUpTo(high) Random_float(&gameRandom, 0.0f, high)
#define missLesser lesser
#endif

/* The direction along the ground from the player to a point. */
static inline Vector directionFrom(PlayerBody *player, const u128 &point)
{
    Vector place = (Vector)player->position();
    Vector way = subtract((Vector)point, place);
    return normalize((Vector)withY((u128)way, 0.0f));
}

/* One frame after a miss. After 0.05 seconds the player loses the balance: turns by up to 130 degrees (if `stumbles`, but not
 * after net_s_swing) and is pushed towards the place where the monkey was. Some time later the player says that it was a miss
 * (voice lines 17 to 20), and sometimes flinches, but not while walking away from that place. */
inline void NetCatch::updateMiss(u8 stumbles)
{
    /* matching device: the motion follows four reserved quadwords in the stack frame. */
    s128 reserve[4];
    PlainMotionClip clip;
    PlayerBody *player = this->body;
    CatchScene &scene = this->scene;
    if (--updatesToMiss == (s32)(game_pictureRate * 0.85f)) {
        if (stumbles) {
            if (targetsOf(player)->kind - CATCH_SWING >= 2) {
                f32 pitch = numberBetween(-30.0f * DEGREE, 10.0f * DEGREE);
                START_TWEEN_BY(missLesser, player->mover.tilt, 0.0f, pitch, 0.2f, easeInOutEarly);
                f32 angle = numberBetween(-130.0f * DEGREE, 130.0f * DEGREE);
                f32 from = player->mover.facingAngle.value;
                f32 yaw = net_wrapAngle(from + angle);
                f32 seconds = numberBetween(0.3f, 0.5f);
                START_TWEEN(player->mover.facingAngle, from, yaw, seconds, easeInOutEarly);
                f32 roll = numberBetween(-15.0f * DEGREE, 15.0f * DEGREE);
                START_TWEEN(player->mover.lean, 0.0f, roll, 0.3f, easeOut);
            }
            cameras_shake(-0.3f, 3.0f, 1.0f, 0.0f);
        }
        if (!inAir) {
            PlayerBody *hopper = this->body;
            f32 chance = numberUpTo(100.0f);
            hopper->lookParts = chance <= 75.0f ? (chance > 50.0f ? 3 : 0) : 1;
#ifdef VERSION_SCPS_15096
            /* The number is drawn, but the height stays at zero. */
            numberPart();
            f32 height = 0.0f;
#else
            f32 height = numberBetween(0.0f, 0.0f);
#endif
            f32 seconds = numberBetween(0.2f, 0.3f);
            hopper->mover.pivot = simd_Vector_make(0.0f, 9.0f, 0.0f, 0.0f);
            START_TWEEN(hopper->mover.offset.height, 0.0f, height, seconds, easeBump);
            PlayerEffects_playSoundAtBody(&hopper->effects, "COM2_PC_Jump_Stone");
            f32 distance = randomRange(-3.0f, 10.0f);
            PlayerBody_startPush(player, directionFrom(player, scene.targetPosition), easeInOutEarly, distance, 0.3f);
            CatchList *targets = targetsOf(this->body);
            /* The more, the more rarely the player flinches. */
            f32 calm = targets->items[targets->current]->unknown_68 * 0.8f + 0.5f;
            if (calm < numberUpTo(1.0f))
                updatesToFlinch = numberBetween(16.0f, 20.0f);
        }
        if (stumbles) {
            effects_playFocusLines();
            screenGhost_start(0.2f, 0.5f);
        }
    }
    if (PlayerBody_isInAir(player))
        PlayerBody_moveInAir(player);
    if (--updatesToFlinch == 0.0f) {
        if (!PlayerBody_hasInput(player, INPUT_MOVE)
            || xOf(dotVec((Vector)PlayerBody_getLeftDirection(player), directionFrom(player, scene.targetPosition))) >= 0.0f) {
            playerMotion_makeWhole(&clip, "dmg_s_zero");
            f32 rate = randomRange(1.0f, 2.0f);
            MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, 6, rate)->newest->tracks[0].once = 1;
            START_TWEEN(player->mover.offset.height, 0.0f, 3.0f, 0.3f, easeBump);
            PlayerFace_setMood(&player->face, 11);
        }
    }
    if (--updatesToVoice == 0.0f) {
        s32 lines[] = {17, 18, 19, 20};
        s32 line = lines[Random_int(&gameRandom, 0, 4)];
        if (rank == RANK_ESCAPES)
            PlayerEffects_sayWithEcho(&player->effects, line, 3, 0.2f);
        else
            PlayerEffects_say(&player->effects, line);
    }
}

/* Called by the camera in each frame of the success: it looks at the player from the front, turned by cameraYaw. */
inline void NetCatch::aimSuccess(FollowCamera *camera)
{
    camera->settings.lookRate = 0.1f;
    camera->settings.heightRate = 0.1f;
    camera->settings.lookRate2 = 0.4f;
    camera->settings.heightRate2 = 0.4f;
    camera->settings.flags &= ~CAMERA_FLAG_40;
    camera->settings.roll = scene.cameraRoll;
    PlayerBody *player = this->body;
    camera->settings.rollRate = 0.5f;
    WatchedTarget *subject = PlayerCameraTarget_get(player);
    Vector direction = (Vector)subject->getDirection();
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
    Vector back = subtract(zero, direction);
    HOLD_TWEEN(camera->yaw, wrapAngle(net_getAngle(zOf(back), xOf(back)) + scene.cameraYaw));
    CatchAction_setCameraDistance(this, camera);
}

/* The same during the release: the camera is at the height cameraLift. */
inline void NetCatch::aimRelease(FollowCamera *camera)
{
    f32 rate = 0.3f;
    camera->settings.lookRate = rate;
    camera->settings.lookRate2 = rate;
    camera->settings.heightRate = rate;
    camera->settings.heightRate2 = 0.05f;
    camera->settings.flags &= ~CAMERA_FLAG_40;
    camera->settings.height = scene.cameraLift;
    CatchAction_setCameraDistance(this, camera);
}

/* The same during the failure. If the monkey got away at the last moment, the camera looks from the height of the player,
 * otherwise from 15 units above. */
inline void NetCatch::aimFailure(FollowCamera *camera)
{
    CameraSettings &settings = camera->settings;
    CatchRank rank = this->rank;
    camera->settings.flags &= ~CAMERA_FLAG_40;
    CatchScene &scene = this->scene;
    if (rank == RANK_ESCAPES) {
        f32 zero = 0.0f;
        PlayerBody *player = this->body;
        Vector way = subtract((Vector)player->position(), (Vector)this->scene.targetPosition);
        camera->settings.lookRate = zero;
        camera->settings.lookRate2 = zero;
        f32 height = yOf(way);
        camera->settings.lookHeight = -3.0f;
        camera->settings.heightRate2 = 0.05f;
        camera->settings.heightRate = zero;
        camera->settings.height = height - 5.0f;
    } else {
        camera->settings.heightRate = 0.1f;
        camera->settings.heightRate2 = 0.1f;
        camera->settings.height = 15.0f;
    }
    settings.roll = scene.cameraRoll;
    settings.rollRate = 0.5f;
    CatchAction_setCameraDistance(this, camera);
}

/* Lets smoke come from the net for 90 frames: from the rim, and with a count of 2 from the end of the bag as well. */
inline void Net::startSmoke(s32 count)
{
    for (s32 i = 0; i < count; i++) {
        EffectNumber effect;
        simd::Octaword name = Octaword_fromText(NET_SMOKE);
        const u128 *end = &bagEnd;
        effects_playAt(&effect, &name, bagEnd);
        (EffectNumber &)smoke[i] = effect;
        EffectHandle_playback(&smoke[i])->unknown_01 = true;
        EffectAnchor *anchor = EffectHandle_following(&smoke[i]);
        anchor->unknown_04 = 0;
        anchor->frames = 90;
        EffectAnchor *place = EffectHandle_following(&smoke[i]);
        const u128 *point = &rimRight;
        if (i != 0)
            point = end;
        place->position = point;
        EffectHandle_playback(&smoke[i])->unknown_04 = Random_int(&gameRandom, 0, 30);
    }
}

#endif
