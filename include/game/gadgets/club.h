#ifndef GAME_GADGETS_CLUB_H
#define GAME_GADGETS_CLUB_H

/*
 * The Stun Club: the club in the hand (Club), the three ways to swing it (ClubStandSwing, ClubJumpSwing, ClubLieSwing), a swing
 * for special attacks (ClubAttack), the state after a blow that was stopped (Reflected), and the gadget that lies on the ground
 * (LostGadget). docs/game/gadgets/club.md tells the whole story.
 *
 * The original names of the states are StandSwing, JumpSwing, LieSwing, ClubAttck and Reflected. The hands and the weapons of
 * the costumes have states with the names StandSwing, ... as well: hence the word Club in front. All other names are ours.
 */

#include "game/gadgets/camera.h"
#include "motion_time.h"
#include "random_range.h"

/* The club in the player's hand. */
struct Club : Gadget {
    TextureScroll beam;             /* 0x80: moves over the light of the club */
    HitSpheres spheres;             /* 0xC0: two, at both ends */
    s32 endJoints[2];               /* 0xD0: numbers of the bones jnt_shaft1 and jnt_shaft4 */
    f32 stretch;                    /* 0xD8: how much longer and thicker than normal the club is: 0 is normal */
    f32 stretchWanted;              /* 0xDC: stretch goes there */
    f32 stretchRate;                /* 0xE0: by this part of the way in each frame */
    WorldPoint ends[2];             /* 0xF0: both ends of the last attach */

    inline Club(PlayerBody *owner);
    inline virtual ~Club();
    virtual void onSelect();
    virtual void onDeselect();
    virtual void attach();
    inline virtual void onUpdate();
    inline virtual void setModelVisible(bool visible);

    void updateEnds();
    /* matching device: the constructor uses this for the member in front of spheres, because the compiler has to see its fields as
     * offsets from the club. */
    u32 clearBeam(f32 zero, u32 sphereCount)
    {
        beam.object = 0;
        beam.offset[0] = beam.offset[1] = zero;
        beam.speed[0] = beam.speed[1] = zero;
        beam.step[0] = beam.step[1] = zero;
        return sphereCount;
    }
    void stretchTo(f32 wanted, f32 rate)
    {
        stretchWanted = wanted;
        stretchRate = rate;
    }
    void setRadius(f32 radius)
    {
        spheres.spheres[0]->radius = radius;
        spheres.spheres[1]->radius = radius;
    }
};                                  /* 0x110 */

/* The club, or 0. */
extern "C" Club *theClub;

/* What the club hits. A hit that counts uses up one of the hits of the swing. */
struct ClubHit : GadgetHit {
    Swing *swing;                   /* 0x60: or 0 */

    ClubHit(PlayerBody *player, const FrameRange *range, s64 serial, f32 power, f32 radius,
            HitSphere *end = theClub->spheres.spheres[1], HitSphere *start = theClub->spheres.spheres[0])
        : GadgetHit(player, serial, power, range, start, end)
    {
        theClub->setRadius(radius);
    }
    inline virtual void onHit(s32 result);
};                                  /* 0x70 */

/* A swing while the player lies on the ground. */
struct ClubLieSwing : SwingAction {
    CameraHook *camera;             /* 0x168: while it exists the camera of the player is lower and nearer (PlayerLieDownCamera_create) */

    inline ClubLieSwing(PlayerBody *player);
    inline virtual ~ClubLieSwing();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
};                                  /* 0x170 */

/* A swing in the air. The club hits from frame 9 on; from frame 13 on its hits get smaller, and ten updates later they end. When
 * the player comes down a ClubStandSwing follows if the stick is still pushed. */
struct ClubJumpSwing : SwingAction {
    f32 radius;                     /* 0x168: of the hits */

    inline ClubJumpSwing(PlayerBody *player);
    inline virtual ~ClubJumpSwing();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
    inline virtual PlayerState *land();
};                                  /* 0x170 */

/* What a ClubStandSwing does. */
enum StandStage {
    STAND_SWINGS = 0,       /* one swing to the front, and a second one when a held stick is let go */
    STAND_WHIRL_WANTED = 1, /* the stick was moved to and fro at once: beginSwing begins with the whirl */
    STAND_WHIRLS = 2,       /* the player turns round and round with the club, as fast as the stick is turned */
    STAND_ENDS = 3          /* the stick was let go: the end of the whirl */
};

/* A swing on the ground. Turning the stick makes a whirl of it. */
struct ClubStandSwing : SwingAction {
    bool secondSwing;               /* 0x168: the swing back has begun */
    s32 whirlMotion;                /* 0x16C: which of the motions clb_s_roll1 to 4 plays, 0 to 3; -1: none yet */
    s32 strokes;                    /* 0x170: how often the stick was turned (rightTurned) since the swing got its serial */
    s32 stage;                      /* 0x174: StandStage */
    s32 whirlUpdates;               /* 0x178: since the whirl began */
    f32 whirlSpeed;                 /* 0x17C: radians per second */
    f32 whirlSide;                  /* 0x180: 1 or -1: to which side the stick is turned; 0: not known yet */
    s32 updatesToEnd;               /* 0x184: counts down while the stick is let go; at 0 the whirl ends */
    s32 updatesToTurn;              /* 0x188: counts down; at 0 whirlSide is taken from the stick again */
    s32 updatesToFast;              /* 0x18C: counts down at full speed; at 0 or below (also at the start) the fast motions play */
    s32 steadyUpdates;              /* 0x190: counts down while the stick is not turned; at 0 the whirl stops */

    inline ClubStandSwing(PlayerBody *player, u8 isHeld, u8 whirls);
    inline virtual ~ClubStandSwing();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();

    inline PlayerState *updateWhirl();
    inline void playWhirlMotion();
    inline void beginWhirl();
};                                  /* 0x1A0 */

/* What the club does during a special attack (PlayerHipDrop_begin, PlayerSomersault_leap). Frames are frames of the player's motion. */
struct ClubAttackPart {
    f32 from, to;                   /* the club hits between these frames */
    s32 frames;                     /* after so many frames it can hit the same enemy again; below 0: never */
    f32 radius;
    f32 power;
};

/* Lets the club hit while another state moves the player: it is the inner state of that one. */
struct ClubAttack : PlayerState {
    PlayerState *(ClubAttack::*phase)(); /* 0x2C */
    ClubAttackPart part;            /* 0x34 */
    Trail trail;                    /* 0x50 */
    s32 updatesToSerial;            /* 0xB0: counts down; at 0 the hits get a new serial */
    s64 serial;                     /* 0xB8 */

    inline ClubAttack(PlayerBody *player, const ClubAttackPart &what) NOT_INLINED;
    inline virtual ~ClubAttack();
    inline virtual void preDraw();
    inline virtual PlayerState *update();

    inline PlayerState *run();
};                                  /* 0xC0 */

/* A blow was stopped, by a wall or by an enemy whom it does not hurt: the player is thrown back. */
struct Reflected : PlayerState {
    PlayerState *(Reflected::*phase)(); /* 0x2C */
    s32 updatesLeft;                /* 0x34 */
    u128 offset;                    /* 0x40: PlayerBody::mover.shift in every frame */

    Reflected(PlayerBody *player, f32 seconds);
    inline virtual ~Reflected();
    inline virtual PlayerState *update();

    inline PlayerState *begin();
    inline PlayerState *run();
};                                  /* 0x50 */

/* matching device: the two names of the model with their place on the stack, and a class between ModelHolder and LostGadget that
 * takes them. */
struct LostModelNames {
    simd::Octaword unused[2];
    simd::Octaword model, otherModel;

    LostModelNames(s32 which);
};

struct LostModel : ModelHolder {
    LostModel(const LostModelNames &names) : ModelHolder(names.model, names.otherModel, 0) {}
    virtual ~LostModel();           /* the one of ModelHolder */
    virtual void preDraw();
};

/*
 * The club or the net that lies on the ground, because the player or a monkey let it fall. The player has it back by
 * coming near. The table of values of the stage (getStageValues) knows where it lies, so that it is still there when the player
 * comes back to this stage; the keys are texts such as drop_net_position.
 */
struct LostGadget : LostModel {
    simd::Octaword areaKey;         /* 0x70: drop_%s_area */
    simd::Octaword positionKey;     /* 0x90: drop_%s_position */
    Player *owner;                  /* 0xB0: whose gadget it is */
    s32 which;                      /* 0xB4: LOST_CLUB or LOST_NET */
    f32 age;                        /* 0xB8: seconds */
    u128 start, end;                /* 0xC0: of its flight */
    EffectHandle glow;              /* 0xE0: the effect that shows where it is */

    LostGadget(Player *loser, s32 number);
    virtual ~LostGadget();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
    virtual void virtual_18();

    bool throwTo(u128 from, u128 to, bool liesAlready, bool anywhere);
    s32 findPlace(u128 from, u128 to);
    u128 getPosition() const;
    u128 getEnd() const;
};                                  /* 0xF0 */

/* The polygons on which monkeys walk. */
struct WalkArea;
struct WalkPolygon;

/* A value for the table of the stage. */
struct StageValue : simd::Octaword {
    StageValue(u128 first, u128 second)
    {
        lo = first;
        hi = second;
    }
};

/* Values with names that a stage keeps when the player leaves it. */
struct StageValues {
    inline void set(const simd::Octaword &key, const simd::Octaword &value);
};

extern "C" {
const char *gadget_getKindName(u32 kind);
void gadget_playPopSound(GadgetModel *model);
Club *Club_create(PlayerBody *player);
PlayerState *club_createSwing(const PlayerState *state);
ClubStandSwing *ClubStandSwing_create(PlayerBody *player, u8 held, u8 whirls);
ClubHit *ClubHit_create(PlayerBody *player, Swing *swing, const FrameRange *range, s64 serial, f32 power, f32 radius);
ClubAttack *ClubAttack_create(PlayerBody *player, const ClubAttackPart &part);
Reflected *Reflected_create(PlayerBody *player, f32 seconds);
simd::Octaword lostGadget_getAreaKey(s32 which);
simd::Octaword lostGadget_getMonkeyKey(s32 which);

int sprintf(char *out, const char *format, ...);

extern s32 game_tvSystem;                      /* 1: the picture has 50 frames per second */
extern const char *const D_006971A8[];      /* texts by GadgetKind */
extern struct WalkMap *navGraphs;          /* all walk areas of the stage */

CameraHook *PlayerLieDownCamera_create(PlayerBody *);
const char *player_getTrailEffect();                /* the trail of the club: fx_pl_com_blueblur, with the girl fx_pl_com_pinkblur */
const char *club_getLostEffect();                /* fx_ape_emotion_getbclub, with the girl fx_ape_emotion_getgclub */
s32 colorFlash_getWhiteKeys();
void boss_ColorFlash_start(void *source, s32 sound, f32 volume, f32 pitch);
void Swing_renewSerial(Swing *);                /* gives the swing a new serial, so that it can hit the same enemy again */
void Trail_setEnds(Trail *, u128 start, u128 end);
void Trail_destruct(Trail *);                /* ends the effect */
void Trail_startAtFrame(Trail *, f32 frame);     /* starts the effect when its frame is reached */
void PlayerBody_turnToRight(PlayerBody *, f32 speed); /* turns to where the right stick points to; radians per second */
f32 AngleTween_turn(AngleTween *, f32 speed, f32 low, f32 high); /* turns by one frame, within these limits */

/* Enters something into the list of this frame in which the Monkey Radar looks (Radar::search): a TargetKind. */
void transmitters_add(s32 kind, const simd::Octaword *name, const Matrix *place);
s32 PlayerBody_pickUpGadget(PlayerBody *, s32 which); /* the player takes the lost gadget */
s32 droppedGadget_getGadget(s32 which);     /* its GadgetKind */
StageValues *getStageValues();
void Variables_setText(StageValues *, const simd::Octaword *key, const simd::Octaword *value);

/* The body of a lost gadget: spheres, and the way it flies */
PointTween *FallingBody_getPath(void *body);
void FallingBody_addSphere(void *body, Vector center, f32 radius);
void FallingBody_setPivot(void *body, Vector center);
void FallingBody_setWeight(void *body, f32 value);
void FallingBody_setRightTurns(void *body, f32 value);
void FallingBody_turnAtRandom(void *body, f32 turns);          /* turns around some axis in the air */
/* A throw: seconds, height of the arc; probe: how far below the end a floor is looked for. */
void FallingBody_throwTo(void *body, u128 from, u128 to, f32 seconds, f32 height, f32 probe);
u128 VectorTween_getValueAt(const VectorTween *, f32 time); /* the value at some time */
f32 Tween_getValueAt(const Tween *, f32 time);

WalkArea *NavGraph_findTriangle(struct WalkMap *, u128 point);  /* the one that contains the point */
u128 NavTriangle_getCentre(WalkArea *);             /* its middle */
/* Goes from a point straight on over the polygons and returns how far it came, and the last polygon. */
u128 navTriangle_followLine(WalkArea *, u128 from, u128 to, WalkPolygon **last);
u128 NavTriangle_getCorner(WalkPolygon *, s32 corner);
}

inline void StageValues::set(const simd::Octaword &key, const simd::Octaword &value)
{
    Variables_setText(this, &key, &value);
}

/* The rest of this file is the functions that the original had inside the classes. */

/* matching device: a name of 32 bytes in a small function of its own, so that it lies in front of the numbers of the function that
 * uses it. Shorter names use NAME16 (player.h). */
#define NAME_32(function, characters) \
    static inline const Name32 &function() \
    { \
        static const Name32 constant = {characters}; \
        return constant; \
    }

/* ---- The state after a blow that was stopped ---- */

inline Reflected::~Reflected() {}

/* ---- Club ---- */

/* The number of a bone. The name goes to the function as a copy. */
static inline s32 findBone(Animator *animator, const Name32 &constant)
{
    /* matching device: as characters the copy keeps its place behind the store of theClub. */
    union {
        char text[32];
        u128 half[2];
    } bone;
    const u128 *half = &constant.name.lo;
    u128 lo = half[0], hi = half[1];
    bone.half[0] = lo;
    bone.half[1] = hi;
    return Animator_findNode(animator, (const simd::Octaword *)&bone);
}

NAME_32(handleBone, "jnt_shaft1")
NAME_32(tipBone, "jnt_shaft4")
NAME_32(beamTexture, "sortOn__clb_beam")

/* The light on the club moves in steps of half its texture, a quarter in each frame. */
inline Club::Club(PlayerBody *owner) : Gadget(gadget_getModelName("clb"), owner, GADGET_CLUB), spheres(clearBeam(popSize, 2))
{
    simd::Octaword unused; /* matching device: the original had a second name here */
    /* matching device: a store through a pointer. */
    Club **current = &theClub;
    *current = this;
    Animator *animator = model->object->animator;
    endJoints[0] = findBone(animator, handleBone());
    endJoints[1] = findBone(animator, tipBone());
    const u128 *half = &beamTexture().name.lo;
    u128 lo = half[0], hi = half[1];
    beam.texture.lo = lo;
    beam.texture.hi = hi;
    beam.object = model->object;
    beam.speed[1] = 0.25f;
    beam.step[1] = 0.5f;
}

inline Club::~Club()
{
    theClub = 0;
}

/* Once per frame while the club is in the hand. */
inline void Club::onUpdate()
{
    stretch += (stretchWanted - stretch) * stretchRate;
    TextureScroll_update(&beam);
}

inline void Club::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
}

static inline bool hitCounts(s32 result) { return result == 1; }

inline void ClubHit::onHit(s32 result)
{
    if (hitCounts(result) && swing)
        swing->hitsLeft--;
}

/* ---- The swings ---- */

/* The club gets its normal size back when a swing is over. */
static inline void shrinkClub(f32 rate)
{
    if (theClub)
        theClub->stretchTo(0.0f, rate);
}

/* Starts a motion and lets it blend from the last one. */
static inline MotionPlayer *playMotion(MotionPlayer *motions, const PlainMotionClip *clip, s32 blendFrames, f32 rate)
{
    MotionPlayer *playing = MotionPlayer_queueMotion(motions, clip, blendFrames, rate);
    playing->newest->tracks[0].once = 1;
    return playing;
}

/* The club stands for its hits itself (updateSwing), so hitFrom stays -1. */
inline ClubStandSwing::ClubStandSwing(PlayerBody *player, u8 isHeld, u8 whirls)
    : SwingAction(NAME16("StandSwing"), player)
{
    Swing *whole = &swing;
    swing.brake = 2.0f;
    updatesToEnd = 0;
    updatesToTurn = 0;
    swing.power = costumeRow()->damageStand[0];
    swing.hitPoints = theClub->spheres.spheres;
    updatesToFast = 0;
    swing.hitFrom = -1.0f;
    swing.hitsLeft = 1;
    swing.hitTo = 0.0f;
    swing.hitsPerSwing = 1;
    const char *sound;
    if (isHeld) {
        sound = 0;
    } else {
        sound = "Mech_MECHBO_Swing";
        asm volatile(""); /* matching device: keeps the two ways apart */
    }
    whole->voice = 3;
    whole->sound = sound;
    whole->trail.effect = player_getTrailEffect();
    whole->trail.startFrame = 7.0f;
    whole->trail.started = false;
    whole->trail.duration = -1.0f;
    whole->trail.width = 0.1f;
    whole->trailLine = &theClub->ends[0].position;
    if (isHeld)
        whole->holdState = HOLD_WAITS;
    else
        whole->noticeReach = 1;
    stage = whirls != 0;
}

/* The camera goes back. */
inline ClubLieSwing::~ClubLieSwing()
{
    shrinkClub(0.4f);
    PlayerBody_holdChain(body, 0, 0);
    delete camera;
}

/* Plays clb_s_lie from frame 4 on; the club gets 30 % longer. */
inline void ClubLieSwing::beginSwing()
{
    PlayerBody *player = this->body;
    theClub->stretchTo(0.3f, 0.4f);
    PlainMotionClip clip;
    PlainMotionPart part;
    MotionPart_constructFromFrame(&part, 1.0f, 4.0f);
    playerMotion_make(&clip, "clb_s_lie", &part);
    playMotion(PlayerBody_getMotionPlayer(player), &clip, 3, 1.0f);
    if (!player_getCharacter())
        PlayerBody_holdChain(player, 0, 1);
}

/* The swing ends when the club is no longer in the hand. */
inline PlayerState *ClubLieSwing::updateSwing()
{
    if (body->costume->gadget != GADGET_CLUB)
        return playerState_createResting(body, 6, 1);
    theClub->setRadius(8.0f);
    return 0;
}

/* The club gets its normal size back. */
inline ClubJumpSwing::~ClubJumpSwing()
{
    shrinkClub(0.4f);
}

/* Plays jp1_s_atk: from frame 4 on and at 70 % of its speed while the player still goes up, else from frame 1 on. */
inline void ClubJumpSwing::beginSwing()
{
    PlayerBody *player = this->body;
    PlainMotionClip clip;
    PlainMotionPart part;
    f32 rate, frame;
    player->action = ACTION_JUMP;
    if (player->mover.velocity.height.value > 0.4f) {
        rate = 0.7f;
        frame = 4.0f;
    } else {
        frame = 1.0f;
        rate = 1.0f;
    }
    MotionPart_constructFromFrame(&part, rate, frame);
    playerMotion_make(&clip, "jp1_s_atk", &part);
    playMotion(PlayerBody_getMotionPlayer(player), &clip, 2, 1.0f);
    radius = 8.0f;
}

/* The player is drawn 1.5 units higher. From frame 13 on the club and the radius of its hits get smaller, and in the end it hits
 * no more. */
inline PlayerState *ClubJumpSwing::updateSwing()
{
    PlayerBody *player = this->body;
    player->mover.shift = makeVecHighFirst(0.0f, 1.5f, 0.0f, 0.0f);
    PlayerState *next;
    if (player->costume->gadget != GADGET_CLUB) {
        next = playerState_createResting(player, 6, 0);
    } else {
        next = 0;
        if (PlayerBody_getMotionFrame(player) >= 13.0f) {
            radius -= 0.8f;
            if (radius <= 0.0f) {
                radius = 0.0f;
                swing.hitFrom = -1.0f;
            }
        }
        f32 largest = 8.0f;
        f32 part = radius / largest;
        theClub->stretchTo(part * 0.3f, 0.4f);
        theClub->setRadius(radius);
    }
    return next;
}

/* The player is down again: with the stick still pushed a ClubStandSwing follows. If it was not pushed anew, the club is down
 * already (held). */
inline PlayerState *ClubJumpSwing::land()
{
    PlayerBody *player = this->body;
    if (PlayerBody_getRightLength(player) >= 0.9f)
        return ClubStandSwing_create(player, (u8 &)swing.nextWanted == 0, 0);
    return 0;
}

/* ---- The special attack ---- */

inline ClubAttack::ClubAttack(PlayerBody *player, const ClubAttackPart &what)
    : PlayerState(NAME16("ClubAttck"), player), phase(&ClubAttack::run), part(what)
{
    updatesToSerial = updatesOf(1.4999989f);
    trail.effect = player_getTrailEffect();
    trail.startFrame = what.from;
    trail.duration = -1.0f;
    trail.started = false;
    trail.width = 0.1f;
}

/* The first call gives the hits a serial; with part.frames >= 0 a new one follows after so many frames, so that the same enemy can
 * be hit again. */
inline PlayerState *ClubAttack::run()
{
    PlayerBody *player = this->body;
    if (--updatesToSerial == 0) {
        serial = newSerial();
        if (part.frames >= 0) {
            updatesToSerial = (s32)((part.frames + 0.499999f) * game_pictureRate * 0.016666666f);
            player->stateFlags &= ~STATE_HAS_HIT;
        }
    }
    f32 frame = PlayerBody_getMotionFrame(player);
    FrameRange range;
    FrameRange_construct(&range, part.from, part.to);
    ClubHit *hit = ClubHit_create(player, 0, &range, serial, part.power, part.radius);
    hit->options |= HIT_IGNORES_WALLS;
    HitList_add(D_00697CF8, hit);
    theClub->setRadius(part.radius);
    Trail_startAtFrame(&trail, frame);
    return 0;
}

/* ---- The state after a blow that was stopped ---- */

inline PlayerState *Reflected::update()
{
    return (this->*phase)();
}

/* Pushes the player away from the point of the blow: on the ground with the motion clb_s_flp, in the air with the motion of the
 * swing running slowly backwards. */
inline PlayerState *Reflected::begin()
{
    PlayerBody *player = this->body;
    shrinkClub(0.4f);
    player->mover.facingAngle.start = player->mover.facingAngle.end = player->mover.facingAngle.value;
    /* matching device: the zeros of the times are stored as whole numbers. */
    (s32 &)player->mover.facingAngle.time = (s32 &)player->mover.facingAngle.duration = 0;
    PlayerFace_setMood(&player->face, 8);
    Vector point = (Vector)player->hitPoint;
    Vector place = (Vector)player->position();
    Vector way = (Vector)withY(asBits(subtract(place, point)), 0.0f);
    Vector squared = dotVec(way, way);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, squared, 1));
    Vector away = scale(way, inverse);
    if (!PlayerBody_isInAir(player)) {
        PlainMotionClip clip;
        PlainMotionPart part;
        player->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING;
        MotionPart_constructFromFrame(&part, 2.0f, 0.0f);
        playerMotion_make(&clip, "clb_s_flp", &part);
        playMotion(PlayerBody_getMotionPlayer(player), &clip, 3, 1.0f);
    } else {
        offset = makeVec(0.0f, 3.0f, 0.0f, 0.0f);
        player->stateFlags = STATE_NO_GADGET;
        playedMotion(player)->speed = -0.15f;
        MotionTrack *motion = playedMotion(player);
        motion->blendTotal = motion->blendLeft = 6;
    }
    PlayerBody_startPush(player, away, easeInOutEarly, 2.0f, 0.3f);
    PlayerEffects_playReflect(&player->effects, add(point, (Vector)makeVec(0.0f, 3.0f, 0.0f, 0.0f)), subtract(subtract(vf0, vf0), away), 1.0f);
    phase = &Reflected::run;
    return PlayerState_updateAll(this);
}

/* When the time is over the player may do something else; in the air only when the motion is over. */
inline PlayerState *Reflected::run()
{
    PlayerBody *player = this->body;
    PlayerState *next = 0;
    player->mover.shift = offset;
    if (--updatesLeft <= 0) {
        StateRequest request;
        request.flags = PlayerBody_isInAir(player) ? REQUEST_REST_AT_END
                                                   : REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP;
        request.frame = -1.0f;
        request.blendFrames = 8;
        next = playerState_createFromInput(player, request);
    }
    return next;
}

/* No effect. */
inline Trail::Trail()
{
    effect = 0;
    handle.index = -1;
    handle.serial = -1;
    started = false;
    startFrame = 0.0f;
    duration = 0.0f;
    width = 0.0f;
}

/* ---- The swing on the ground ---- */

/* The club gets its normal size back. */
inline ClubStandSwing::~ClubStandSwing()
{
    shrinkClub(0.6f);
}

/* matching device: a store through a restricted pointer is independent of the other fields of its type, so that the compiler can
 * put it elsewhere. */
template <class T>
static inline void setField(T &field, T value)
{
    T *__restrict__ place = &field;
    *place = value;
}

/* The swing becomes a whirl. */
inline void ClubStandSwing::beginWhirl()
{
    PlayerBody *player = this->body;
    swing.trail.started = false;
    player->stateFlags &= ~(STATE_NO_FALL | STATE_STAYS_ON_GROUND);
    whirlSpeed = 0.0f;
    whirlSide = 0.0f;
    whirlMotion = -1;
    strokes = 0;
    whirlUpdates = 0;
    steadyUpdates = 0;
    setField(stage, (s32)STAND_WHIRLS);
    updatesToEnd = (s32)(game_pictureRate * 6.4999986f * 0.016666666f);
    updatesToTurn = (s32)(game_pictureRate * 8.4999981f * 0.016666666f);
    holdAt(swing, -1.0f, -1.0f);
    setField(swing.nextFrame, -1.0f);
    swing.trail.startFrame = 0.0f;
    setField(player->lookParts, 0);
}

/* One of three beginnings: the whirl, if the stick is being turned; jp1_s_atk2, if the club is down already from a swing in the
 * air; else clb_s_swinga. When a swing follows another one the same motion runs from frame 3 to 5 at 35 % first, then on. */
inline void ClubStandSwing::beginSwing()
{
    PlainMotionClip back, first;
    PlainMotionPart part;
    PlainMotionClip before, after;
    PlayerBody *player = this->body;
    theClub->stretch = theClub->stretchWanted = 0.0f;
    if (stage == STAND_WHIRL_WANTED || swing.stickTurn != 0.0f) {
        beginWhirl();
    } else if (swing.holdState == HOLD_WAITS) {
        playerMotion_makeWhole(&back, "jp1_s_atk2");
        playMotion(PlayerBody_getMotionPlayer(player), &back, 0, 1.0f);
        player->lookParts = 3;
        holdAt(swing, 16.0f, -1.0f);
        swing.flags = SWING_TURNS_WITH_STICK;
        swing.holdUpdates = 7;
        swing.nextFrame = -1.0f;
        swing.dustFrame = 3.0f;
    } else {
        const char *name = "clb_s_swinga";
        if (!swing.step) {
            MotionPart_constructFromFrame(&part, 1.0f, 3.0f);
            playerMotion_make(&first, name, &part);
            /* matching device: keeps the arguments of the call above in order. */
            asm("");
            playMotion(PlayerBody_getMotionPlayer(player), &first, 4, 1.0f);
        } else {
            s32 frames = Random_int(&gameRandom, 0, 4) + 4;
            MotionPart_constructBetweenFrames(&part, 1.0f, 3.0f, 5.0f);
            playerMotion_make(&before, name, &part);
            MotionPart_constructFromFrame(&part, 1.0f, 6.0f);
            playerMotion_make(&after, name, &part);
            MotionPlayer *playing = playMotion(PlayerBody_getMotionPlayer(player), &before, frames, 0.35f);
            playMotion(playing, &after, frames, 1.0f);
        }
        secondSwing = false;
        swing.nextAction = REQUEST_REST_AT_END | REQUEST_JUMP | REQUEST_LIE;
        swing.cancelFrame = 22.0f;
        holdAt(swing, 29.0f, 20.0f);
        swing.holdUpdates = 1;
        setField(swing.nextFrame, 9.0f);
    }
}

/* The marks in the motion clb_s_swinga that show where the club hits, and between which frames each one is used. */
struct SwingMark {
    f32 from, to;
    const char *bone;
};

#ifdef VERSION_SCPS_15096
/* matching device: each field is addressed from its own column. */
#define MARK(field) ((&marks[0].field)[i * 3])

static inline __attribute__((always_inline)) void hitAtMarks(ClubStandSwing *self, PlayerBody *player, s64 serial, f32 power)
{
    const SwingMark marks[4] = {
        {8.1f, 9.0f, "mark_atk8"}, {9.1f, 10.0f, "mark_atk9"}, {10.1f, 11.0f, "mark_atk10"}, {11.1f, 12.0f, "mark_atk11"},
    };
    for (s32 i = 0; i < 4; i++) {
        FrameRange range;
        f32 radius = 0.0f;
        Swing *target = &self->swing;
        const FrameRange *when = &range;
        FrameRange_construct(&range, MARK(from), MARK(to));
        ClubHit *hit = new ClubHit(player, when, serial, power, radius);
        hit->swing = target;
        HitList *hits = D_00697CF8;
        hit->mark = MARK(bone);
        HitList_add(hits, hit);
    }
}
#undef MARK
#endif

/* The club hits at the four marks of the motion. If the stick is held the motion waits with the club down (HOLD_WAITS); letting it
 * go makes a second swing (HOLD_GOES_ON). Turning the stick after frame 10 makes a whirl. */
inline PlayerState *ClubStandSwing::updateSwing()
{
    PlayerBody *player = this->body;
    if (player->costume->gadget != GADGET_CLUB)
        return playerState_createResting(player, 6, 0);
    if (PlayerBody_getMotionFrame(player) >= 10.0f && stage == STAND_SWINGS && swing.stickTurn != 0.0f)
        beginWhirl();
    if (stage == STAND_WHIRLS)
        return updateWhirl();
    if (stage == STAND_ENDS) {
        if (PlayerBody_getMotionFrame(this->body) < 6.0f) {
            theClub->setRadius(4.0f);
            ClubHit *hit = ClubHit_create(this->body, &swing, 0, swing.serial, costumeRow()->damageSpecial[0], 4.0f);
            hit->options |= HIT_IGNORES_WALLS;
            HitList_add(D_00697CF8, hit);
        }
        swing.cancelFrame = 0.0f;
        swing.nextAction = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE;
        return 0;
    }
    if (swing.holdState == HOLD_WAITS) {
        theClub->stretchTo(0.0f, 0.4f);
        if (!isSliding(player))
            PlayerBody_slowDown(player, 0.0f);
    } else if (swing.holdState == HOLD_GOES_ON) {
        if (!secondSwing) {
            secondSwing = true;
            PlainMotionClip clip;
            PlainMotionPart part;
            MotionPart_constructFromFrame(&part, 1.5f, 12.0f);
            playerMotion_make(&clip, "clb_s_swingb", &part);
            playMotion(PlayerBody_getMotionPlayer(player), &clip, 4, 1.0f);
            swing.nextFrame = 0.0f;
            swing.cancelFrame = 5.0f;
            swing.nextAction = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
        }
    } else {
        if (swing.hitsLeft > 0) {
#ifdef VERSION_SCPS_15096
            hitAtMarks(this, player, swing.serial, costumeRow()->damageStand[0]);
#else
            s64 serial = swing.serial;
            f32 power = costumeRow()->damageStand[0];
            /* The second table is for a picture with 50 frames per second, where frames of the motion are left out. */
            static const SwingMark MARKS[4] = {
                {9.0f, 10.0f, "mark_atk8"}, {10.0f, 11.0f, "mark_atk9"}, {11.0f, 12.0f, "mark_atk10"}, {12.0f, 13.0f, "mark_atk11"},
            };
            static const SwingMark MARKS_50[4] = {
                {9.0f, 10.2f, "mark_atk8"}, {10.2f, 11.4f, "mark_atk9"}, {11.4f, 12.5f, "mark_atk10"}, {12.5f, 13.0f, "mark_atk11"},
            };
            const SwingMark *marks;
            if (game_tvSystem == 1)
                marks = MARKS_50;
            else
                marks = MARKS;
            for (s32 i = 0; i < 4; i++) {
                FrameRange range;
                f32 radius = 0.0f;
                Swing *target = &swing;
                const SwingMark *mark = (const SwingMark *)(i * sizeof(SwingMark) + (u32)marks);
                FrameRange_construct(&range, mark->from, mark->to);
                ClubHit *hit = new ClubHit(player, &range, serial, power, radius);
                hit->mark = mark->bone;
                HitList *hits = D_00697CF8;
                hit->swing = target;
                HitList_add(hits, hit);
            }
#endif
        }
        f32 frame = PlayerBody_getMotionFrame(player);
        f32 wanted = frame >= 11.0f && frame <= 16.0f ? 0.65f : 0.0f;
        theClub->stretchTo(wanted, 0.3f);
    }
    return 0;
}

/* The player turns after the stick, at most 26 radians (1500 degrees) per second, and can walk meanwhile. The club hits only in
 * the fast motions clb_s_roll3 and clb_s_roll4 (whirlMotion 2 and 3), one enemy at a time; every fourth turn of the stick makes
 * new hits possible. The whirl ends when the stick is let go for 6.5 frames. */
inline PlayerState *ClubStandSwing::updateWhirl()
{
    s32 moves = 0;
    s32 turns = 1;
    PlayerBody *player = this->body;
    Vector last = lastRightOf(player->sticks);
    Vector stick = (Vector)player->sticks->right;
    Vector same = dotVec(last, stick);
    f32 side = getY(cross(last, stick));
    f32 cosine = getX(same);

    if (PlayerBody_getRightLength(player) == 0.0f) {
        if (--updatesToEnd == 0) {
            const char *name = whirlMotion == 0 || whirlMotion == 2 ? "clb_s_r3end" : "clb_s_r4end";
            PlainMotionClip clip;
            playerMotion_makeWhole(&clip, name);
            playMotion(PlayerBody_getMotionPlayer(player), &clip, 8, 1.0f);
            if (whirlSide < 0.0f)
                player->stepPhase = SIDE_1;
            PlayerBody_startSlide(player, -156.0f);
            theClub->stretchTo(0.0f, 0.4f);
            stage = STAND_ENDS;
            return 0;
        }
    } else {
        updatesToEnd = updatesOf(6.4999986f);
        if (cosine > 0.999391f) {
            if (--steadyUpdates <= 0) {
                whirlSpeed = 0.0f;
                updatesToFast = updatesToTurn = updatesOf(8.499998f);
                PlayerBody_turnToRight(player, 6.2831845f);
                turns = 0;
            }
        } else {
            if (--updatesToTurn == 0 || whirlSide == 0.0f) {
                f32 *direction = &whirlSide;
                *direction = side < 0.0f ? -1.0f : 1.0f;
            }
            /* matching device: the length of the turn comes after the decision about the side. */
            f32 turn;
            asm("abs.s %0,%1" : "=f"(turn) : "f"(side));
            f32 change;
            asm("max.s %0,%1,%2" : "=f"(change) : "f"(turn * 17.453289f), "f"(0.0f));
            if (side < 0.0f)
                change = -change;
            f32 limit = 26.179935f;
            whirlSpeed = ((whirlSpeed + change) >? -limit) <? limit;
            if (__builtin_fabsf(whirlSpeed) >= limit)
                --updatesToFast;
            moves = PlayerBody_hasInput(player, INPUT_MOVE);
            player->stopTurning();
            steadyUpdates = 2;
        }
        playerCamera_findInterface()->virtual_1C(1);
    }

    if (turns)
        AngleTween_turn(&player->mover.facingAngle, whirlSpeed, -PI, PI);
    if (moves) {
        f32 speed = whirlSpeed;
        /* matching device: takes the length in the register of the third argument. */
        asm("abs.s %0,%0" : "+f"(speed));
        PlayerBody_accelerate(player, 3.0f, speed / 6.981316f * 4.8f);
    } else {
        PlayerBody_slowDown(player, 0.8f);
    }
    s32 one = 1; /* matching device: a variable, because the original has it before the call */
    playWhirlMotion();
    if (rightTurned(player->sticks) && player->hitStopFrames <= 0 && ++strokes >= 4) {
        strokes = 0;
        swing.noticeReach = 4;
        Swing_renewSerial(&swing);
        swing.hitsLeft = one;
        swing.hitsPerSwing = one;
        swing.trail.started = false;
        s32 flags = player->stateFlags;
        swing.trail.startFrame = 0.0f;
        player->stateFlags = flags & ~STATE_HAS_HIT;
        PlayerEffects_playSoundAtBody(&player->effects, "COM2_KazeKiri_D");
    }
    if (whirlUpdates >= 3 && (whirlMotion == 2 || whirlMotion == 3)) {
        Swing *whole = &swing;
        if (swing.hitsLeft > 0) {
            Club *club = theClub;
            club->stretchRate = club->stretchWanted = 0.4f;
            club->setRadius(4.0f);
            ClubHit *hit = ClubHit_create(this->body, whole, 0, swing.serial, costumeRow()->damageSpecial[0], 4.0f);
            hit->options |= HIT_IGNORES_WALLS;
            HitList_add(D_00697CF8, hit);
        }
    }
    ++whirlUpdates;
    return 0;
}

/* Plays the motion for the side to which the player turns: a slow or a fast one, see updatesToFast. Its speed follows the
 * speed of the whirl. */
inline void ClubStandSwing::playWhirlMotion()
{
    const char *motions[4] = {"clb_s_roll1", "clb_s_roll2", "clb_s_roll3", "clb_s_roll4"};
    PlayerBody *player = this->body;
    s32 motion = 1;
    s32 blendFrames = 4;
    if (!(whirlSide <= 0.0f))
        motion = 0;
    if (updatesToFast <= 0) {
        if (motion < 2) {
            motion += 2;
            blendFrames = 18;
        }
    } else if (motion >= 2) {
        motion -= 2;
        blendFrames = 30;
    }
    if (whirlMotion != motion) {
        PlainMotionClip clip;
        whirlMotion = motion;
        playerMotion_makeWhole(&clip, motions[motion]);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, blendFrames, 1.0f);
    }
    f32 rate = whirlSpeed;
    /* matching device: both lengths are taken in the same register. */
    asm("abs.s %0,%0" : "+f"(rate));
    rate /= 13.9626322f;
    asm("abs.s %0,%0" : "+f"(rate));
    playedMotion(player)->speed = rate;
}

/* ---- The special attack ---- */

/* The effect ends, and hits that wait are dropped. */
inline ClubAttack::~ClubAttack()
{
    Trail_destruct(&trail);
    HitList_deleteAll(D_00697CF8);
}

/* The trail follows the two ends of the club. */
inline void ClubAttack::preDraw()
{
    u128 end = theClub->spheres.spheres[1]->center;
    u128 start = theClub->spheres.spheres[0]->center;
    Trail_setEnds(&trail, start, end);
}

inline PlayerState *ClubAttack::update()
{
    return (this->*phase)();
}

#endif
