#ifndef GAME_GADGETS_SLINGSHOT_H
#define GAME_GADGETS_SLINGSHOT_H

/*
 * The Slingback Shooter (gadget 5) and the view through the player's eyes, the scope (L2), in which it is aimed.
 *
 *   Slingshot      the model in the hand, and the lists of what it aims at
 *   SlingAction    a state of one frame: the player stops and the scope opens
 *   ScopeView      the state in which the player stands and looks; the right stick pulls the band and shoots when it
 *                  is let go
 *   BulletEntity_sling_bomb    a bomb on its way
 *
 * L2 opens the same view with the other gadgets too (player_wantsScope); then it is only for looking around, and the right
 * stick zooms.
 * docs/game/gadgets/slingshot.md tells the whole story. "SlingAction", "ScopeView" and "sling_bomb" are original names.
 */

#include "game/gadgets/camera.h"

/* The ammunition: PelletKind, by what the shots do. */
enum AmmoKind {
    AMMO_STONE = PELLET_NORMAL,     /* "sling_normal": never runs out */
    AMMO_BOMB = PELLET_EXPLOSIVE,   /* "sling_bomb": explodes where it hits */
    AMMO_HOMING = PELLET_GUIDED,    /* "sling_homing": three missiles that fly to up to three enemies */
    AMMO_KINDS = 3
};

/* The enemies for homing shots, and the shots that are on their way to them. */
struct HomingList : AimList {
    u8 unknown_10[8];
    EntityHandle *shots;            /* 0x18: the missiles, as many as limit */

    HomingList(s32 most);
    virtual ~HomingList();
};

/* How the camera of the scope helps to aim. */
enum AimHelp {
    AIM_FREE = 0,                   /* the next time that the left stick rests, an enemy is looked for */
    AIM_HELPED = 1,                 /* that is done; the camera turns to the enemy if there was one */
    AIM_LET_GO = 2                  /* the stick has been moved again, but not far enough yet for AIM_FREE */
};

/* The slingshot in the player's hand. */
struct Slingshot : Gadget {
    HomingList targets;             /* 0x80: the enemies that are marked for homing shots, at most 3 */
    AimList helpTarget;             /* 0x9C: the one that the camera turns to */
    u128 unknown_B0;                /* only set to 0 */
    s32 aimHelp;                    /* 0xC0: AimHelp */

    /* matching device: the original calls this constructor. */
    inline Slingshot(PlayerBody *owner) __attribute__((noinline));
    inline virtual ~Slingshot();
    virtual void onSelect();
    virtual void onDeselect();
    inline virtual void attach();
    inline virtual void onUpdate();
    inline virtual void setModelVisible(bool visible);

    u128 getEye();
    void updateAimHelp();
    void findTargets(s32 wanted);
    void setAmmo(s32 kind);
    void nextAmmo();
    void collectTarget();
};                                  /* 0xD0 */

/* The part of the scope's camera that the gadgets use. */
struct ScopeControl {
    virtual FollowCamera *getCamera();
    virtual void setEyeHeight(f32 height);  /* above the player's place */
    virtual void turnTo(u128 point);        /* turns there within a short time; 0: ends that */
};

/* The player pushes the right stick with the slingshot in the hand: stops, and looks through the scope from this frame on. */
struct SlingAction : PlayerState {
    PlayerState *(SlingAction::*phase)(); /* 0x2C */

    inline SlingAction(PlayerBody *player);
    inline virtual ~SlingAction();
    inline virtual PlayerState *update();

    inline PlayerState *begin();
};                                  /* 0x40 */

/* The player stands still and looks with the left stick. */
struct ScopeView : PlayerState {
    PlayerState *(ScopeView::*phase)(); /* 0x2C */
    simd::Octaword lastCamera;      /* 0x40: name of the camera to which the picture goes back */
    bool withSlingshot;             /* 0x60: the slingshot was in the hand at the start */
    f32 time;                       /* 0x64: seconds */
    s32 pullUpdates;                /* 0x68: for so long the band has been pulled; a shot needs 5 updates */
    f32 eyeHeight;                  /* 0x6C: glides to the height for standing or crouching */
    Camera *camera;                 /* 0x70: the one of this view */
    s32 reloadUpdates;              /* 0x74: so long after a shot the band can be pulled again */
    f32 pull;                       /* 0x78: how far the band is pulled, 0 to 1 */
    s32 easeUpdates;                /* 0x7C: updates in which the stick went back, since it was last pushed further */

    inline ScopeView(PlayerBody *player);
    inline virtual ~ScopeView();
    inline virtual PlayerState *update();

    inline PlayerState *begin();
    inline PlayerState *look();
    inline PlayerState *updateSlingshot();
    inline void shoot();
};                                  /* 0x80 */

/*
 * An object that goes along with a shot (w_bullet.exdb) and is told what becomes of it. It makes the shot itself, with the
 * direction or, if there is a list, towards the first enemy of the list. The class belongs to the area weapons.
 */
struct BulletEntity : Entity {
    EntityHandle shot;              /* 0x58 */
    void *settings;                 /* 0x60: its line in w_bullet.exdb */
    u8 flags;                       /* 0x64: 1: it goes on after a shot has hit something */
    Vector direction;               /* 0x70 */

    BulletEntity(const char *name, AimList *list, u128 position, u128 direction);
    inline virtual ~BulletEntity() throw();
    virtual void preDraw();
    virtual void update();
    virtual void onTimeOver();                                      /* 0x2C: or something else than the two below */
    virtual void onHitWall(u128 movement, Vector normal);           /* 0x30 */
    virtual void onHitObject(Vector place, Vector direction);       /* 0x34 */
    virtual void onPreDraw();                                       /* 0x38 */
    virtual void onGone();                                          /* 0x3C: the shot does not exist any more */
};                                  /* 0x80 */

/* The bomb of the slingshot. */
struct BulletEntity_sling_bomb : BulletEntity {
    BulletEntity_sling_bomb(u128 position, u128 direction)
        : BulletEntity("sling_bomb", 0, position, direction)
    {
    }
    inline virtual ~BulletEntity_sling_bomb() throw();
    inline virtual void onHitObject(Vector place, Vector direction);
    inline virtual void onHitWall(u128 movement, Vector normal);

    void explode();
};

enum LauncherShot {
    SHOT_STRAIGHT = 0,              /* a bullet that flies straight on */
    SHOT_HOMING = 1                 /* a missile that follows its target */
};

/* Makes shots with a given name from a given place. The class belongs to the area weapons. */
struct ShotLauncher {
    u128 position, direction;       /* 0x10 */
    const char *name;               /* 0x30: line of the table of shots */
    LauncherShot kind;              /* 0x34 */

    ShotLauncher(u128 from, u128 towards, const char *shot, LauncherShot what)
        : position(from), direction(towards), name(shot), kind(what)
    {
    }
    /* One shot towards this target; without one (0) into the direction, but a missile then does not start. Returns the
     * shot or 0. */
    virtual Entity *launch(Target *target);
};

/* A vehicle that the player can drive. The class belongs to the area objects. */
struct Vehicle {
    u8 unknown_00[0x58];
    s32 state;                      /* 0x58: in state 0 L2 does nothing, not even the buzzer */
};

extern "C" {
/* The slingshot, or 0. */
extern Slingshot *theSlingshot;
/* The slingshot is the gadget in the hand. */
extern bool slingshotInHand;

Slingshot *Slingshot_create(PlayerBody *player);
PlayerState *slingshot_createAction(const PlayerState *state);
PlayerState *ScopeView_create(PlayerBody *player);
s32 player_wantsScope(PlayerBody *player);

/* How far the left stick is pushed, 0 to 1. */
extern f32 D_00649790;

/* The camera of the scope exists only while the view is open. */
Camera *ScopeCamera_create(Player *owner);                   /* makes it */
const simd::Octaword *scopeCamera_getName();                  /* its name */
ScopeControl *scopeCamera_findInterface();
Vector cameras_getEye();                                 /* where the present view is seen from */
u128 getCameraDirection();                                   /* and its direction, length 1 */

/* Ammunition in PlayerStatus: pellet ("ammo_type"), pellets ("ammo_count") and pelletsMax ("ammo_max", 9 in a new game) */
s32 player_getPellet();                                 /* the chosen kind */
void player_setPellet(s32 kind);
s32 player_getPellets(s32 kind);                        /* how many are left; always 1 for kind 0 */
void player_addPellets(s32 kind, s32 change);           /* adds; nothing for kind 0 */

/* Lists of enemies */
s32 AimList_findTargets(AimList *, const SearchCone *, s32 wanted, u8 clear);     /* searches; returns how many are new */
Target *AimList_choose(AimList *, s32 which);            /* 0: the best one, 1: any. 0 if the list is empty */
void AimList_clear(AimList *);                          /* empties it */
void AimList_preDraw(AimList *);                          /* its preDraw: the places of the enemies */
void AimList_update(AimList *);                          /* its update: drops what is gone */
void HomingList_launchShots(HomingList *, ShotLauncher *);       /* one shot to each enemy, then empties the list */

/* Shots */
const simd::Octaword *slingshot_getName();                  /* the name "slingshot", for the new entity */
Entity *ThrownStone_create(const simd::Octaword *name, const char *shot, u128 from, u128 to, Entity *source);
void StatusValues_setSlingPower(void *display, f32 pull, f32 unused);    /* shows how far the band is pulled */
void StatusValues_onSlingShot(void *display, s32 ammoKind);            /* and that it was let go */

Vehicle *vehicles_getLatest();                               /* the one that the player sits in */
}

/* Is the slingshot in the hand? The costumes have other weapons. */
static inline bool hasSlingshot()
{
    return !player_getCostume() && slingshotInHand;
}

/* The rest of this file is the functions that the original had inside the classes. */

/* ---- Slingshot ---- */

inline Slingshot::Slingshot(PlayerBody *owner)
    : Gadget(gadget_getModelName("slg"), owner, GADGET_SLINGSHOT), targets(3), helpTarget(3)
{
    ModelObject *object = model->object;
    theSlingshot = this;
    aimHelp = AIM_FREE;
    unknown_B0 = 0;
    Model_createSimulations(object);
}

inline Slingshot::~Slingshot()
{
    slingshotInHand = false;
    theSlingshot = 0;
}

inline void Slingshot::attach()
{
    GadgetModel *model = this->model;
    PlayerBody_putOnJoint(player, model, JOINT_RIGHT_HAND);
    AimList_preDraw(&targets);
    AimList_preDraw(&helpTarget);
}

inline void Slingshot::onUpdate()
{
    Animator *animator = model->object->animator;
    if (animator->followers)
        Animator_updateSimulations(animator);
    AimList_update(&targets);
    AimList_update(&helpTarget);
}

inline void Slingshot::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
}

/* ---- ScopeView ---- */

/* How high the eyes are over the player's place. */
static inline f32 eyeHeightOf(bool lying) { return lying ? 4.875f : 14.624999f; }

static inline u128 scopeViewName()
{
    static const Name16 NAME = {"ScopeView"};
    return NAME.name;
}

inline ScopeView::ScopeView(PlayerBody *player)
    : PlayerState(scopeViewName(), player), phase(&ScopeView::begin), reloadUpdates(0)
{
    /* matching device: storing through a pointer. */
    f32 *height = &eyeHeight;
    *height = eyeHeightOf(player->lying);
}

/* Goes back to the camera from before and shows the gadget again. */
inline ScopeView::~ScopeView()
{
    if (theSlingshot)
        AimList_clear(&theSlingshot->targets);
    PlayerBody_showGadget(body);
    cameras_changeByName(&lastCamera, 0, 0.17f);
    cameras_remove(camera);
    playerCamera_findInterface()->mode = CAMERA_FOLLOWS;
}

inline PlayerState *ScopeView::update()
{
    return (this->*phase)();
}

/* The part of the camera that the scope is moved with. */
static inline ScopeControl *findScopeControl()
{
    static const Name16 SCOPE_CAMERA = {"scope_camera"};
    return (ScopeControl *)scopeCamera_find()->getControl(SCOPE_CAMERA.name);
}

/* The gadget disappears and the picture goes over to the player's eyes in 0.17 seconds. */
inline PlayerState *ScopeView::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET | STATE_NO_QUICK_CHOICE | STATE_KEEPS_GADGET | STATE_KEEPS_LANDING;
    if (PlayerBody_drivesCar(player))
        player->stateFlags &= ~STATE_NO_GADGET;
    player->action = ACTION_STAND;
    PlayerBody_closeGadgetSelect(player);
    PlayerBody_hideGadget(player);
    withSlingshot = hasSlingshot();
    lastCamera = cameras_getCurrent()->name;
    camera = ScopeCamera_create(player->player);
    cameras_add(camera);
    cameras_change(camera, 0, 0.17f);
#ifdef VERSION_SCPS_15096
    playerCamera_findInterface()->mode = CAMERA_RESTS;
#else
    playerCamera_findInterface()->mode = CAMERA_FOLLOWS;
#endif
    ScopeControl *control = findScopeControl();
    if (control) {
        /* The right stick pulls the band; without the slingshot it zooms. */
        if (hasSlingshot())
            control->getCamera()->settings.flags &= ~CAMERA_STICK_ZOOMS;
        else
            control->getCamera()->settings.flags = CAMERA_STICK_ZOOMS;
    }
    time = 0.0f;
    reloadUpdates = 0;
    phase = &ScopeView::look;
    pullUpdates = 0;
    pull = 0.0f;
    easeUpdates = 0;
    return PlayerState_updateAll(this);
}

/* Every frame: ends the view when another camera has taken over, when the slingshot is taken away, or (without it) with R3.
 * After 15 frames circle, cross, square, triangle, L1, L2, R1 or R2 ends it, and so do 10 seconds without any input. L3 lets
 * the player crouch. */
inline PlayerState *ScopeView::look()
{
    bool over = false;
    bool lies = false;
    PlayerBody *player = this->body;
    time += game_pictureTime;
    PlayerBody_slowDown(player, 0.0f);
    simd::Octaword current = cameras_getCurrent()->name;
    if (otherName(current, *scopeCamera_getName())) {
        over = true;
        lastCamera = current;
    }
    if (withSlingshot) {
        if (!hasSlingshot())
            over = true;
    } else if (PlayerBody_hasInput(player, INPUT_HIDE)) {
        over = true;
        lies = true;
    }
    if (over)
        return playerState_createResting(player, 4, lies);

    Heading_set(&player->mover.facing, asBits(normalize((Vector)withY(getCameraDirection(), 0.0f))));
    bool crouches;
    if (PlayerBody_hasInput(player, INPUT_LIE)) {
        player->action = ACTION_LIE;
        crouches = true;
    } else {
        player->action = ACTION_STAND;
        crouches = false;
    }
    player->lying = crouches;
    /* matching device: the address of the height is formed before the goal is chosen. */
    f32 &height = eyeHeight;
    f32 goal = eyeHeightOf(crouches);
    height += (goal - eyeHeight) * 0.2f;
    scopeCamera_findInterface()->setEyeHeight(eyeHeight);
    if (game_pictureTime * 15.0f < time && (player->noInputTime >= 10.0f || PlayerBody_hasInput(player, INPUT_ANY_BUTTON))) {
        player->noJump = player->noScope = true;
        return playerState_createResting(player, 6, true);
    }
    if (hasSlingshot())
        return updateSlingshot();
    return 0;
}

/*
 * The slingshot in the scope. R3 changes the ammunition. Pushing the right stick pulls the band; when the stick is let go
 * after 5 updates or more the shot follows. If the stick went back slowly, in 10 updates or more, there is no shot: this
 * is how one changes one's mind.
 */
inline PlayerState *ScopeView::updateSlingshot()
{
    PlayerBody *player = this->body;
    reloadUpdates--;
    if (PlayerBody_hasInput(player, INPUT_R3))
        theSlingshot->nextAmmo();
    if (PlayerBody_hasInput(player, INPUT_PULL)) {
        if (reloadUpdates <= 0)
            pullUpdates++;
        if (pullUpdates == 1)
            PlayerEffects_playSound(&player->effects, "Mech_PunchGar_Ready");
        f32 now = PlayerBody_getRightLength(player);
        if (now < pull)
            easeUpdates++;
        else if (pull < now)
            easeUpdates = 0;
        pull = now;
        theSlingshot->collectTarget();
    } else {
        if (pullUpdates >= 5) {
            if (easeUpdates < 10) {
                shoot();
                reloadUpdates = updatesOf(25.499998f);
            } else {
                PlayerEffects_playSound(&player->effects, "COM2_Get_Failure2");
                AimList_clear(&theSlingshot->targets);
            }
        }
        pullUpdates = 0;
        pull = 0.0f;
        easeUpdates = 0;
    }
    theSlingshot->updateAimHelp();
    if (hasSlingshot()) {
        f32 now = PlayerBody_getRightLength(this->body);
        StatusValues_setSlingPower(statusValues_get(), now, now);
    }
    return 0;
}

/*
 * Lets the band go: one shot of the chosen kind, from 4.9 units in front of the eye and 1 unit below it. Without
 * ammunition of this kind it is a stone, and stones are chosen from then on. One homing shot has three missiles: one for each
 * enemy that was marked while the band was pulled, the others fly straight on or 20 degrees to the side.
 */
inline void ScopeView::shoot()
{
    u128 eye = theSlingshot->getEye();
    u128 direction = getCameraDirection();
    u128 start = asBits(add((Vector)eye, add((Vector)makeVecHighFirst(0.0f, -1.0f, 0.0f, 0.0f),
                                              scale((Vector)direction, 4.9f))));

    s32 kind = player_getPellet();
    if (!player_getPellets(kind)) {
        kind = AMMO_STONE;
        theSlingshot->setAmmo(AMMO_STONE);
    } else {
        player_addPellets(kind, -1);
    }

    if (kind == AMMO_STONE) {
        /* The two heroes have stones of their own. */
        const char *shot = !player_getCharacter() ? "sling_normal" : "sling_normal_g";
        u128 end = asBits(add((Vector)start, scale((Vector)direction, 400.0f)));
        const simd::Octaword *name = slingshot_getName();
        ThrownStone_create(name, shot, start, end, getPlayer());
        StatusValues_onSlingShot(statusValues_get(), AMMO_STONE);
    } else if (kind == AMMO_BOMB) {
        new BulletEntity_sling_bomb(start, direction);
        StatusValues_onSlingShot(statusValues_get(), AMMO_BOMB);
    } else if (kind == AMMO_HOMING) {
        f32 angles[3], sides[3];
        sides[0] = 20.0f * DEGREE;
        sides[1] = -20.0f * DEGREE;
        sides[2] = 0.0f;
        /* matching device: the original fills one array and copies it. */
        __builtin_memcpy(angles, sides, sizeof(angles));
        Slingshot *slingshot = theSlingshot;
        HomingList *targets = &slingshot->targets;
        ShotLauncher homing(start, direction, "sling_homing", SHOT_HOMING);
        s32 marked = slingshot->targets.count;
        HomingList_launchShots(targets, &homing);
        for (s32 i = marked; i < 3; i++) {
            Matrix turn = rotationY(angles[i]);
            ShotLauncher straight(start, asBits(transformByRows(turn, (Vector)direction)), "sling_homing_nolock", SHOT_STRAIGHT);
            /* matching device: through a pointer, so that the function is looked up in the table. */
            ShotLauncher *launcher = &straight;
            launcher->launch(0);
        }
        StatusValues_onSlingShot(statusValues_get(), AMMO_HOMING);
        PlayerEffects_playSound(&body->effects, "Mech_PunchGar_Guide_Shoot");
    }
}

/* ---- SlingAction ---- */

static inline u128 slingActionName()
{
    static const Name16 NAME = {"SlingAction"};
    return NAME.name;
}

inline SlingAction::SlingAction(PlayerBody *player)
    : PlayerState(slingActionName(), player), phase(&SlingAction::begin)
{
}

inline SlingAction::~SlingAction() {}

inline PlayerState *SlingAction::update()
{
    return (this->*phase)();
}

/* The player stops, and the view through the scope follows in the same frame. */
inline PlayerState *SlingAction::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING;
    player->action = ACTION_PERFORM;
    PlayerBody_closeGadgetSelect(player);
    PlayerBody_slowDown(player, 0.0f);
    return new ScopeView(player);
}

/* ---- The bomb ---- */

inline BulletEntity::~BulletEntity() throw() {}

inline BulletEntity_sling_bomb::~BulletEntity_sling_bomb() throw() {}

inline void BulletEntity_sling_bomb::onHitObject(Vector, Vector)
{
    explode();
}

inline void BulletEntity_sling_bomb::onHitWall(u128, Vector)
{
    explode();
}

#endif
