#ifndef GAME_PLAYER_COWBOY_H
#define GAME_PLAYER_COWBOY_H

/*
 * The costume of the cowboy ("cow"): two pistols (the girl has one), a rifle with a laser, and a hat.
 *
 *   right stick                  the pistols fire without an end, one shot every 8.5 frames, also while running and jumping; the
 *                                player moves on and turns only the upper body (CowboyAction::updateShots)
 *   the same, lying              CowboyLyingShoot ("LyingShoot"): one hand only
 *   right stick turned round     CowboyPowerShoot ("PowerShoot"): the rifle marks up to five enemies with the laser and fires one
 *                                shot at each when the stick rests
 *   R3                           CowboyPowerShoot with `catches`: one shot that catches a monkey
 *
 * How much a hit takes is not in costumeconfig.exdb but in the table of the shots (w_bullet.exdb), in the rows cowboy_bullet,
 * cowboy_laser and cowboy_laser_nolock. All frames are frames of 1/60 second.
 */

#include "motion_time.h"
#include "random_range.h"
#include "game/gadgets/slingshot.h"
#include "game/player/costume_base.h"
#include "game/player/matrix.h"
#include "game/player/stick_counter.h"
#include "voice_line.h"

struct CowboyCostume;

enum { MUZZLE_RIGHT, MUZZLE_LEFT, MUZZLE_RIFLE };

/* The three guns. The model of the gadget is the pistol in the right hand. */
struct CowboyGuns : Gadget {
    GadgetModel leftPistol;               /* 0x80: only the boy has it */
    GadgetModel rifle;                    /* 0xB4: on the boy's back until it is used; the girl holds it in the left hand */
    WorldPoint muzzles[3];          /* 0xF0: the ends of the barrels: right pistol, left pistol, rifle */
    bool rifleInHand;               /* 0x120: the boy holds the rifle, and the pistols are not seen */

    inline CowboyGuns(PlayerBody *owner);
    inline virtual ~CowboyGuns();
    virtual void virtual_18() {}
    virtual void onSelect() {}
    virtual void onDeselect() {}
    virtual void attach();
    virtual void onInteract() {}
    virtual void onUpdate();
    virtual void setModelVisible(bool visible);
};                                  /* 0x130 */

/* The girl's hat. As long as it has no body it sits on her head; then it flies and stays where it falls. */
struct CowboyHat : ModelHolder {
    u8 unknown_6C[0x34];
    CowboyCostume *cowboy;          /* 0xA0 */
    u8 unknown_A4[0xC];

    inline CowboyHat(CowboyCostume *costume);
    virtual void virtual_18();
};                                  /* 0xB0 */

/* The models that belong to the costume. */
struct CowboyModels {
    ModelHolder *body;
    CowboyHat *hat;                 /* 0 for the boy */
    ModelHolder *others[4];         /* never used */

    inline CowboyModels() NOT_INLINED;
    inline ~CowboyModels() NOT_INLINED;
};

/* A list of enemies that a weapon aims at, as lock_on.cpp makes it. */
struct LockList : AimList {
    LockList(s32 most) : AimList(most) {}
    virtual ~LockList() {}
};

/* How high the player aims: which of three motions the arms have. */
enum CowboyStance {
    STANCE_MIDDLE = 0,              /* "sht_w_fm" */
    STANCE_UP = 1,                  /* "sht_w_ft": more than 0.3 upwards */
    STANCE_DOWN = 2                 /* "sht_w_fb": more than 0.3 downwards */
};

/* To which side of the body the arms point. */
enum CowboySide {
    SIDE_NONE = -1,                 /* the player does not shoot */
    SIDE_FRONT = 0,                 /* not more than 20 degrees away from where the player looks */
    SIDE_LEFT = 1,                  /* "sht_w_l?" */
    SIDE_RIGHT = 2                  /* "sht_w_r?" */
};

struct CowboyCostume : Costume {
    CowboyModels models;            /* 0x30 */
    LockList targets;               /* 0x48: of the pistols, at most 4 */
    StickCounter spin;              /* 0x60: how often the right stick has turned; five times ask for PowerShoot */
    u128 direction;                 /* 0xA0: where the player aims */
    s32 side;                       /* 0xB0: CowboySide */
    s32 stance;                     /* 0xB4: CowboyStance of the motion that plays */
    s32 nextStance;                 /* 0xB8: and of the last shot */
    f32 runAngle;                   /* 0xBC: of the way against the aim, radians */
    s32 run;                        /* 0xC0: 0 to 3: runs forwards, backwards, to the left or the right; -1: does not run */
    s32 hand;                       /* 0xC4: 0 the right pistol shoots next, 1 the left one */
    u8 usesBothHands;               /* 0xC8 */
    s32 updatesToRifle;             /* 0xCC: counts down; the rifle can be used again at 0 */
    s32 updatesToShot;              /* 0xD0: counts down; at 0 a pistol fires */
    f32 aimHeight;                  /* 0xD4: of the search for enemies above the player's place: 12, lying 6, with the rifle 10 */
    f32 rightTurns;                 /* 0xD8: always 0; nothing here reads it */

    inline CowboyCostume(PlayerBody *owner);
    inline virtual ~CowboyCostume();
    virtual void preDraw();
    virtual void update();

    void stopShooting();
    void findTargets(AimList *list, s32 kinds, s32 wanted, u8 clear, f32 height, f32 range);
    /* The cone moves with the player: what is no longer in it leaves the list, the best enemy comes first. The source is still in
     * src/vu0/0032/CowboyCostume_updateTargets.c, because it only matches when it is compiled as C. */
    void updateTargets(AimList *list, u8 clear);
    inline void throwHat() NOT_INLINED;
    StickCounter *getSpin() { return &spin; }
};                                  /* 0xE0 */

struct CowboyAction : CostumeAction {
    CowboyCostume *cowboy;          /* 0x38: the same as costume */

    CowboyAction(PlayerBody *owner, CowboyCostume *worn) : CostumeAction(owner, worn), cowboy((CowboyCostume *)costume) {}
    inline virtual ~CowboyAction();
    virtual void onPutOn();
    virtual PlayerState *chooseAttack();
    virtual s32 takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer);

    inline PlayerState *getAttack() NOT_INLINED;
    inline void updateMotions() NOT_INLINED;
    void updateShots();
    inline void fire(const u128 *muzzle, u128 aim) NOT_INLINED;
};                                  /* 0x40 */

/* Shoots while the player lies. The shots themselves come from CowboyAction::updateShots. */
struct CowboyLyingShoot : PlayerState {
    CowboyCostume *cowboy;          /* 0x2C */
    PlayerState *(CowboyLyingShoot::*step)(); /* 0x30: begin, then shoot */

    inline CowboyLyingShoot(CowboyCostume *worn);
    inline virtual ~CowboyLyingShoot();
    virtual PlayerState *update() { return (this->*step)(); }

    inline PlayerState *begin();
    inline PlayerState *shoot();
};                                  /* 0x40 */

/*
 * The rifle. Its steps: begin (the player stops and lifts the rifle), aim or aimCatch, recoil, recover. While the player aims, the
 * laser runs through the enemies in front of the player and marks them.
 */
struct CowboyPowerShoot : PlayerState {
    CowboyCostume *cowboy;          /* 0x2C */
    PlayerState *(CowboyPowerShoot::*step)(); /* 0x30 */
    HomingList targets;             /* 0x38: the marked enemies: at most 5, or 1 to catch */
    u8 catches;                     /* 0x54: the shot catches a monkey */
    bool charged;                   /* 0x55: the stick has made at least one whole turn during this action */
    u8 inAir;                       /* 0x56: it began in the air; nothing here reads it */
    s32 updatesToRifle;             /* 0x58: counts down; at 0 the rifle is seen. After the shot: at 0 it is on the back again */
    s32 updatesToFire;              /* 0x5C: counts down; from 0 on the shot that catches can be fired */
    s32 updatesToSearch;            /* 0x60: counts down; at 0 the next enemy is marked */
    s32 updatesToEnd;               /* 0x64: counts down while the stick rests; at 0 the shot is fired */
    f32 range;                      /* 0x68: how far the rifle reaches: 300 units, or 100 to catch */
    s32 laser;                      /* 0x6C: handle of the line of light that is drawn, 0: none */
    u128 laserFrom, laserTo;        /* 0x70 */

    inline CowboyPowerShoot(CowboyCostume *worn, u8 toCatch) NOT_INLINED;
    inline virtual ~CowboyPowerShoot();
    virtual void preDraw();
    virtual PlayerState *update();

    /* The rifle is lifted: from now on the shot that catches can be fired. */
    bool isLifted() { return --updatesToFire < 1; }
    PlayerState *begin();
    PlayerState *aim();
    PlayerState *aimCatch();
    inline PlayerState *aimOrFire(u8 fire, u8 aims, s32 kinds, ShotLauncher *launcher) NOT_INLINED;
    PlayerState *recoil();
    PlayerState *recover();
    void drawLaser();
};                                  /* 0x90 */

/* Makes the shot that catches: stands in for a ShotLauncher. */
struct CowboyCatchLauncher {
    CowboyCostume *cowboy;          /* 0x04 */
    u128 position;                  /* 0x10 */

    CowboyCatchLauncher(CowboyCostume *costume, const u128 &from)
    {
        cowboy = costume;
        position = from;
    }
    virtual void launch(Target *target);
};

struct ColorStep;               /* one step of a series of colors for the model */

/* The same functions as in the player's own headers, with other types of the arguments. */
void ModelHolder_runPreDraw(ModelHolder *) asm("ModelHolder_runPreDraw");          /* before it is drawn */
void ModelHolder_runUpdate(ModelHolder *) asm("ModelHolder_runUpdate");          /* its update */
s32 ModelNode_isShown(GadgetModel *) asm("ModelNode_isShown");                 /* is it visible? */
void ModelNode_update(GadgetModel *) asm("ModelNode_update");                /* its update */

extern "C" {
extern CowboyGuns *theCowboyGuns;           /* the guns, or 0 */
extern const f32 cowboyTurnLevels[3];       /* 1, 2, 3 */

PlayerState *CowboyLyingShoot_create(CowboyCostume *cowboy);
PlayerState *CowboyPowerShoot_create(CowboyCostume *cowboy, u8 toCatch);
CostumeAction *CowboyCostume_create(PlayerBody *player);
const ColorStep *getCowboyShotColors();

void PlayerCostume_addGirlsHair(Costume *, s32);        /* the chains of the girl's hair */
s32 StickCounter_getLevel(const StickCounter *);    /* the level that is reached, -1: none */
/* The player */
void PlayerBody_turnToRight(PlayerBody *, f32 speed);   /* turns to where the right stick points to; radians per second */
s32 PlayerBody_lookAt(PlayerBody *, u128 point);
void PlayerBody_readJoints(PlayerBody *);               /* the places of the joints after a bone was turned */
void PlayerBody_bounce(PlayerBody *, f32 rise);         /* throws the player up, and forwards at 12 units per second */
s32 PlayerBody_playsMotion(PlayerBody *, const char *name, s32);
MotionPlayer *MotionPlayer_clearQueue(MotionPlayer *);            /* only the motion of now is left; a new one can be blended with it */
void Heading_turnTo(u128 *facing, u128 direction, f32 speed);    /* turns to a direction; radians per second */
/* Thrown or knocked away things (falling_body.cpp) */
void FallingBody_addSphere(void *body, u128 center, f32 radius);        /* adds a sphere to its shape */
void FallingBody_setPivot(void *body, u128 point);                     /* the point around which it turns */
void FallingBody_setWeight(void *body, f32 weight);
void FallingBody_setRightTurns(void *body, f32 value);
void FallingBody_turnAtRandom(void *body, f32 angle);                      /* turns by this angle per frame around a random axis */
/* Flies from one point to another in so many seconds, with this height above them. */
void FallingBody_throwTo(void *body, u128 from, u128 to, f32 seconds, f32 height, f32 probe);
/* The model */
void gadget_playPopSound(GadgetModel *);                /* a flash of light on the model */
s32 ModelNode_findJoint(ModelNode *, const char *point);          /* number of a point of the model */
void boss_ColorFlash_start(void *colors, const ColorStep *steps, f32 speed, f32 strength);
/* Lists of enemies */
void AimList_updateRatings(AimList *, s128 tip, s128 direction, s32 clear);  /* gives the enemies the cone of now, drops what is out of it */
void AimList_sortPass(AimList *);              /* sorts it */
/* The laser */
s32 laserSightApi_create(u128 from, u128 to, u32, u32, s32, f32 width);
void laserSightApi_delete(s32 laser);            /* deletes it */
void laserSightApi_setEndsAndColors(s32 laser, u128 from, u128 to, u32 color, u32 color2);
void laserSightApi_draw(s32 laser);            /* its preDraw */
void laserSightApi_scrollTexture(s32 laser);            /* its update */
void PlayerEffects_startLoop(PlayerEffects *, const char *sound, s32 slot);   /* starts a sound that goes on */
/* Shots */
void BusterEntity_create(Costume *, u128 from, u128 direction, const char *effect, f32 speed, f32 size);  /* what catches a monkey */
void BusterEntity_stop(Costume *, s32 now);     /* takes it back */
void *Bullet_create(const simd::Octaword *name, const char *shot, s128 position, s128 direction, Entity *source);
}

/* The original name of an action. In the functions inside the classes it is written out once more. */
extern const Name16 LYING_SHOOT;

/* The rest of this file is the functions that the original had inside the classes. */

/* `place` with another height. matching device: signed integers and this order of the two halves. */
static inline s128 putHeight(s128 place, f32 height)
{
    s128 upper = m2c_ee_pcpyud(place, place);
    s128 lower;
    asm("pextlw %0,%1,%2" : "=r"(lower) : "r"(height), "r"(place));
    return m2c_ee_pcpyld(upper, lower);
}

/* matching device: the places are passed as integers of 128 bits, which orders the arguments. */
typedef void (*FindWall)(LineHit *result, s128 from, s128 to, s32, s32, s32);
typedef void (*StartEffect)(EffectNumber *result, const simd::Octaword *effect, s128 position, s128 size, s128 direction);

/* a + b. matching device: the result takes the register of the second one. */
static inline u128 addTo(Vector a, Vector b) { return (u128)__builtin_mips5900_vadd(15, a, b, b); }

/* A motion of the player from its first to its last frame. */
static inline MotionPlayer *startMotion(PlayerBody *player, const char *name, s32 blendFrames)
{
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, name);
    return MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, blendFrames, 1.0f);
}

inline CowboyGuns::~CowboyGuns()
{
    theCowboyGuns = 0;
}

inline void CowboyGuns::onUpdate()
{
    ModelNode_update(&leftPistol);
    ModelNode_update(&rifle);
}

/* matching device: the name is written directly to its place. */
typedef simd::Octaword (*FileNameMaker)(s32 costume, s32 part);

/* Four small spheres at the edge of the brim. */
inline void CowboyHat::virtual_18()
{
    void *falling = body;
    f32 radius = 3.0f;
    FallingBody_addSphere(falling, makeVecHighFirst(0.0f, 0.3f, -3.0f, 0.0f), 0.5f);
    FallingBody_addSphere(falling, makeVecHighFirst(0.0f, 0.2f, radius, 0.0f), 0.5f);
    FallingBody_addSphere(falling, makeVecHighFirst(-3.0f, 0.1f, 0.0f, 0.0f), 0.5f);
    FallingBody_addSphere(falling, makeVecHighFirst(radius, 0.4f, 0.0f, 0.0f), 0.5f);
    FallingBody_setPivot(falling, makeVecHighFirst(0.0f, 0.0f, 0.0f, 0.0f));
    FallingBody_setWeight(falling, 0.8f);
    FallingBody_setRightTurns(falling, radius);
    KEEP_LAST_CALL();
}

/* matching device: the number goes directly to the x of a register of the vector unit. */
static inline Vector inFirstLane(f32 number)
{
    Vector v;
    asm("qmtc2 %1,%0" : "=j"(v) : "r"(number));
    return v;
}

/* The girl's hat flies 8 units backwards in 1.2 seconds and falls. Nothing happens if it is gone already. */
inline void CowboyCostume::throwHat()
{
    if (player_getCharacter() == 1) {
        CowboyHat *hat = models.hat;
        void *falling = hat->body;
        /* matching device: the hat is in a0 before the branch. */
        register CowboyHat *thrown asm("a0") = hat;
        if (!falling) {
            PlayerBody *player = this->player;
            u128 from = player->joints[JOINT_BACK].position;
#ifdef VERSION_SCPS_15096
            Vector way = scale((Vector)player->mover.facing, -8.0f);
            u128 to = addTo((Vector)from, way);
#else
            /* matching device: the direction goes through s0 to the vector unit, before the number is there. */
            register s128 facing asm("s0") = (s128)player->mover.facing;
            asm("" : "+r"(facing));
            Vector direction = (Vector)facing;
            asm volatile("");
            Vector way = __builtin_mips5900_vmulbc(15, direction, inFirstLane(-8.0f), 1, direction);
            s128 to = (s128)__builtin_mips5900_vadd(15, (Vector)from, way, (Vector)from);
#endif
            ModelHolder_addMover(thrown);
            void *body = hat->body;
            FallingBody_throwTo(body, from, (u128)to, 1.2f, randomRange(15.0f, 22.0f), -50.0f);
            FallingBody_turnAtRandom(body, 1.0f);
            KEEP_LAST_CALL();
        }
    }
}

/* A shot to a marked monkey or, without one (0), to where the player looks. */
inline void CowboyCatchLauncher::launch(Target *target)
{
    Vector direction;
    if (!target) {
        direction = (Vector)cowboy->direction;
    } else {
        direction = normalize(subtract((Vector)target->aimPoint, (Vector)position));
    }
    BusterEntity_create(cowboy, position, (u128)direction, "fx_com_explosion_m", 100.0f, 1.0f);
    KEEP_LAST_CALL();
}

/* The laser goes out and the rifle is put away. The turns of the stick begin again at 0. */
inline CowboyPowerShoot::~CowboyPowerShoot()
{
    laserSightApi_delete(laser);
    laser = 0;
    PlayerEffects_stopLoop(&body->effects, 0);
    if (theCowboyGuns) {
        theCowboyGuns->rifleInHand = false;
        theCowboyGuns->setModelVisible(true);
    }
    if (catches)
        BusterEntity_stop(cowboy, false);
    cowboy->spin.value = 0.0f;
    cowboy->getSpin()->reset();
}

inline PlayerState *CowboyPowerShoot::update()
{
    AimList_update(&targets);
    if (laser)
        laserSightApi_scrollTexture(laser);
    return (this->*step)();
}

inline void CowboyPowerShoot::preDraw()
{
    AimList_preDraw(&targets);
    drawLaser();
}

/* The shot pushes the player back: 6 units and 6 more for each level of the turns that the stick makes now. */
inline PlayerState *CowboyPowerShoot::recoil()
{
    PlayerBody *player = this->body;
    s32 strength = StickCounter_getLevel(&cowboy->spin) + 2;
    Vector back;
    back = __builtin_mips5900_vsub(15, vf0, vf0, back);
    back = __builtin_mips5900_vsub(15, back, (Vector)player->mover.facing, back);
    PlayerBody_startPush(player, back, easeOut, strength * 6.0f, 0.2f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "bst_w_03");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    step = &CowboyPowerShoot::recover;
    updatesToRifle = updatesOf(34.499996f);
    return PlayerState_updateAll(this);
}

/* matching device: behind the numbers of `recover` the original has one of drawLaser, which is in a file of its own here. */
static const f32 laserMarkTime = 0.2f;

/* After 34.5 frames the pistols are back in the hands, from frame 36 on anything can follow. */
inline PlayerState *CowboyPowerShoot::recover()
{
    PlayerBody *player = this->body;
    if (--updatesToRifle == 0) {
        CowboyGuns *guns = theCowboyGuns;
        guns->rifleInHand = false;
        guns->setModelVisible(true);
    }
    StateRequest next;
    asm("# %0" : : "i"(&laserMarkTime)); /* matching device: keeps the number, see above. */
    next.flags = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE;
    f32 frame = 36.0f;
    next.frame = frame;
    next.blendFrames = 8;
    return playerState_createFromInput(player, next);
}

/* The hat is a part of the girl's model in this costume. */
inline CowboyHat::CowboyHat(CowboyCostume *costume)
    : ModelHolder(((FileNameMaker)playerFile_makePlayer)(COSTUME_COWBOY, (s32)"hat"), Octaword_fromText(""), 0), cowboy(costume)
{
}

inline CowboyLyingShoot::CowboyLyingShoot(CowboyCostume *worn)
    : PlayerState(LYING_SHOOT.name, worn->player), cowboy(worn), step(&CowboyLyingShoot::begin)
{
}

inline CowboyCostume::CowboyCostume(PlayerBody *owner)
    : Costume(owner, 1), targets(4)
{
    spin.value = 0.0f;
    spin.levels = 3;
    spin.levelStart = cowboyTurnLevels;
    spin.quietTime = 0.0f;
    spin.pushes = 0;
    spin.sincePush = 0.0f;
    spin.longestPause = game_pictureTime * 20.0f;
    spin.mode = 0;
    spin.direction = 0;
    spin.methods = &StickCounter_table;
    direction = 0;
    side = 0;
    stance = 0;
    nextStance = 0;
    runAngle = 0.0f;
    run = 0;
    hand = 0;
    usesBothHands = true;
    updatesToRifle = 0;
    updatesToShot = 0;
    simd::Octaword name;
    playerFile_makePlayer(&name, COSTUME_COWBOY, 0);
    simd::Octaword file = name;
    models.body = loadModel(&file);
    PlayerBody_setHold(owner, 1);
    gadgets.items[0] = new CowboyGuns(owner);
    if (player_getCharacter() == 1) {
        PlayerCostume_addGirlsHair(this, 0);
        models.hat = new CowboyHat(this);
    }
}

inline CowboyCostume::~CowboyCostume() {}

inline CowboyLyingShoot::~CowboyLyingShoot()
{
    cowboy->usesBothHands = true;
    cowboy->player->lying = false;
}

inline PlayerState *CowboyLyingShoot::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING | STATE_NO_GADGET;
    player->action = ACTION_LIE;
    player->lying = true;
    PlayerBody_startSlide(player, -156.0f);
    cowboy->stopShooting();
    startMotion(player, "lie_w_atk", 0);
    step = &CowboyLyingShoot::shoot;
    return PlayerState_updateAll(this);
}

/* The left stick turns the player, 300 degrees per second. Without the right stick the player just lies. */
inline PlayerState *CowboyLyingShoot::shoot()
{
    PlayerBody *player = this->body;
    if (!PlayerBody_hasInput(player, INPUT_AIM))
        return PlayerLieDown_create(player, true);
    PlayerBody_turnToLeft(player, 300.0f * DEGREE);
    cowboy->usesBothHands = false;
    CowboyCostume *cowboy = this->cowboy;
    cowboy->aimHeight = 6.0f;
    cowboy->direction = player->mover.facing;
    return 0;
}

extern const f32 D_0070A508, D_0070A50C;
static inline f32 rifleRange(u8 toCatch) { return !toCatch ? D_0070A508 : D_0070A50C; }

inline CowboyPowerShoot::CowboyPowerShoot(CowboyCostume *worn, u8 toCatch)
    : PlayerState(NAME16("PowerShoot"), worn->player), cowboy(worn), step(&CowboyPowerShoot::begin), targets(toCatch == 0 ? 5 : 1),
      catches(toCatch), charged(false), updatesToRifle(0), updatesToFire(0), updatesToSearch(0), updatesToEnd(0)
{
    /* matching device: storing through a pointer. */
    f32 *reach = &range;
    *reach = rifleRange(toCatch);
    laser = 0;
}

/* The player slides to a stop, in the air after a small jump. The rifle is seen after 7.5 frames (1.5 to catch), the first enemy
 * is marked after 5.5, and the shot can be fired after 23.5. */
inline PlayerState *CowboyPowerShoot::begin()
{
    PlayerBody *player = this->body;
    CowboyCostume *cowboy = this->cowboy;
    player->stateFlags = STATE_KEEPS_COSTUME | STATE_KEEPS_LANDING | STATE_NO_GADGET;
    player->action = ACTION_ATTACK;
    cowboy->spin.value = 0.0f;
    cowboy->getSpin()->reset();
    updatesToSearch = updatesOf(5.4999986f);
    PlayerBody_startSlide(player, -117.0f);
    s32 air = PlayerBody_isInAir(player);
    inAir = air;
    if (air)
        PlayerBody_bounce(player, 30.0f);
    PlainMotionClip first, second, whole;
    if (catches) {
        playerMotion_makeWhole(&first, "bst_w_01");
        playerMotion_makeWhole(&second, "bst_w_02");
        MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &first, 4, 1.0f);
        motions->newest->tracks[0].once = 1;
        MotionPlayer_queueMotion(motions, &second, 0, 1.0f);
        updatesToRifle = updatesOf(7.4999986f);
    } else {
        playerMotion_makeWhole(&whole, "atk_w_cnn01");
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &whole, 4, 1.0f);
        updatesToRifle = updatesOf(1.4999989f);
    }
    PlayerEffects_playSoundAtBody(&player->effects, "COM3_sword_nohit");
    updatesToEnd = updatesOf(20.499998f);
    updatesToFire = updatesOf(23.499998f);
    step = catches ? &CowboyPowerShoot::aimCatch : &CowboyPowerShoot::aim;
    return PlayerState_updateAll(this);
}

/* The power shot is fired when the stick has rested for 0.15 seconds after a turn, when it was not pushed for 20.5 frames, or
 * when five enemies are marked. The player can jump out of it. */
inline PlayerState *CowboyPowerShoot::aim()
{
    CowboyCostume *cowboy = this->cowboy;
    PlayerBody *player = this->body;
    StickCounter *spin = &cowboy->spin;
    if (StickCounter_getLevel(spin) >= 0)
        charged = true;
    bool rests = cowboy->spin.pushes == 0;
    if (rests)
        updatesToEnd--;
    else
        updatesToEnd = updatesOf(20.4999981f);
    StateRequest request;
    request.flags = REQUEST_JUMP;
    request.frame = -1.0f;
    request.blendFrames = 4;
    PlayerState *next = playerState_createFromInput(player, request);
    if (next)
        return next;
    bool fire = false;
    if (spin->quietTime >= 0.15f || (charged && rests) || updatesToEnd <= 0)
        fire = true;
    if (targets.count >= 5 && updatesToSearch == 1)
        fire = true;
    s32 none = targets.count == 0;
    const char *shot = none ? "cowboy_laser_nolock" : "cowboy_laser";
    bool homing = !none;
    Vector back = scale((Vector)player->mover.facing, -10.0f);
    u128 from = addTo((Vector)theCowboyGuns->muzzles[MUZZLE_RIFLE].position, back);
    if (player_getCharacter() == 1)
        from = addTo((Vector)from, (Vector)makeVec(0.0f, -5.0f, 0.0f, 0.0f));
    ShotLauncher launcher(from, this->cowboy->direction, shot, (LauncherShot)homing);
    return aimOrFire(fire, true, SEARCH_SHOOTABLE, &launcher);
}

/* To catch: after 23.5 frames the shot is fired as soon as R3 is let go. */
inline PlayerState *CowboyPowerShoot::aimCatch()
{
    bool fire = false;
    PlayerBody *player = this->body;
    bool ready = isLifted();
    if (ready)
        fire = !PlayerBody_hasInput(player, INPUT_R3_HELD);
    CowboyCatchLauncher launcher(cowboy, theCowboyGuns->muzzles[MUZZLE_RIFLE].position);
    return aimOrFire(fire, ready, SEARCH_MONKEYS, (ShotLauncher *)&launcher);
}

/* Turns the player, draws the laser along the way to the muzzle's front, marks an enemy every 8.5 frames, and fires when it is time.
 * The laser begins to be drawn once `aims` is true. After a shot the rifle cannot be used for 60.5 frames. */
inline PlayerState *CowboyPowerShoot::aimOrFire(u8 fire, u8 aims, s32 kinds, ShotLauncher *launcher)
{
    PlayerBody *player = this->body;
    if (--updatesToRifle == 0) {
        CowboyGuns *guns = theCowboyGuns;
        guns->rifleInHand = true;
        guns->setModelVisible(true);
    }
    if (!PlayerBody_hasInput(player, INPUT_MOVE)) {
        if (catches && targets.count > 0) {
            /* matching device: form the address of the list inside the branch, before the entry is read. */
            register HomingList *list asm("t6") = &targets;
            __asm__ volatile("" : "+r"(list));
            Target **items = list->items;
            Vector target = (Vector)items[0]->aimPoint;
            Vector place = (Vector)player->position();
            Vector way = subtract(target, place);
            Heading_turnTo(&player->mover.facing, (u128)way, 600.0f * DEGREE);
        } else {
            player->stopTurning();
        }
    } else {
        PlayerBody_turnToLeft(player, 200.0f * DEGREE);
    }
    if (!PlayerBody_isInAir(player) && !isSliding(player))
        PlayerBody_slowDown(player, 0.0f);
    if (aims) {
        CowboyCostume *cowboy = this->cowboy;
        Vector direction = (Vector)player->mover.facing;
        cowboy->direction = (u128)direction;
        cowboy->aimHeight = 10.0f;
        f32 reach = range;
        f32 margin = 15.0f;
        /* matching device: both numbers are there before the guns are read. */
        __asm__ volatile("" : "+f"(margin));
        u128 from = theCowboyGuns->muzzles[MUZZLE_RIFLE].position;
        Vector way = scale(direction, reach - margin);
        u128 to = addTo((Vector)from, way);
        if (!laser) {
            laser = laserSightApi_create(from, to, 0, 0, 4, 0.3f);
            PlayerEffects_startLoop(&this->body->effects, "COM3_terget_sreach", 0);
        }
        laserFrom = from;
        laserTo = to;
        if (--updatesToSearch == 0) {
            updatesToSearch = updatesOf(8.499998f);
            this->cowboy->findTargets(&targets, kinds, 1, false, 0.0f, range);
        }
        this->cowboy->updateTargets(&targets, catches);
    }
    if (!fire)
        return 0;
    if (targets.count > 0)
        HomingList_launchShots(&targets, launcher);
    else
        launcher->launch(0);
    updatesToSearch = updatesOf(0.499999f);
    /* matching device: one zero for the two vectors, kept across the calls. */
    register f32 zero asm("s4") = 0.0f;
    PlayerEffects *effects = &player->effects;
    PlayerEffects_playSoundAtBody(effects, "COM3_Rifle_Shoot");
    PlayerEffects_say(effects, !catches ? VOICE_LINE(45) : VOICE_LINE(44));
    f32 shake = 0.17f;
    if (!catches) {
        u128 place = theCowboyGuns->muzzles[MUZZLE_RIFLE].position;
        if (player_getCharacter() == 1) {
            /* matching device: the bits of -3.0f are loaded before the vector is packed. */
            register s32 down asm("t7") = 0xC0400000;
            Vector drop = (Vector)m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, zero), m2c_ee_ppacw_bits(down, zero));
            place = addTo((Vector)place, drop);
        }
        EffectNumber started;
        simd::Octaword name = Octaword_fromText("fx_com_explosion_m");
        u128 size = makeVecHighFirst(1.5f, 1.5f, 1.5f, zero);
        ((StartEffect)effects_playAlong)(&started, &name, (s128)place, (s128)size, (s128)player->mover.facing);
        shake = 0.3f;
    }
    cameras_shake(shake, 3.0f, 0.5f, 0.0f);
    /* matching device: the number is formed after the address of the strength. */
    s32 pattern = 11;
    __asm__("" : "+r"(pattern));
    PlayerEffects_vibrate(effects, pattern, 0.6f);
    cowboy->updatesToRifle = updatesOf(60.499996f);
    laserSightApi_delete(laser);
    laser = 0;
    PlayerEffects_stopLoop(&this->body->effects, 0);
    step = &CowboyPowerShoot::recoil;
    return PlayerState_updateAll(this);
}

/* The arms follow the body again. */
inline CowboyAction::~CowboyAction()
{
    PlayerBody_getMotion(body)->layers[1].active = false;
}

inline void CowboyAction::onPutOn()
{
    cowboy->selectGadget(0);
}

inline PlayerState *CowboyAction::chooseAttack()
{
    cowboy->getSpin()->update();
    return getAttack();
}

/* The rifle can be used: the last shot is long enough ago, the stick has turned five times, the player stands. */
static inline bool wantsPowerShoot(CowboyCostume *cowboy)
{
    bool wants = false;
    if (cowboy->updatesToRifle <= 0 && cowboy->spin.pushes >= 5 && !PlayerBody_isInAir(cowboy->player))
        wants = !(const u8 &)cowboy->player->lying;
    return wants;
}

/* Every frame. The arms shoot for themselves only in the five states Stand, Running, LieDown, Jump and Fall. */
inline PlayerState *CowboyAction::getAttack()
{
    PlayerBody *player = this->body;
    u128 now = inner->name;
    if (!(sameNameAsWord(now, NAME16("Stand")) || sameNameAsWord(now, NAME16("Running")) || sameNameAsWord(now, NAME16("LieDown"))
          || sameNameAsWord(now, NAME16("Jump")) || sameNameAsWord(now, NAME16("Fall"))))
        PlayerBody_getMotion(player)->layers[1].active = false;
    PlayerState *next = 0;
    if (!(player->stateFlags & STATE_NO_GADGET)) {
        cowboy->getSpin()->update();
        if (wantsPowerShoot(cowboy))
            next = CowboyPowerShoot_create(cowboy, false);
        else if (Costume_wantsToCatch(cowboy))
            next = CowboyPowerShoot_create(cowboy, true);
        else if (PlayerBody_hasInput(player, INPUT_AIM) && player->lying)
            next = CowboyLyingShoot_create(cowboy);
        else
            updateMotions();
        /* matching device: empty; the extra use gives `next` the lower saved register. */
        asm("" : "+r"(next));
        if (next)
            return next;
    }
    updateShots();
    return 0;
}

struct RunMotion {
    const char *name;
    f32 angle;                      /* of the way against the aim */

    RunMotion(const char *motion, f32 turn) : name(motion), angle(turn) {}
};

struct ShootMotion {
    const char *names[3];           /* CowboyStance */
    f32 unknown_0C;

    ShootMotion(const char *middle, const char *up, const char *down, f32 value)
    {
        names[0] = middle;
        names[1] = up;
        names[2] = down;
        unknown_0C = value;
    }
};

struct RunMotions { RunMotion runs[4]; };
struct ShootMotions { ShootMotion sides[3]; };

/* The same as MotionClip. matching device: with a type of its own it has its own place on the stack. */
struct LegClip { f32 words[12]; } __attribute__((aligned(16)));

/* Four rows, set to those of the empty matrix. */
struct TurnRows {
    u128 row[4];

    TurnRows() {}
    TurnRows &operator=(const TurnRows &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
        return *this;
    }
};

/* matching device: inlined always, so that its own matrix and its result have two places on the stack. */
static inline __attribute__((always_inline)) void turnAround(TurnRows &out, f32 angle)
{
    TurnRows m;
    Matrix_construct(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 xy = packPair(c, 0.0f);
    u128 zw = packPair(-s, 0.0f);
    u128 x = (u128)__builtin_mips5900_ppacw((VectorWords)zw, (VectorWords)xy);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    out = m;
}

static inline Vector turnedBy(const TurnRows &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, rowOf(m.row[0]), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[1]), v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[2]), v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[3]), v, 8, v);
}

/* The motion of running without a shot, 0: the action has its own one. */
static inline const char *startMotionOf(s32 action) { return action == ACTION_START_RUN ? "run_w_start" : 0; }
static inline const char *runMotionOf(s32 action) { return action == ACTION_RUN ? "run_w" : startMotionOf(action); }

/* The legs run where the left stick points to and the arms shoot where the right one points to: forwards, backwards or sideways.
 * Up to 20 degrees between the arms and the body are nothing; beyond that the arms have a motion for the side, and a player who
 * stands turns the body after them. */
inline void CowboyAction::updateMotions()
{
    PlayerBody *player = this->body;
    PlayerBody *owner;
    /* matching device: empty; with the three fields as operands the compiler orders the loads as in retail. */
    asm("" : "=r"(owner) : "0"(player), "m"(player->action), "m"(player->air), "m"(player->mover.facing));
    RunMotions runs = {{
        RunMotion("run_w_f", 0.0f),
        RunMotion("run_w_b", 180.0f * DEGREE),
        RunMotion("run_w_l", -90.0f * DEGREE),
        RunMotion("run_w_r", 90.0f * DEGREE),
    }};
    ShootMotions shots = {{
        ShootMotion("sht_w_fm", "sht_w_ft", "sht_w_fb", 0.0f),
        ShootMotion("sht_w_lm", "sht_w_lt", "sht_w_lb", 0.0f),
        ShootMotion("sht_w_rm", "sht_w_rt", "sht_w_rb", 0.0f),
    }};
    TurnRows turn;
    ModelMotion *motions = PlayerBody_getMotion(owner);
    if (!PlayerBody_hasInput(player, INPUT_MOVE))
        cowboy->run = -1;
    if (sameNameAsWord(inner->name, NAME16("LyingShoot")))
        return;
    const char *legs = 0;
    if (!PlayerBody_hasInput(player, INPUT_AIM)) {
        s32 action = player->action;
        cowboy->nextStance = STANCE_MIDDLE;
        cowboy->rightTurns = 0.0f;
        legs = runMotionOf(action);
    } else {
        CowboyCostume *aiming = cowboy;
        aiming->direction = PlayerBody_getRightDirection(player);
        aiming->aimHeight = 12.0f;
#ifndef VERSION_SCPS_15096
        if (player->action == ACTION_START_RUN)
            player->action = ACTION_RUN;
#endif
        s32 run = 0;
        if (!player->air && PlayerBody_hasInput(player, INPUT_MOVE)) {
            Vector way = (Vector)PlayerBody_getLeftDirection(player);
            Vector aim = (Vector)cowboy->direction;
            f32 along = dot(way, aim);
            if (__builtin_fabsf(along) < 0.5f) {
                run = 2;
                if (!(0.0f < getY(cross(way, aim))))
                    run = 3;
            } else if (along < 0.0f) {
                run = 1;
            }
            cowboy->run = run;
            legs = runs.runs[run].name;
        }
        f32 angle = runs.runs[run].angle;
        cowboy->runAngle = angle;
        turnAround(turn, angle);
        CowboyCostume *cowboy = this->cowboy;
        Vector arms = turnedBy(turn, (Vector)cowboy->direction);
        Vector facing = (Vector)player->mover.facing;
        f32 ahead = dot(arms, facing);
        s32 side = SIDE_FRONT;
        if (!(0.93969297f < ahead))
            side = getY(cross(arms, facing)) < 0.0f ? SIDE_LEFT : SIDE_RIGHT;
        bool changed = false;
        s32 blendFrames = 2;
        if (cowboy->side != side) {
            cowboy->side = side;
            changed = true;
        }
        if (cowboy->stance != cowboy->nextStance) {
            cowboy->stance = cowboy->nextStance;
            blendFrames = 20;
            changed = true;
        }
        if (changed) {
            Name32 name;
            /* matching device: written directly to its place. */
            ((void (*)(Name32 *, const char *))Octaword_fromText)(&name, shots.sides[cowboy->side].names[cowboy->stance]);
            PlainMotionClip motion;
            playerMotion_makeWhole(&motion, name.text);
            MotionPlayer_queueMotion(MotionPlayer_clearQueue(&motions->layers[1]), &motion, blendFrames, 1.5f);
            MotionTrack *track = motions->layers[1].current;
            track->time = motionTime(motionFrames(track->time) + 4.0f);
            this->cowboy->rightTurns = shots.sides[this->cowboy->side].unknown_0C;
        }
        if (ahead < 0.93969297f && (PlayerBody_isInAir(player) || !PlayerBody_hasInput(player, INPUT_MOVE)))
            PlayerBody_turnToRight(player, greater(0.93969297f - ahead, -1.0f) * (900.0f * DEGREE));
    }
    if (legs && !PlayerBody_playsMotion(player, legs, 0)) {
        LegClip motion;
        playerMotion_makeWhole((PlainMotionClip *)&motion, legs);
        MotionPlayer_queueMotion(MotionPlayer_clearQueue(motions->layers), (const PlainMotionClip *)&motion, 8, 1.0f);
    }
}

/* The y of v. matching device: without integers of 128 bits in between. */
static inline f32 heightIn(Vector v)
{
    f32 y;
    asm("sll %0,%1,0" : "=r"(y) : "r"((Vector)__builtin_mips5900_prot3w((VecWords)v)));
    return y;
}

/* v with a length of 1. */
static inline s128 directionOf(Vector v)
{
    Vector d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, d, 1));
    return (s128)__builtin_mips5900_vmulf(15, v, inverse, v);
}

/* One shot of a pistol. `aim`: its direction, of any length. If a wall stands between the player and the muzzle, the shot starts
 * between the player and the wall (not in the Japanese version). */
inline void CowboyAction::fire(const u128 *muzzle, u128 aim)
{
    s128 from = (s128)*muzzle;
#ifndef VERSION_SCPS_15096
    s128 end;
    /* matching device: empty; keeps the first place in a register of its own. */
    asm("" : "=r"(end) : "0"(from));
#endif
    s128 direction = directionOf((Vector)aim);
    s32 stance = STANCE_DOWN;
    /* matching device: one pointer is moved to the field and named, so that both use one register. */
    s32 *nextStance = (s32 *)cowboy;
    nextStance += 0xB8 / sizeof(s32);
    asm("" : : "r"(nextStance));
    f32 up = heightIn((Vector)direction);
    if (up <= 0.3f) {
        if (!(up < -0.3f))
            stance = STANCE_MIDDLE;
    } else {
        stance = STANCE_UP;
    }
    *nextStance = stance;
#ifndef VERSION_SCPS_15096
    PlayerBody *player = this->body;
    s128 base = putHeight((s128)player->mover.position.flat.value, player->mover.position.height.value);
    base = putHeight(base, heightIn((Vector)end));
    LineHit wall;
    ((FindWall)LineHit_construct)(&wall, base, end, 0, 0, 0);
    Vector inside = (Vector)base;
    f32 half = 0.5f;
    s128 halves;
    /* matching device: empty; the number as the vector unit takes it for vmulx. */
    asm("" : "=r"(halves) : "0"(half));
    Vector middle = __builtin_mips5900_vmulbc(15, inside, (Vector)halves, 1, inside);
    if (wall.found) {
        Vector point = (Vector)wall.point;
        /* matching device: an integer in between orders the registers of the vector unit. */
        s128 scaled = (s128)__builtin_mips5900_vmulbc(15, point, (Vector)halves, 1, point);
        middle = __builtin_mips5900_vadd(15, (Vector)scaled, middle, middle);
        from = (s128)middle;
    }
#endif
    const simd::Octaword *entityName = slingshot_getName();
    Bullet_create(entityName, "cowboy_bullet", from, direction, getPlayer());
    f32 size = randomRange(0.8f, 1.2f);
    /* matching device: arrays of one element and pointers keep both addresses in saved registers. */
    EffectNumber flashes[1] __attribute__((aligned(16)));
    simd::Octaword names[1];
    simd::Octaword *name = names;
    EffectNumber *flash = flashes;
    /* matching device: written directly to its place. */
    ((void (*)(simd::Octaword *, const char *))Octaword_fromText)(name, "fx_pl_cow_flash1");
    ((StartEffect)effects_playAlong)(flash, name, from, (s128)makeVecHighFirst(size, size, size, 0.0f), direction);
    EffectAnchor *anchor = EffectHandle_following(flash);
    anchor->unknown_04 = 0;
    anchor->frames = 99;
    EffectHandle_following(flash)->position = muzzle;
}

/* A hit of 5 or more throws the girl's hat off, in 39 of 100 cases. The hit itself goes on as usual. */
inline s32 CowboyAction::takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer)
{
    if (hit->power >= 5.0f && Random_int(&gameRandom, 0, 100) >= 61)
        cowboy->throwHat();
    return false;
}

inline CowboyModels::CowboyModels()
{
    ModelHolder **list = &body;
    for (u32 i = 0; i < 6; i++)
        list[i] = 0;
}

inline CowboyModels::~CowboyModels()
{
    ModelHolder **list = &body;
    s32 i = 6;
    do {
        s32 last = i - 1;
        /* matching device: the index comes first in the sum. */
        ModelHolder **model = (ModelHolder **)(last * 4 + (u32)list);
        if (*model) {
            delete *model;
            *model = 0;
        }
        i = last;
    } while (i != 0);
}

inline CowboyGuns::CowboyGuns(PlayerBody *owner)
    : Gadget(gadget_getModelName("cow_gun"), owner, GADGET_COSTUME), rifleInHand(false)
{
    theCowboyGuns = this;
    /* matching device: the names are written directly to their places. */
    simd::Octaword names[2];
    typedef void (*NameMaker)(simd::Octaword *, const char *);
    ((NameMaker)gadget_getModelName)(&names[0], "cow_gun");
    const char *rifleFile = "cow_cnn";
    ModelNode_load(&leftPistol, &names[0], &names[0], 1);
    ((NameMaker)gadget_getModelName)(&names[1], rifleFile);
    /* matching device: the two equal arguments are formed for themselves. */
    register simd::Octaword *file asm("a1") = &names[1];
    register simd::Octaword *clip asm("a2") = &names[1];
    __asm__("" : "+r"(clip) : "r"(file));
    ModelNode_load(&rifle, file, clip, 1);
}

#endif
