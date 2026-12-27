/*
 * The red monkey (boss::Red), the boss of boss5_a to boss5_c, with his manager, his farts and his waves of flames. The
 * header says what the classes are; docs/game/bosses.md describes the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/red.h"
#include "m2c_ee_packed.h"

/* A motion of a model, as boss_Puppet_construct gets them: boss_Puppet_play plays it by its first name. */
struct MotionEntry {
    const char *name;
    const char *motion;
    const char *next;       /* what follows it */
    bool loops;
};

/* What FoundObjects_constructInSphere and FoundObjects_constructInCapsule find near a point or a line. */
struct FoundShape {
    Entity *object;
    s32 shape;
};
struct FoundShapes;
extern "C" void EntityHitList_destruct(FoundShapes *self);   /* its destructor */
struct FoundShapes {
    FoundShape *entries;
    s32 count;
    s32 pad[2];
    ~FoundShapes() { EntityHitList_destruct(this); }
};

/* The part "player" of the player. */
struct PlayerPart {
    virtual s32 getState();
    virtual void unknown_04();
    virtual void place(s32 hold, const WorldMatrix *place);
    virtual void unknown_0C();
    /* 0x10: puts the player into its state "Holding", in which it cannot move, or takes it out again (holds = 0). Each
     * thirtieth of a second and each pressed button counts one point; with releasePoint points it is free again. The low
     * byte of the result is 1 if it worked. kind only chooses the effect: 0 and 1 show none. */
    virtual s32 hold(s32 holds, s32 kind, s32 releasePoint);
};

struct MessagePipe;

/* A light of the scene; see Scene_Light in manager.cpp. */
struct Scene_Light {
    virtual void destruct();
    virtual void destroy();
    virtual void unknown_08();
    virtual void unknown_0C();
    virtual void setDirection(u128 direction);
    virtual u128 getDirection();
    virtual void setPosition(u128 position);
};

extern "C" {
extern const void *Scene_PointLight_vtable[];
extern const void *Scene_Light_vtable[];        /* the table of its base class, which its destructor puts in */
}

/* A point light. The last number of the position is its brightness (probably the distance it reaches). */
struct Scene_PointLight {
    const void **vtable;
    Octaword name;          /* 0x10 */
    u128 color;             /* 0x30 */
    bool on;                /* 0x40 */
    s32 mask;               /* 0x44: which models it lights */
    u128 position;          /* 0x50 */

    Scene_PointLight(const Octaword &n, u128 c, bool isOn, s32 m, u128 p) : name(n)
    {
        color = c;
        on = isOn;
        mask = m;
        position = p;
        vtable = Scene_PointLight_vtable;
    }
};

/* The matrix that changes nothing, copied into the arguments of a call. */
struct UnitMatrix {
    s128 row[4];
    UnitMatrix() {}
    /* matching device: the order of the copied rows. */
    UnitMatrix(const UnitMatrix &m) { row[3] = m.row[3]; row[1] = m.row[1]; row[2] = m.row[2]; row[0] = m.row[0]; }
};

struct RedModel;
/* its constructor */
extern "C" void boss_Puppet_construct(RedModel *model, Entity *owner, const Octaword &name, const MotionEntry *motions, s32 count);
extern "C" void Puppet_destruct_base(PuppetModel *model);  /* its destructor */

/* A model with a table of motions: the boss, what he climbs, the wall. PuppetModel (boss_base.h) with more names. */
struct RedModel : PuppetModel {
    u8 pad1C0[0x1F0 - 0x1C0];

    u128 &heading() { return *(u128 *)((u8 *)this + 0x50); }    /* where it looks */
    /* these four stand between scale and matrix */
    bool &castsShadow() { return *((bool *)this + 0xAC); }      /* probably */
    bool &unknown_AD() { return *((bool *)this + 0xAD); }
    f32 &shadowSize() { return *(f32 *)((u8 *)this + 0xB0); }   /* probably */
    f32 &shadowHeight() { return *(f32 *)((u8 *)this + 0xB4); } /* probably */

    RedModel(Entity *owner, const Octaword &name, const MotionEntry *motions, s32 count)
    {
        boss_Puppet_construct(this, owner, name, motions, count);
    }
    ~RedModel() { Puppet_destruct_base(this); }
};

struct BarRequest;

extern "C" {
extern s32 D_0064991C;                  /* the costume of the player, 0 for none; 5 is probably the kung fu fighter */
extern u8 gameRandom[];                 /* the random numbers of the game */
extern s64 D_006A2F28;                  /* counts the blows: Hit::serial */

void *_Znwj(u32);
void _ZdlPv(void *);
int sprintf(char *, const char *, ...);
f32 fastSin(f32 radians);
f32 fastCos(f32 radians);
s32 Random_int(void *random, s32 low, s32 high); /* a number from low to high - 1 */

/* stage, tables */
const char *stage_getAreaName();            /* the name of the stage: boss5_a */
void *Exdbb_RedParam_getTypeName();                  /* the type of b_RedParam.exdb */
void **configPool_findTable(const char *file, void *type); /* opens an exdb file; type makes the table */
RedParam *Exdbb_RedParam_getRow(void **table, s32 row);
void *ExdbMonkeyProfile_getTypeName();                  /* the type of monkeyprofile.exdb */
void *ExdbMonkeyProfile_findRow(void *table, Octaword name); /* its row with this name, or 0 */
void *findDamageReceiver(const Octaword &boss); /* how the kinds of hits work on a boss */
void *DamageReceiver_getReaction(void *resistances, const Hit *hit);
f32 boss_getGeneralFloat(s32 row, s32 column); /* a number of b_GenelalFloatTbl.exdb */
s32 boss_isRematch();                    /* 1 if the player fights this boss again */
s32 boss_pickMode(s32 row);             /* draws an attack from a row of boss_mode_select.exdb */
s32 boss_pickModeByName(const char *row);     /* the same with the name of the row */
s32 boss_getDistanceLevel(u128 a, u128 b, s32 row); /* the level of their distance in a row of boss_distance.exdb; 0 is far away */
/* the hit of an attack in boss_attack_damage.exdb */
Hit boss_makeHit(const char *attack, u128 direction, u128 position, s64 serial);

/* player, genie, small enemies */
#ifdef VERSION_SCPS_15096
void Exploade_create(const Octaword &name, const char *kind, u128 position, u128 direction, Entity *owner);
#endif
Entity *getPlayer();
s32 isPlayer(Entity *entity);
s32 boss_isPlayerAlive();                    /* the player is alive */
u128 boss_getPlayerPosition();                   /* the place of the player */
f32 boss_getDistanceToPlayer(u128 point);          /* the distance of a point to the player */
u128 boss_getDirectionToPlayer(u128 from);          /* the level direction from a point to the player */
void boss_pushPlayerTo(u128 place);         /* pushes the player to a place */
void boss_placePlayer(const WorldMatrix &place, u8 release); /* puts the player somewhere */
void boss_holdPlayer();                   /* stops the player ... */
void boss_releasePlayer();                   /* ... and lets it go */
s32 boss_isSkipPressed();                    /* the button that ends a demo was pressed */
void boss_disableGenie();                   /* switches the genie off ... */
void boss_enableGenie();                   /* ... and on */
void boss_enableAndRecallGenie();                   /* ... and on, and it comes back to the player */
void boss_setEnemiesAllowed(s32 allowed);        /* whether small enemies may come */
u8 boss_areEnemiesAllowed();
/* throws an enemy into the fight */
void boss_throwEnemy(const char *group, s32 count, const char *kind, const char *, f32 height);
void boss_createItems();                   /* creates the items of the stage that wait for the end of a demo */
s32 isSlingshot(Entity *entity);      /* it is a shot of the slingshot */

/* directions */
u128 boss_getDirection(u128 from, u128 to); /* the level direction from one point to another */
u128 boss_slerpDirection(u128 from, u128 to, f32 share); /* between two directions: share 0 is the first, 1 the second */
u128 boss_blendDirection(u128 from, u128 to, f32 rate); /* turns a direction toward another; rate per second */
f32 boss_getAngleBetween(u128 a, u128 b);      /* the angle about Y between two directions */
f32 boss_getCosine(u128 a, u128 b);      /* its cosine */
s32 boss_isLongerThan(u128 v, f32 limit);   /* v is longer than limit */
u128 boss_limitLength(u128 v, f32 limit);  /* v, not longer than about limit */

/* camera and picture */
void boss_switchCamera(const char *camera, f32 seconds); /* moves to a camera of the stage */
void boss_resetPlayCamera(f32 seconds);        /* back to the camera behind the player */
void boss_Util_MotionCamera_setUsesZoom(boss_Util_MotionCamera *self, s32 usesZoom);
void screenFade_showBars(s32 instant);        /* bars at the top and the bottom of the picture come, as in a film */
void screenFade_hideBars();                   /* they go again */
void screenFade_toBlack(f32 seconds);        /* the picture goes dark */
void screenFade_fromBlack(f32 seconds);        /* the picture appears */
void screenFade_fromWhite(f32 seconds);        /* the white goes away */
void music_fadeTo(f32 volume, f32 seconds); /* the volume of the music */

/* events, streams, other objects */
void stageCommand_beginModelEvent(boss_DemoEvent *event); /* the game waits for this event */
void boss_DemoEvent_end(boss_DemoEvent *self);  /* ends it */
void boss_Stream_play(boss_Stream *self, const char *file); /* begins to play it */
s32 boss_Stream_hasStarted(boss_Stream *self);   /* it has begun; true after 10 seconds in any case */
void EntityKinds_constructFromFour(s32 *mask, s32 a, s32 b, s32 c, s32 d); /* a mask of kinds of objects */
void entities_killKinds(s32 mask);
Entity *entities_find(const Octaword &name);
void MessagePipe_sendText(MessagePipe *pipe, const char *message); /* sends a text to an object */
void MessagePipe_send(MessagePipe *pipe, const Octaword &message);
void *BarEntity_create(const BarRequest &request);
void Entity_kill(Entity *entity);
void FoundObjects_constructInSphere(FoundShapes *out, u128 center, f32 radius, Entity *finder, s32 mask); /* the shapes near a point;
                                         * mask 4 is the one for hits, 8 the one for the net (from the use here) */
void FoundObjects_constructInCapsule(FoundShapes *out, u128 from, u128 to, f32 radius, Entity *finder, s32 mask); /* ... near a line */
void boss_createCamerasRed(boss_Red *boss);     /* creates the cameras of the fight */

/* scenes and lights */
void *getSceneManager();                  /* the scenes that are loaded */
void *SceneManager_find(void *scenes, const Octaword &name);
void *SceneManager_getFirst(void *scenes);      /* the present scene */
SceneryModel *Scene_findModel(void *scene, const Octaword &object);
void Scene_removeFog(void *scene);        /* unknown; before the demo in boss5_b */
s32 Scene_addPointLight(void *scene, const Scene_PointLight *light); /* adds a light and returns its number */
Scene_Light *Scene_getLight(void *scene, s32 number);
void Scene_buildLightTree(void *scene);        /* unknown; after lights were added */

/* models and motions */
void boss_Puppet_play(PuppetModel *model, const char *motion); /* plays a motion */
bool boss_Puppet_hasPlayed(PuppetModel *model, const char *motion); /* this motion is over; 0 for any */
void Puppet_setRate(PuppetModel *model, s32 slot, f32 speed); /* the speed of its motion, 1 is normal */
f32 Puppet_getMotionLength(PuppetModel *model, s32 slot, s32 layer); /* the length of the motion, in seconds (probably) */
f32 boss_Puppet_setTime(PuppetModel *model, s32 slot, f32 time); /* moves the motion to a time */
void *boss_Puppet_getModel(PuppetModel *model);  /* the skeleton */
WorldMatrix boss_getPointMatrix(void *skeleton, const char *point); /* the matrix of a point of the model */
void Puppet_addShapes(PuppetModel *model, const Octaword &shapes); /* the shapes for hits ... */
void Puppet_addCollision(PuppetModel *model, const Octaword &shapes); /* ... and for collisions (probably) */
void Puppet_setShadowMark(PuppetModel *model, const Octaword &point); /* the point that its shadow or its light follows (probably) */
void boss_Puppet_update(PuppetModel *model); /* moves the motion on */
void boss_Puppet_placeModel(PuppetModel *model); /* puts the bones where the motion wants them (probably) */
void Puppet_draw(PuppetModel *model); /* draws it */
void Puppet_setMatrix(PuppetModel *model, const WorldMatrix &matrix);
void Puppet_setPosition(PuppetModel *model, const void *position);
void Puppet_setDirection(PuppetModel *model, u128 direction);
void Puppet_setAngle(PuppetModel *model, f32 radians); /* turns it */
void Puppet_show(PuppetModel *model, s32 visible);
void Puppet_setContext(PuppetModel *model, s32 mode); /* the way the model is drawn (probably) */
void Model_enableFog(void *skeleton, s32); /* unknown; takes back the color of the flash (probably) */
void shadow_addAt(const WorldMatrix &place, f32, f32); /* unknown; the place of the model in the demo */

/* effects and sounds */
void boss_Effect_init(boss_Effect *self, boss_bossBase *owner, const char *name, s32 place, s32 flags); /* gives it its name */
void boss_Sound_init(boss_Sound *self, boss_bossBase *owner, const char *name, s32 shared);
void boss_Attachment_setNode(boss_Attachment *self, const char *node); /* the point of the model */
void boss_Attachment_start(boss_Attachment *self); /* starts it */
void boss_Attachment_startAfter(boss_Attachment *self, f32 seconds); /* starts it after some seconds */
void boss_Attachment_stop(boss_Attachment *self); /* stops it */
void boss_Attachment_setStopsWithIt(boss_Attachment *self, s32 stopsWithIt);
void boss_Effect_kill(boss_Effect *self);  /* removes it at once */
void boss_Effect_setPosition(boss_Effect *self, u128 position);
u128 boss_Effect_getPosition(boss_Effect *self);  /* the position */
void boss_Effect_setScale(boss_Effect *self, u128 scale);
void boss_Effect_setUniformScale(boss_Effect *self, f32 scale);
void boss_Effect_setDirection(boss_Effect *self, u128 direction);
/* picks one at random */
boss_Sound *boss_pickSound(s32 silence, boss_Sound *a, boss_Sound *b, boss_Sound *c, boss_Sound *d, boss_Sound *e);
void boss_debugMenu_setEffects(const char **effects, s32 count); /* the effects of the boss, for the debug menu */
void boss_DebugMenus_release(boss_DebugMenus *menus); /* frees them */
void boss_Motion_set(boss_Motion *self, const char *name); /* begins a motion */

/* energy, hits */
void boss_Energy_init(boss_Energy *self, const char *name, u8 exact, f32 full);
void boss_Energy_addToDebugMenu(boss_Energy *self, Entity *owner, boss_DebugMenus *menus); /* shows it in the debug menu */
void boss_PlayerEnergy_watch(boss_PlayerEnergy *self, boss_PlayerListener *listener); /* tells the listener */
void boss_HitReaction_report(boss_HitReaction *self, boss_HitListener *listener); /* tells the listener what the hits did */
void boss_HitReaction_hit(boss_HitReaction *self, f32 power); /* counts a hit */
void boss_HitReaction_setFlinches(boss_HitReaction *self, s32 flinches);
void boss_HitReaction_setAddsUp(boss_HitReaction *self, s32 addsUp);
s32 boss_HitHistory_isNew(boss_HitHistory *self, const Hit *hit); /* the hit is new */
void boss_HitList_addSphere(boss_HitList *self, u128 center, Entity *source, Hit hit, f32 radius); /* a hit in a sphere */
void boss_HitList_deliver(boss_HitList *self); /* delivers the hits */
void boss_ShapeList_enter(boss_ShapeList *self); /* in this frame others can hit the shapes */
/* adds a box */
void boss_ShapeList_addBox(boss_ShapeList *self, s32 mask, u128 position, const void *rotation, u128 size, Entity *owner,
                   s32 number);
s32 boss_Cutin_create(const char *picture, u8 releasesPlayer, f32 delay); /* a picture slides over the screen, the game stops */
void boss_Cutin_cancel();                   /* the cut-in does not come */
const void *colorFlash_getDamageKeys();            /* the colors of the flash after a hit */
void boss_ColorFlash_start(boss_ColorFlash *self, const void *colors, f32 strength, f32 rate); /* begins it */
void boss_ColorFlash_update(boss_ColorFlash *self); /* moves it on */
void boss_ColorFlash_apply(boss_ColorFlash *self); /* gives the model its color */

/* lamp, stars, list of monkeys */
void boss_Lamp_init(boss_Lamp *self, Entity *owner, PuppetModel *model);
void boss_Lamp_initWithEffects(boss_Lamp *self, Entity *owner, PuppetModel *model, const char **effects);
void boss_Lamp_remove(boss_Lamp *self);    /* removes it */
void boss_Lamp_setEnergy(boss_Lamp *self, f32 share); /* the share of the energy that is left */
void boss_Lamp_show(boss_Lamp *self, u8 on);
void boss_DizzyStars_init(boss_DizzyStars *self, Entity *owner, const char *point, const UnitMatrix &place);
void boss_DizzyStars_update(boss_DizzyStars *self); /* moves them on */
void boss_DizzyStars_show(boss_DizzyStars *self, u8 on);
void boss_enterMonkey(u128 position, const Octaword &profile); /* where the monkey is, for the gadget that finds monkeys */
void boss_enterMonkey2(u128 position, const Octaword &profile); /* the same for a monkey that the camera cannot find (probably) */
void boss_markMonkey(const Octaword &profile); /* marks the monkey as caught in the collection */
u8 boss_isMonkeyPartHidden();

/* vectors */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w); /* the four numbers as a vector */
u128 simd_Vector_with(u128 v, s32 lane, f32 number); /* v with one number changed */
f32 simd_Vector_get(u128 v, s32 lane);    /* one number of v */
f32 Vector_dot(Vec a, Vec b);
}

static inline const Name *nameOf(const Octaword &name) { return (const Name *)&name; }

/* Four numbers as a vector. */
static inline u128 vector(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    /* matching device: pack the bits of two floats as words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Two numbers, for a vector whose halves are packed apart. */
static inline VuWords pair(f32 x, f32 y)
{
    VuWords v;
    /* matching device: pack the bits of two floats as words. */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}
static inline u128 pairOf(f32 both)
{
    u128 v;
    /* matching device: one register for both numbers. */
    asm("ppacw %0,%1,%1" : "=r"(v) : "r"(both));
    return v;
}
static inline u128 joinPairs(VuWords xy, VuWords zw) { return (u128)__builtin_mips5900_ppacw(zw, xy); }
static inline u128 zeroVector()
{
    u128 zero = pairOf(0.0f);
    return (u128)__builtin_mips5900_ppacw((VuWords)zero, (VuWords)zero);
}

static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 subtract(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 scaled(u128 v, f32 factor) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, factor, (Vec)v); }

static inline s64 nextSerial() { return D_006A2F28++; }

/* The parts of the file that others below call before they stand here. */
extern "C" {
extern const char *boss_Red_lampEffects[3];
extern const char *boss_EnemyManagerRed_stateNames[1], *boss_Red_stateNames[21];
extern const char *boss_Red_demoCamerasA[2], *boss_Red_demoCamerasC[3], *boss_Red_clearDemoCameras[3];
extern s8 boss_Red_dashStartMade, boss_Red_dashReturnMade;
extern u128 boss_Red_dashStart;         /* where the dash attack began */
extern u128 boss_Red_dashReturn;        /* the way back: three times its length, in units per second */
extern s32 boss_Red_unknownJumpCount;   /* set to 0 by each jump; nobody reads it */
extern const char *boss_Fart_stateNames[1], *boss_HadouDan_stateNames[1], *boss_FireWave_stateNames[1];
extern const u128 D_006BF040;           /* "monkey" */
extern u128 D_006BF0A0;                 /* "player" */
extern const u128 D_006BF0B0;           /* "enemy" */
extern const u128 D_006BF1A0;           /* "MessagePipe" */
extern const u128 D_006BF700;           /* "target0" */
extern const Octaword D_006BF0E0;       /* "ape_bs5_00" */
extern const Octaword D_006BF1B0;       /* "sensor_on" */
void boss_Red_readParameters(boss_Red *self);
void boss_Red_stateDemo(boss_Red *self);
void boss_Red_stateClearDemo(boss_Red *self);
void boss_Red_stateWait(boss_Red *self);
void boss_Red_stateMove(boss_Red *self);
void boss_Red_stateCombo(boss_Red *self);
void boss_Red_stateSomersault(boss_Red *self);
void boss_Red_stateShortAttack(boss_Red *self);
void boss_Red_stateDashAttack(boss_Red *self);
void boss_Red_stateFartWave(boss_Red *self);
void boss_Red_stateFireWave(boss_Red *self);
void boss_Red_stateJump(boss_Red *self);
void boss_Red_stateJumpHome(boss_Red *self);
void boss_Red_stateFart(boss_Red *self);
void boss_Red_stateFartExplosion(boss_Red *self);
void boss_Red_stateFartExplosion2(boss_Red *self);
void boss_Red_stateGuard(boss_Red *self);
void boss_Red_stateCounter(boss_Red *self);
void boss_Red_stateDown(boss_Red *self);
void boss_Red_stateWaitForCatch(boss_Red *self);
void boss_Red_stateCaught(boss_Red *self);
s32 boss_Red_chooseNextState(boss_Red *self, const char *situation);
u128 boss_Red_findJumpGoal(boss_Red *self);
void boss_Red_clearFog(boss_Red *self);

/* The same functions as above; the place for a result or for an argument that is passed by value is given by hand. */
void setName(Octaword *out, const char *text) __asm__("Octaword_fromText");
void makeLookMatrix(WorldMatrix *out, u128 direction) __asm__("boss_makeLookMatrix");
void makeHit(Hit *out, const char *attack, u128 direction, u128 position, s64 serial) __asm__("boss_makeHit");
void addHit(boss_HitList *self, u128 center, Entity *source, const Hit *hit, f32 radius) __asm__("boss_HitList_addSphere");
void getPointMatrix(void *out, void *skeleton, const char *point) __asm__("boss_getPointMatrix");
void boss_EnemyManagerRed_readParameters(boss_EnemyManagerRed *self);
}

/* ---- The stage --------------------------------------------------------------------------------------------------- */

s32 boss_Red_getStage(void)
{
    return stage_getAreaName()[6] - 'a';
}

boss_ManagerRed *boss_ManagerRed_create(const Octaword &name)
{
    boss_ManagerRed *manager;
    if (boss_Red_getStage() != RED_STAGE_D)
        manager = new boss_ManagerRed(name);
    else
        manager = 0;
    return manager;
}

/* ---- The motions of the models ----------------------------------------------------------------------------------- */

static inline bool isNone(const char *motion) { return !motion; }

#define SET_MOTION(entry, name_, motion_, loops_) \
    (entry.name = name_, entry.motion = motion_, entry.next = 0, entry.loops = loops_)
/* A motion that leads to another one. */
#define SET_MOTION_THEN(entry, name_, motion_, next_) \
    (entry.name = name_, entry.motion = motion_, entry.next = next_, entry.loops = isNone(next_))

extern "C" {
extern MotionEntry boss_Red_motions[53], boss_Red_climbMotions[1], boss_Red_wallMotions[1];
extern const char *boss_Red_effectNames[10];

/* Fills the tables of motions. In the original the compiler makes this from the tables. */
void boss_red_initStatics(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        MotionEntry *motions = boss_Red_motions;
        MotionEntry *climb = boss_Red_climbMotions;
        MotionEntry *wall = boss_Red_wallMotions;
        SET_MOTION(motions[0], "Taiki", "bos_red_taiki1_m", true);
        SET_MOTION(motions[1], "Onara", "bos_red_onara1_m", false);
        SET_MOTION(motions[2], "OnaraTurn", "bos_red_onara2_m", false);
        SET_MOTION_THEN(motions[3], "Charge", "bos_red_onara3_m", "ChargeJump");
        SET_MOTION_THEN(motions[4], "ChargeJump", "bos_red_onara4_m", "ChargeStop");
        SET_MOTION(motions[5], "ChargeStop", "bos_red_onara5_m", true);
        SET_MOTION(motions[6], "ChargeEnd", "bos_red_onara6_m", false);
        SET_MOTION_THEN(motions[7], "Charge2", "bos_red_onara3_m", "ChargeJump2");
        SET_MOTION_THEN(motions[8], "ChargeJump2", "bos_red_onara7_m", "ChargeStop2");
        SET_MOTION(motions[9], "ChargeStop2", "bos_red_onara8_m", true);
        SET_MOTION(motions[10], "ChargeEnd2", "bos_red_onara9_m", false);
        SET_MOTION(motions[11], "Down", "bos_red_yarare11_m", false);
        SET_MOTION(motions[12], "Recover", "bos_red_yarare12_m", false);
        SET_MOTION_THEN(motions[13], "Guard", "bos_red_gard1_m", "GuardLP");
        SET_MOTION(motions[14], "GuardRelease", "bos_red_gard2_m", true);
        SET_MOTION_THEN(motions[15], "GuardNB", "bos_red_gard3_m", "GuardLP");
        SET_MOTION(motions[16], "GuardLP", "bos_red_gard4_m", true);
        SET_MOTION(motions[17], "GuardBreak", "bos_red_gard5_m", false);
        SET_MOTION(motions[18], "GuardBreak2", "bos_red_gard6_m", false);
        SET_MOTION(motions[19], "Jump", "bos_red_jump1_m", false);
        SET_MOTION(motions[20], "JumpLp", "bos_red_jump2_m", false);
        SET_MOTION(motions[21], "JumpFin", "bos_red_jump3_m", false);
        SET_MOTION(motions[22], "Jump2", "bos_red_longjump_m", true);
        SET_MOTION(motions[23], "Furafura", "bos_red_frafra1_m", false);
        SET_MOTION(motions[24], "Combo1", "bos_red_combo1_m", false);
        SET_MOTION(motions[25], "Combo2", "bos_red_combo2_m", false);
        SET_MOTION(motions[26], "Combo3", "bos_red_combo3_m", false);
        SET_MOTION(motions[27], "Combo4", "bos_red_combo4_m", false);
        SET_MOTION(motions[28], "Combo5", "bos_red_combo5_m", false);
        SET_MOTION(motions[29], "Combo6", "bos_red_combo6_m", false);
        SET_MOTION(motions[30], "Combo7", "bos_red_combo7_m", false);
        SET_MOTION(motions[31], "ComboFinL", "bos_red_roll1R_m", false);
        SET_MOTION(motions[32], "ComboFinR", "bos_red_roll1L_m", false);
        SET_MOTION(motions[33], "MoveL", "bos_red_taiki1L_m", true);
        SET_MOTION(motions[34], "MoveR", "bos_red_taiki1R_m", true);
        SET_MOTION_THEN(motions[35], "TurnL", "bos_red_turn1L_m", "Taiki");
        SET_MOTION_THEN(motions[36], "TurnR", "bos_red_turn1R_m", "Taiki");
        SET_MOTION(motions[37], "Solt1", "bos_red_solt1_m", true);
        SET_MOTION(motions[38], "Solt2", "bos_red_solt1_m", true);
        SET_MOTION_THEN(motions[39], "FDown", "bos_red_yarare21_m", "FDown1");
        SET_MOTION(motions[40], "FDown1", "bos_red_yarare22_m", false);
        SET_MOTION_THEN(motions[41], "Hadou", "bos_red_hadou1_m", "Taiki");
        SET_MOTION(motions[42], "FWave", "bos_red_kaen1_m", false);
        SET_MOTION(motions[43], "Short", "bos_red_panch1_m", false);
        SET_MOTION(motions[44], "Tsuki", "bos_red_tsuki1_m", false);
        SET_MOTION(motions[45], "Tsuki2", "bos_red_tsuki2_m", false);
        SET_MOTION(motions[46], "Tsuki3", "bos_red_tsuki3_m", false);
        SET_MOTION(motions[47], "Demo", "dem_bs5a_red1_m", false);
        SET_MOTION(motions[48], "Demo2", "dem_bs5b_red1_m", false);
        SET_MOTION(motions[49], "Demo3", "dem_bs5c_red1_m", false);
        SET_MOTION_THEN(motions[50], "Ko", "bos_red_ko1_m", "Ko1");
        SET_MOTION(motions[51], "Ko1", "bos_red_ko2_m", true);
        SET_MOTION(motions[52], "Ko2", "bos_red_ko3_m", true);
        SET_MOTION(climb[0], "Start", "dem_bs5a_nobori1_m", false);
        SET_MOTION(wall[0], "Start", "dem_bs5c_wallanm_m", false);
    }
}
}

/* Called when the game starts. */
extern "C" void boss_red_constructStatics(void)
{
    boss_red_initStatics(1, 0xFFFF);
}

/* ---- The manager ------------------------------------------------------------------------------------------------- */

/* Creates the boss and the cameras of the fight, and cuts to the first one. */
inline boss_ManagerRed::boss_ManagerRed(const Octaword &name) : boss_Manager(name)
{
    boss = new boss_Red;
    boss_debugMenu_setEffects(boss_Red_effectNames, 10);
    boss_createCamerasRed(boss);
    switch (boss_Red_getStage()) {
    case RED_STAGE_A:
    case RED_STAGE_B:
        boss_switchCamera("RedCamera", 0.0f);
        break;
    case RED_STAGE_C:
        boss_switchCamera("BattleCamera2", 0.0f);
        break;
    }
}

/* ---- The boss ---------------------------------------------------------------------------------------------------- */

static inline void addPart(boss_PartList &parts, boss_Part *part)
{
    boss_Part **slots = parts.part;
    s32 number = parts.count;
    slots[number] = part;
    parts.count = number + 1;
}

/* The matrix that changes nothing. */
static inline UnitMatrix unitMatrix()
{
    UnitMatrix m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return UnitMatrix(m);
}

inline boss_EnemyManagerRed::boss_EnemyManagerRed()
    : boss_bossBase(nameOf(Octaword_fromText("EnemyManager")), zeroVector(), ENTITY_BOSS)
{
    boss_EnemyManagerRed_readParameters(this);
    time = 0.0f;
}

/* Stands at his first place in the state RED_WAIT, with the lights of his staff switched off. */
inline boss_Red::boss_Red() : boss_bossBase(nameOf(Octaword_fromText("Red")), zeroVector(), ENTITY_BOSS),
      energy(this), fireLight(this), flash(this), resistances(findDamageReceiver(Octaword_fromText("boss4"))),
      guardsAll(false), guardsShots(false), guards(false), guardBroke(false), guardDamage(0.0f), guardSeconds(0.0f),
      guardHits(0), blows(this)
{
    effects = 0;
    boss_Red_readParameters(this);
    addPart(parts, &push);
    addPart(parts, &energy);
    addPart(parts, &jump);
    addPart(parts, &unknown_6F0);
    addPart(parts, &dash);
    addPart(parts, &fireLight);
    addPart(parts, &demoModelPlace);

    model = new RedModel(this, Octaword_fromText("bos_red_body_m"), boss_Red_motions, 53);
    Puppet_addShapes(model, Octaword_fromText("col_red_body_m"));
    Puppet_addCollision(model, Octaword_fromText("col_red_body_m"));
    ((RedModel *)model)->unknown_AD() = true;
    ((RedModel *)model)->castsShadow() = true;
    Puppet_setShadowMark(model, Octaword_fromText("mark_center"));
    ((RedModel *)model)->shadowSize() = 15.0f;
    ((RedModel *)model)->shadowHeight() = 200.0f;
    flash.skeleton = boss_Puppet_getModel(model);
    unknown_79 = true;
    entersShapes = true;
    (u128 &)direction = boss_getDirectionToPlayer((u128 &)origin);

    effects = new boss_RedEffects(this);
    unknown_1A0 = false;
    unknown_1A1 = false;
    unknown_58C = false;
    boss_bossBase_setState(this, RED_WAIT, true);

    u128 red = joinPairs(pair(1.0f, 0.0f), (VuWords)pairOf(0.0f));
    Scene_PointLight left(Octaword_fromText("LightL"), red, false, 15, zeroVector());
    Scene_PointLight right(Octaword_fromText("LightR"), red, false, 15, zeroVector());
    leftLight = Scene_addPointLight(SceneManager_find(getSceneManager(), Octaword_fromText("default")), &left);
    rightLight = Scene_addPointLight(SceneManager_find(getSceneManager(), Octaword_fromText("default")), &right);
    Scene_buildLightTree(SceneManager_find(getSceneManager(), Octaword_fromText("default")));
    boss_Energy_init(&energy, "redHP", false, fullEnergy);
    boss_Energy_addToDebugMenu(&energy, this, &debugMenus);
    demoModel = 0;
    camera = 0;
    counters = 0;
    timeSinceCombo = 0.0f;
    unknown_58D = false;
    enemies = 0;

    switch (boss_Red_getStage()) {
    case RED_STAGE_A:
        boss_Attachment_start(&effects->greetingFirst);
        enemies = new boss_EnemyManagerRed;
        break;
    case RED_STAGE_B:
        boss_Attachment_start(&effects->greetingAgain);
        break;
    case RED_STAGE_C:
        (u128 &)origin = joinPairs((VuWords)pairOf(0.0f), pair(110.0f, 0.0f));
        Scene_findModel(SceneManager_getFirst(getSceneManager()), Octaword_fromText("bs5_c_tower01"))->visible = 0;
        Scene_findModel(SceneManager_getFirst(getSceneManager()), Octaword_fromText("bs5_c_tower02"))->visible = 0;
        break;
    case RED_STAGE_D:
        (u128 &)origin = joinPairs(pair(0.0f, -26.0f), pair(500.0f, 0.0f));
        boss_bossBase_setState(this, RED_WAIT_FOR_CATCH, true);
        break;
    }
    staysOnBridge = true;
    if (boss_Red_getStage() == RED_STAGE_B)
        boss_Lamp_initWithEffects(&lamp, this, model, boss_Red_lampEffects);
    else
        boss_Lamp_init(&lamp, this, model);
    boss_DizzyStars_init(&stars, this, "mark_lamp", unitMatrix());
    if (boss_Red_getStage() == RED_STAGE_B)
        boss_Attachment_start(&effects->greetingB);
    else if (!boss_isRematch())
        boss_Attachment_start(&effects->greetingFirst);
    else
        boss_Attachment_start(&effects->greetingAgain);
    boss_HitReaction_setAddsUp(&reaction, 1);
    boss_HitReaction_setFlinches(&reaction, 1);
#ifdef VERSION_SCPS_15096
    demoRuns = true;
#else
    demoRuns = false;
#endif
    lands = false;
}

extern "C" {

void Scene_PointLight_destruct(Scene_PointLight *self)
{
    self->vtable = Scene_Light_vtable;
}

void Scene_PointLight_delete(Scene_PointLight *self)
{
    self->vtable = Scene_Light_vtable;
    _ZdlPv(self);
}

void Scene_PointLight_setPosition(Scene_PointLight *self, u128 position)
{
    self->position = position;
}

u128 Scene_PointLight_getPosition(Scene_PointLight *self)
{
    return self->position;
}

/* The kinds of lights: 1 ambient, 2 directional, 3 point, 5 spot. */
s32 Scene_PointLight_getKind(Scene_PointLight *)
{
    return 3;
}

}

#ifdef VERSION_SCPS_15096
/* Two debug functions that only the Japanese version has. */

/* Hit with its vectors as whole registers. */
struct HitValues {
    s128 direction;
    s128 position;
    f32 power;
    s128 kind;
    s64 serial;
};

/* Hits the player with a power of 80. */
void boss_ManagerRed::onDebugCircle()
{
    Entity *player = getPlayer();
    s64 serial = nextSerial();
    HitValues hit;
    hit.direction = 0;
    hit.position = 0;
    hit.power = 80.0f;
    hit.kind = 0;
    hit.serial = serial;
    player->onHit(this, 0, (const Hit *)&hit);
}

/* Stops the boss and lets something explode at the player. */
void boss_ManagerRed::onDebugCross()
{
    boss_bossBase_setState(boss, RED_READY, true);
    Exploade_create(Octaword_fromText("Dinamite"), "blue_dinamite", boss_getPlayerPosition(), vector(0.0f, 1.0f, 0.0f, 0.0f), this);
}

void boss_ManagerRed::onDebugTriangle()
{
}
#endif

extern "C" {

void boss_EnemyManagerRed_readParameters(boss_EnemyManagerRed *self)
{
    RedParam *param = Exdbb_RedParam_getRow(configPool_findTable("b_RedParam.exdb", Exdbb_RedParam_getTypeName()), 0);
    self->interval = param->emRespownTime;
    self->count = param->emZakoMax;
}
}

const char *boss_EnemyManagerRed::getStateName(s32 state)
{
    if (state <= 0)
        return boss_EnemyManagerRed_stateNames[state];
    return 0;
}

void boss_EnemyManagerRed::doUpdate()
{
    if (boss_areEnemiesAllowed()) {
        time += frameTime;
        if (interval <= time) {
            time = 0.0f;
            boss_throwEnemy("zako0", 1, "zak_gnd_chi", "", 10.0f);
        }
    }
}

/* Constructs all effects and sounds and gives them their names. The numbers behind the names of the effects are the way
 * they follow the boss (0 not at all, 8 with a point of the model) and which values they take over. */
inline boss_RedEffects::boss_RedEffects(boss_Red *owner)
{
    boss_Effect_init(&explosion, owner, "fx_bs5_exp1_m", 0, 0x70);
    boss_Effect_init(&takeOff, owner, "fx_bs5_jump1_m", 8, 0x61);
    boss_Attachment_setNode(&takeOff, "mark_koumon");
    boss_Effect_init(&landing, owner, "fx_bs5_jump2_m", 0, 0x70);
    boss_Effect_init(&sparks, owner, "fx_bs5_sparks1_m", 0, 0x70);
    boss_Effect_init(&smoke, owner, "fx_bs5_smoke1_m", 0, 0x70);
    boss_Effect_init(&guard, owner, "fx_bs5_gard1_m", 0, 0x70);
    boss_Effect_init(&fireLeft, owner, "fx_bs5_fire1_m", 8, 0x43);
    boss_Attachment_setNode(&fireLeft, "mark_clubL");
    boss_Effect_init(&fireRight, owner, "fx_bs5_fire1_m", 8, 0x43);
    boss_Attachment_setNode(&fireRight, "mark_clubR");
    /* matching device: a reference, so that the last call does not become a jump. */
    const u128 &fireScale = vector(0.7f, 0.7f, 0.7f, 0.0f);
    boss_Effect_setScale(&fireLeft, fireScale);
    boss_Effect_setScale(&fireRight, fireScale);
    boss_Effect_init(&strongBlow, owner, "fx_bs5_yarare1_m", 0, 0x70);
    boss_Effect_init(&blow, owner, "fx_bs5_yarare2_m", 0, 0x70);
    boss_Effect_init(&dust, owner, "fx_bs5_down1_m", 0, 0x70);
    boss_Effect_init(&waveCharge, owner, "fx_bs5_hadou1_m", 0, 0x30);
    boss_Effect_init(&flame, owner, "fx_bs5_kaen1_m", 0, 0x10);
    if (boss_Red_getStage() == RED_STAGE_A)
        boss_Effect_init(&demoFart, owner, "fx_dem_bs5a_onara1_m", 8, 1);
    else
        boss_Effect_init(&demoFart, owner, "fx_dem_bs5b_onara1_m", 8, 1);
    boss_Attachment_setNode(&demoFart, "mark_koumon");
    boss_Effect_init(&demoSmokeStart, owner, "fx_dem_bs5c_smoke1_m", 0, 0x30);
    boss_Effect_init(&demoSmoke[0], owner, "fx_dem_bs5c_smoke2_m", 0, 0x10);
    boss_Effect_init(&demoSmoke[1], owner, "fx_dem_bs5c_smoke2_m", 0, 0x10);
    boss_Effect_init(&demoSmoke[2], owner, "fx_dem_bs5c_smoke2_m", 0, 0x10);
    boss_Effect_init(&demoSmokeEnd, owner, "fx_dem_bs5c_smoke3_m", 0, 0x10);
    boss_Effect_setPosition(&demoSmokeStart, vector(0.0f, 47.0f, 174.0f, 0.0f));
    boss_Effect_setDirection(&demoSmokeStart, vector(0.0f, 0.0f, -1.0f, 0.0f));
    boss_Effect_setPosition(&demoSmoke[0], vector(0.0f, -613.0f, 352.0f, 0.0f));
    boss_Effect_setPosition(&demoSmoke[1], vector(0.0f, -620.0f, 366.0f, 0.0f));
    boss_Effect_setPosition(&demoSmoke[2], vector(0.0f, -626.0f, 383.0f, 0.0f));
    boss_Effect_setPosition(&demoSmokeEnd, vector(0.0f, -633.0f, 400.0f, 0.0f));

    if (boss_Red_getStage() == RED_STAGE_B) {
        boss_Effect_init(&trap[0], owner, "fx_bs5_shikake1_m", 0, 0x10);
        boss_Effect_init(&trap[1], owner, "fx_bs5_shikake1_m", 0, 0x10);
        boss_Attachment_start(&trap[0]);
        boss_Attachment_start(&trap[1]);
    }
    shake.runsWithoutOwner = true;
    shake.height = 1.0f;
    shake.swings = 1.0f;
    shake.seconds = 0.2f;
    shake.unknown_48 = 0.1f;

    boss_Sound_init(&swing1, owner, "BOS8900", 1);
    boss_Sound_init(&swing2, owner, "BOS8901", 1);
    boss_Sound_init(&swing3, owner, "BOS8902", 1);
    boss_Sound_init(&fart, owner, "BOS8903", 1);
    boss_Sound_init(&shout1, owner, "BOS8904", 1);
    boss_Sound_init(&shout2, owner, "BOS8905", 1);
    boss_Sound_init(&shout3, owner, "BOS8906", 1);
    boss_Sound_init(&comboEnd, owner, "BOS8907", 1);
    boss_Sound_init(&dizzy, owner, "BOS8908", 1);
    boss_Sound_init(&charge, owner, "BOS8909", 1);
    boss_Sound_init(&wave, owner, "BOS8910", 1);
    boss_Sound_init(&pain1, owner, "BOS8911", 1);
    boss_Sound_init(&pain2, owner, "BOS8912", 1);
    boss_Sound_init(&pain3, owner, "BOS8913", 1);
    boss_Sound_init(&pain4, owner, "BOS8914", 1);
    boss_Sound_init(&pain5, owner, "BOS8915", 1);
    boss_Sound_init(&sound8916, owner, "BOS8916", 1);
    boss_Sound_init(&guardHit, owner, "BOS8917", 1);
    boss_Sound_init(&guardBroken, owner, "BOS8918", 1);
    boss_Sound_init(&wait1, owner, "BOS8919", 1);
    boss_Sound_init(&wait2, owner, "BOS8920", 1);
    boss_Sound_init(&laugh1, owner, "BOS8921", 1);
    boss_Sound_init(&laugh2, owner, "BOS8922", 1);
    boss_Sound_init(&laugh3, owner, "BOS8923", 1);
    boss_Sound_init(&greetingFirst, owner, "BOS8924", 1);
    boss_Sound_init(&greetingAgain, owner, "BOS8925", 1);
    boss_Sound_init(&sound8926, owner, "BOS8926", 1);
    boss_Sound_init(&beaten1, owner, "BOS8927", 1);
    boss_Sound_init(&beaten2, owner, "BOS8928", 1);
    boss_Sound_init(&sound8929, owner, "BOS8929", 1);
    boss_Sound_init(&playerBeaten, owner, "BOS8930", 1);
    boss_Sound_init(&greetingB, owner, "BOS8934", 1);
    boss_Sound_init(&sound8935, owner, "BOS8935", 1);
    boss_Sound_init(&waveShot, owner, "BOS9000", 0);
    boss_Sound_init(&jump, owner, "BOS9001", 0);
    boss_Sound_init(&blowStart, owner, "BOS9002", 0);
    boss_Sound_init(&dash, owner, "BOS9003", 0);
    boss_Sound_init(&comboLast, owner, "BOS9004", 0);
    boss_Sound_init(&dizzySwing, owner, "BOS9005", 0);
    boss_Sound_init(&fire, owner, "BOS9006", 0);
    boss_Sound_init(&explosionSound, owner, "BOS9007", 0);
    boss_Sound_init(&comboVoice, owner, "red_vo_kokoga", 1);
    boss_Sound_init(&clearDemo, owner, "red_Ddemo", 1);
    comboEnd.replaces = true;
    pain1.replaces = true;
    pain2.replaces = true;
    pain3.replaces = true;
    pain4.replaces = true;
    pain5.replaces = true;
    guardHit.replaces = true;
    guardBroken.replaces = true;
    beaten1.replaces = true;
    beaten2.replaces = true;
    playerBeaten.replaces = true;
    comboVoice.replaces = true;
    clearDemo.replaces = true;
    clearDemo.atOwner = false;
    boss_Sound_init(&stars, owner, "COM2_Saru_PiyoPiyo", 0);
    stars.atOwner = false;
    boss_Sound_init(&fall, owner, "COM2_Landing_M", 0);
}

extern "C" void boss_Red_readParameters(boss_Red *self)
{
    void **table = configPool_findTable("b_RedParam.exdb", Exdbb_RedParam_getTypeName());
    RedParam *param = Exdbb_RedParam_getRow(table, boss_isRematch());
    self->fullEnergy = param->hpMax;
    self->releasePoint = param->releasePoint;
    self->guardStrength = param->gurdPointLimit;
    self->guardTime = param->guardTimeLimit;
    self->guardHitStop = param->gurdHitstop;
    self->moveTime = param->moveTimeLimit;
    self->moveEndDistance = param->moveCancelDistance;
    self->landingRadius = param->jumpHeatRadius;
    self->fartTime = param->onaraWait;
    self->jumpSpeed = param->jumpMoveSpeed;
    self->jumpMinDistance = param->jumpMoveMinDistance;
    self->comboStep = param->attackMoveDistance;
    self->dashLength = param->attackMoveDistance2;
    self->downBlinkTime = param->damageBlinking;
    self->unknown_560 = 0.1f;
}

const char *boss_Red::getStateName(s32 state)
{
    if (state <= RED_CAUGHT)
        return boss_Red_stateNames[state];
    return 0;
}

inline boss_Red::~boss_Red() throw()
{
    delete effects;
    effects = 0;
    delete (RedModel *)demoModel;
    boss_Lamp_remove(&lamp);
    boss_DizzyStars_show(&stars, 0);
    demoModel = 0;
}

void boss_Red::onKill()
{
    boss_bossBase_releaseModels(this);
    delete (RedModel *)demoModel;
    demoModel = 0;
    boss_Attachment_stop(&effects->stars);
}

/* He laughs. */
void boss_Red::onPlayerHurt()
{
    if (bossState != RED_DEMO) {
        if (bossState != RED_CLEAR_DEMO) {
            boss_RedEffects *all = effects;
            boss_Attachment_start(boss_pickSound(0, &all->laugh1, &all->laugh2, &all->laugh3, 0, 0));
        }
    }
}

/* If he lost his energy at the same time and lies on the ground, he does nothing any more, and no demo comes. The voice
 * should probably come while he still has energy: with this condition it is hardly ever heard. */
void boss_Red::onPlayerBeaten()
{
    s32 clearDemo = RED_CLEAR_DEMO;
    if (bossState != RED_DEMO && bossState != clearDemo && bossState != RED_DOWN) {
        if (energy.energy < 0.0f) {
            boss_Attachment_start(&effects->playerBeaten);
            return;
        }
    }
    if (bossState == RED_DOWN && energy.energy < 0.0f)
        boss_bossBase_setState(this, RED_READY, true);
}

void boss_Red::onInterrupt()
{
    boss_RedEffects *all = effects;
    boss_Attachment_start(boss_pickSound(0, &all->pain1, &all->pain2, &all->pain3, &all->pain4, &all->pain5));
}

/* The model flashes, stronger after a hit with a power from 10. */
void boss_Red::onDamage(f32 power)
{
    if (bossState == RED_WAIT_FOR_CATCH)
        return;
    if (power >= 10.0f)
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.65f, 1.0f);
    else
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.5f, 1.0f);
}

/* A hit stops him: RED_COUNTER. The next one during that state throws him over; only a player with costume 5 can stop him
 * five times more before that. */
void boss_Red::onFlinch()
{
    if (bossState == RED_COUNTER) {
        if (D_0064991C == 5 && counters < 5) {
            boss_bossBase_setState(this, RED_COUNTER, true);
            counters++;
        } else {
            boss_bossBase_setState(this, RED_DOWN, true);
            counters = 0;
        }
    } else {
        boss_bossBase_setState(this, RED_COUNTER, true);
        counters = 0;
    }
}

void boss_Red::onKnockDown()
{
    boss_bossBase_setState(this, RED_DOWN, true);
}

/* One number of a vector in memory: what is left of a class of the original. */
struct LaneOf {
    u128 *vector;
    s32 lane;
    u8 pad08[8];
};

extern "C" void simd_VectorElement_construct(LaneOf *self, u128 *vector, s32 lane);    /* its constructor */

/* matching device: read one number of a vector with the shift register, after three delay instructions. */
static inline f32 readLane(u128 vector, s32 lane)
{
    u128 shifted;
    f32 number;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane * 4), "r"(vector));
    asm("sll %0,%1,0" : "=r"(number) : "r"(shifted));
    return number;
}

static inline void setLane(LaneOf &out, u128 *vector, s32 lane, f32 number)
{
    out.vector = vector;
    out.lane = lane;
    *vector = simd_Vector_with(*vector, lane, number);
}

static inline f32 numberOf(LaneOf &from)
{
    return simd_Vector_get(*from.vector, from.lane);
}

static inline void writeLane(LaneOf &to, f32 number)
{
    s32 lane = to.lane;
    u128 *vector = to.vector;
    /* matching device: finish the clamp before fetching the vector. */
    asm("" : "+f"(number) : : "memory");
    *vector = simd_Vector_with(*vector, lane, number);
}

/* He floats above the ground, except on the bridge of boss5_c. */
static inline bool floats(const LaneOf &height)
{
    /* matching device: keep the flag across the question for the stage. */
    register bool result asm("s1") = false;
    if (readLane(*height.vector, height.lane) > 0.0f && boss_Red_getStage() != RED_STAGE_C)
        result = true;
    /* matching device: test the low byte in a temporary. */
    register s32 low asm("t7") = (u8)result;
    return low;
}

/* Runs the state. Then he moves the lights at his staff, keeps himself and the player inside the arena (90 units around
 * the middle in boss5_a and boss5_b, a bridge of 10 by 220 units in boss5_c), and gives the lamp its color. */
void boss_Red::doUpdate()
{
    WorldMatrix matrix;
    LaneOf leftLane, rightLane;
    LaneOf minX, readMinX, maxX, readMaxX;
    LaneOf minZ, readMinZ, maxZ, readMaxZ;
    LaneOf playerZ, writeZ, height, writeHeight;
    u128 leftEnd, rightEnd, place, player;

    boss_HitReaction_report(&reaction, this);
    boss_PlayerEnergy_watch(&playerEnergy, this);
    switch (bossState) {
    case RED_READY: break;
    case RED_DEMO: boss_Red_stateDemo(this); break;
    case RED_CLEAR_DEMO: boss_Red_stateClearDemo(this); break;
    case RED_WAIT: boss_Red_stateWait(this); break;
    case RED_MOVE: boss_Red_stateMove(this); break;
    case RED_COMBO: boss_Red_stateCombo(this); break;
    case RED_SOMERSAULT: boss_Red_stateSomersault(this); break;
    case RED_SHORT_ATTACK: boss_Red_stateShortAttack(this); break;
    case RED_DASH_ATTACK: boss_Red_stateDashAttack(this); break;
    case RED_FART_WAVE: boss_Red_stateFartWave(this); break;
    case RED_FIRE_WAVE: boss_Red_stateFireWave(this); break;
    case RED_JUMP: boss_Red_stateJump(this); break;
    case RED_FART: boss_Red_stateFart(this); break;
    case RED_FART_EXPLOSION: boss_Red_stateFartExplosion(this); break;
    case RED_FART_EXPLOSION_2: boss_Red_stateFartExplosion2(this); break;
    case RED_GUARD: boss_Red_stateGuard(this); break;
    case RED_COUNTER: boss_Red_stateCounter(this); break;
    case RED_DOWN: boss_Red_stateDown(this); break;
    case RED_WAIT_FOR_CATCH: boss_Red_stateWaitForCatch(this); break;
    case RED_CAUGHT: boss_Red_stateCaught(this); break;
    }
    boss_DizzyStars_update(&stars);
    timeSinceCombo += frameTime;
    if (!model)
        return;
    boss_ColorFlash_update(&flash);
    if (!flash.colors)
        Model_enableFog(boss_Puppet_getModel(model), 0);
    if (boss_Puppet_getModel(model)) {
        getPointMatrix(&matrix, boss_Puppet_getModel(model), "mark_clubL");
        leftEnd = matrix.row[3].q;
        getPointMatrix(&matrix, boss_Puppet_getModel(model), "mark_clubR");
        rightEnd = matrix.row[3].q;
        setLane(leftLane, &leftEnd, 3, fireLight.value);
        setLane(rightLane, &rightEnd, 3, fireLight.value);
        Scene_getLight(SceneManager_getFirst(getSceneManager()), leftLight)->setPosition(leftEnd);
        Scene_getLight(SceneManager_getFirst(getSceneManager()), rightLight)->setPosition(rightEnd);
    }
    switch (boss_Red_getStage()) {
    case RED_STAGE_A:
    case RED_STAGE_B: {
        if (boss_isLongerThan((u128 &)origin, 90.0f))
            (u128 &)origin = boss_limitLength((u128 &)origin, 90.0f);
        u128 next = add((u128 &)origin, push.step);
        if (boss_isLongerThan(next, 90.0f)) {
            /* He stands with his back to the wall: the push moves the player instead.
             * matching device: keep the place of the player in vf1 and the step in vf2, and its factor 1 in a vector. */
            register Vec from asm("vf1") = (Vec)boss_getPlayerPosition();
            u128 factor;
            asm("" : "=r"(factor) : "0"(1.0f));
            register Vec step asm("vf2") = __builtin_mips5900_vmulbc(15, (Vec)push.step, (Vec)factor, 1, (Vec)push.step);
            boss_pushPlayerTo((u128)__builtin_mips5900_vsub(15, from, step, from));
        } else {
            (u128 &)origin = next;
        }
        break;
    }
    case RED_STAGE_C:
        if (!staysOnBridge)
            return;
        /* matching device: one address of the place through all four limits. */
        register u128 *limited asm("s0") = &place;
        place = (u128 &)origin;
        minX.vector = limited;
        minX.lane = 0;
        simd_VectorElement_construct(&readMinX, limited, 0);
        writeLane(minX, numberOf(readMinX) >? -5.0f);
        simd_VectorElement_construct(&maxX, limited, 0);
        simd_VectorElement_construct(&readMaxX, limited, 0);
        writeLane(maxX, numberOf(readMaxX) <? 5.0f);
        simd_VectorElement_construct(&minZ, limited, 2);
        simd_VectorElement_construct(&readMinZ, limited, 2);
        writeLane(minZ, numberOf(readMinZ) >? -110.0f);
        simd_VectorElement_construct(&maxZ, limited, 2);
        simd_VectorElement_construct(&readMaxZ, limited, 2);
        writeLane(maxZ, numberOf(readMaxZ) <? 110.0f);
        (u128 &)origin = place;
        player = boss_getPlayerPosition();
        playerZ.vector = &player;
        playerZ.lane = 2;
        if (readLane(*playerZ.vector, playerZ.lane) <= -100.0f) {
            setLane(writeZ, &player, 2, -100.0f);
            boss_pushPlayerTo(player);
        }
        break;
    }
    boss_Lamp_setEnergy(&lamp, energy.energy / energy.full);
    height.vector = &(u128 &)origin;
    height.lane = 1;
    if (floats(height))
        setLane(writeHeight, &(u128 &)origin, 1, 0.0f);
}

static inline bool isSame(u128 a, u128 b)
{
    s32 same;
    /* matching device: the 64-bit half of the comparison is tested as a whole. */
    VuWords mask = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    typedef short Halves __attribute__((vector_size(16)));
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(bits));
    return same;
}

void *boss_Red::query(u128 part)
{
    if (isSame(part, D_006BF040))
        return boss_isMonkeyPartHidden() ? 0 : (boss_MonkeyPart *)this;
    return 0;
}

/* Matrices whose rows are copied from the first to the last. */
struct PlaceMatrix {
    u128 row[4];
    PlaceMatrix() {}
    PlaceMatrix(const PlaceMatrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
    operator const WorldMatrix &() const { return *(const WorldMatrix *)this; }
};

static inline PlaceMatrix translationInPlace(u128 position)
{
    PlaceMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = (u128)w;
    return PlaceMatrix(m);
}

static inline PlaceMatrix identityInPlace()
{
    PlaceMatrix m;
    Matrix_construct(&m);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud((VuDoublewords)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return PlaceMatrix(m);
}

/* The flash of the model, what he climbs in the demo or the wall, the shapes for hits, and in boss5_b the traps on their
 * switches. */
void boss_Red::doPreDraw()
{
    boss_ColorFlash_apply(&flash);
    if (demoModel) {
        boss_Puppet_update(demoModel);
        boss_Puppet_placeModel(demoModel);
        Puppet_draw(demoModel);
        {
            PlaceMatrix world = translationInPlace(demoModelPlace.value);
            Puppet_setMatrix(demoModel, world);
        }
        {
            PlaceMatrix world = identityInPlace();
            shadow_addAt(world, 4.0f, 1.0f);
        }
    }
    boss_ShapeList_enter(&shapes);
    if (model) {
        Puppet_setPosition(model, &origin);
        Puppet_setDirection(model, (u128 &)direction);
    }
    if (boss_Red_getStage() == RED_STAGE_B) {
        Octaword secondSwitch, firstSwitch;
        setName(&firstSwitch, "sw_kuru1_boss5_b");
        u128 first = (u128 &)entities_find(firstSwitch)->position;
        setName(&secondSwitch, "sw_kuru2_boss5_b");
        u128 second = (u128 &)entities_find(secondSwitch)->position;
        boss_Effect_setPosition(&effects->trap[0], first);
        boss_Effect_setPosition(&effects->trap[1], second);
    }
#ifdef VERSION_SCPS_15096
    if (model && demoRuns == true) {
        PlaceMatrix center;
        getPointMatrix(&center, boss_Puppet_getModel(model), "mark_center");
        u128 place = center.row[3];
        boss_enterMonkey(place, Octaword_fromText("ape_bs5_00"));
    }
#else
    if (model) {
        PlaceMatrix center;
        getPointMatrix(&center, boss_Puppet_getModel(model), "mark_center");
        u128 place = center.row[3];
        if (!demoRuns)
            boss_enterMonkey(place, Octaword_fromText("ape_bs5_00"));
        else
            boss_enterMonkey2(m2c_ee_vec4_bits(0.0f, 60.0f, 0.0f, 0.0f), Octaword_fromText("ape_bs5_00"));
    }
#endif
}

/* Delivers the hits of this frame. In a jump the player is held who is near the place
 * where he touched the ground last. */
void boss_Red::interact()
{
    boss_HitList_deliver(&hits);
    if (bossState != RED_JUMP)
        return;
    if (lands == true) {
        FoundShapes found;
        FoundObjects_constructInSphere(&found, boss_Effect_getPosition(&effects->landing), landingRadius, this, 4);
        for (s32 i = 0; i < found.count; i++) {
            if (isPlayer(found.entries[i].object)) {
                PlayerPart *player = (PlayerPart *)getPlayer()->query(D_006BF0A0);
                player->hold(1, 1, releasePoint);
            }
        }
    }
}

void boss_Red::onMonkey1C()
{
}

/* The net has him. */
void boss_Red::onCaught()
{
    boss_DebugMenus_release(&debugMenus);
    boss_bossBase_setState(this, RED_CAUGHT, true);
    Puppet_setContext(model, 13);
    boss_markMonkey(Octaword_fromText("ape_bs5_00"));
}

void boss_Red::followNet(u128, const WorldMatrix *net)
{
    (u128 &)origin = net->row[3].q;
}

static inline bool canBeHit(boss_Red *self) { return (u32)self->state < ENTITY_DEAD; }
static inline bool isReady(boss_Red *self) { return self->unknown_7B && self->cooldown <= 0.0f; }

/* Takes the power of a hit from his energy. All hits of one frame are measured from the same energy, so that only the
 * strongest counts; false if a stronger one was there before. */
static inline bool takeEnergy(boss_Red *self, f32 power)
{
    f32 left = self->energy.before - power;
    if (self->energy.energy < left)
        return false;
    self->energy.energy = left;
    return true;
}

/* A direction without its height, length 1. */
static inline Vec levelDirection(u128 direction)
{
    s128 xy;
    /* matching device: put a zero into the second lane before the length is measured. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(direction));
    Vec v = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(direction, direction), xy);
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, sum, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, sum);
}

static inline void showGuard(boss_Red *self)
{
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 0.0f);
    Vec raised = __builtin_mips5900_vadd(15, self->origin, up, self->origin);
    boss_Effect_setPosition(&self->effects->guard, (u128)raised);
    boss_Effect_setDirection(&self->effects->guard, (u128)self->direction);
    boss_Attachment_start(&self->effects->guard);
}

/* He slides back for half a second. */
static inline void slideBack(boss_Red *self, const Hit *hit, f32 speed)
{
    f32 seconds = 0.5f;
    Vec direction = levelDirection((u128 &)hit->direction);
    self->push.speed = speed;
    self->push.step = 0;
    self->push.time = seconds;
    self->push.direction = direction;
}

/* The hit breaks his guard: he turns to where it came from. */
static inline void breakGuard(boss_Red *self, const Hit *hit)
{
    boss_bossBase_setState(self, RED_COUNTER, true);
    f32 speed = hit->power * 4.0f;
    Vec zero = __builtin_mips5900_vsub(15, vuUnitW, vuUnitW, vuUnitW);
    Vec reverse = __builtin_mips5900_vsub(15, zero, (Vec)(u128 &)hit->direction, zero);
    self->unknown_1A1 = false;
    self->unknown_1A0 = false;
    self->guards = false;
    (u128 &)self->direction = (u128)reverse;
    slideBack(self, hit, speed);
}

/* matching device: a hit as five whole vectors, for the order of the copy. */
struct HitBits {
    s128 row[5];
};

/*
 * A hit from an enemy has no effect, and each blow counts once. What else happens depends on what he does:
 *   he waits for it (guardsAll, guardsShots)
 *                 he begins to guard
 *   he guards     the hit only adds to guardDamage and pushes him back. With costume 5 the second hit breaks the guard,
 *                 without it one with a power above 10
 *   otherwise     he loses energy; without energy he goes down, or in boss5_c the clear demo begins
 * Returns 0 for no effect, 1 if it counts, 2 for a hit without damage, 3 if a shot is thrown back.
 */
s32 boss_Red::onHit(Entity *source, s32, const Hit *hit)
{
    if (!boss_isPlayerAlive())
        return 0;
    if (!canBeHit(this))
        return 0;
    if (m2c_ee_eq128(hit->kind, D_006BF0B0))
        return 2;
    if (!isReady(this))
        return 0;
    boss_HitHistory *history = &lastHits;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    s32 next = lastHits.next;
    s32 slot = history->next;
    lastHits.next = next == 7 ? 0 : next + 1;
    (HitBits &)history->hit[slot] = (const HitBits &)*hit;

    if (guardsAll || (guardsShots && isSlingshot(source))) {
        boss_bossBase_setState(this, RED_GUARD, true);
        showGuard(this);
        boss_Attachment_start(&effects->guardHit);
        return isSlingshot(source) ? 3 : 2;
    }
    if (guards && !guardBroke) {
        guardDamage += hit->power;
        showGuard(this);
        if (bossState == RED_GUARD)
            boss_Puppet_play(model, "GuardNB");
        if (D_0064991C == 5) {
            if (guardHits > 0) {
                boss_Attachment_start(&effects->guardBroken);
                breakGuard(this, hit);
            }
            guardHits++;
        } else if (hit->power > 10.0f && !isSlingshot(source)) {
            breakGuard(this, hit);
        } else {
            boss_Attachment_start(&effects->guardHit);
        }
        u128 player = boss_getPlayerPosition();
        LaneOf height;
        height.vector = &player;
        height.lane = 1;
        if (readLane(*height.vector, height.lane) >= 5.0f) {
            if (boss_getDistanceToPlayer((u128 &)origin) <= 40.0f)
                boss_bossBase_setState(this, RED_SOMERSAULT, true);
        } else {
            slideBack(this, hit, hit->power);
        }
        return 2;
    }

    if (bossState != RED_WAIT_FOR_CATCH) {
        if (bossState == RED_CAUGHT)
            return 1;
        DamageReceiver_getReaction(resistances, hit);
        f32 power = hit->power;
        boss_HitReaction_hit(&reaction, power);
        if (!takeEnergy(this, power))
            return 1;
        if (energy.energy < 0.0f) {
            reaction.flinch = false;
            reaction.knockDown = false;
            enemies = 0;
            boss_Cutin_cancel();
            if (boss_Red_getStage() == RED_STAGE_C)
                boss_bossBase_setState(this, RED_CLEAR_DEMO, true);
            else
                boss_bossBase_setState(this, RED_DOWN, true);
            boss_Red_clearFog(this);
        }
    }
    return 1;
}

void *boss_Red::getProfile()
{
    Octaword name = D_006BF0E0;
    void *table = configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName());
    return ExdbMonkeyProfile_findRow(table, name);
}

s32 boss_Red::getMonkeyValue04()
{
    return 2;
}

f32 boss_Red::getMonkeyValue08()
{
    return -1.0f;
}

f32 boss_Red::getMonkeyValue0C()
{
    return -1.0f;
}

void boss_Red::onMonkey14()
{
}

s32 boss_Red::getMonkeyValue18()
{
    return 0;
}

/* ---- The states -------------------------------------------------------------------------------------------------- */

/* A pole that the player climbs to the next stage. */
struct BarRequest {
    Octaword unknown_00;
    Octaword motion[2];     /* 0x20: how the player holds it */
    Octaword model;         /* 0x60 */
    Octaword unknown_80;
    f32 unknown_A0;         /* -1 */
    f32 height;             /* 0xA4: units (probably) */
    f32 unknown_A8;         /* 50 */
};

extern "C" {
void BarRequest_construct(BarRequest *self);

/* vector() with other types.
 * matching device: the halves as plain quadwords, for the choice of registers in the two long demos. */
static inline s128 vectorBits(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((VuWords)zw, (VuWords)xy);
}

static inline void playMotion(boss_Red *self, const char *motion) { boss_Puppet_play(self->model, motion); }
static inline void nextStep(boss_Red *self) { boss_bossBase_advance(self, BOSS_STEP); }
static inline f32 stepTime(boss_Red *self) { return boss_bossBase_getTime(self, BOSS_STEP); }

static inline void guardAgainst(boss_Red *self, bool all, bool shots)
{
    self->guardsAll = all;
    self->guardsShots = shots;
}

static inline void setReaction(boss_Red *self, s32 flinches, s32 addsUp)
{
    boss_HitReaction_setFlinches(&self->reaction, flinches);
    boss_HitReaction_setAddsUp(&self->reaction, addsUp);
}

static inline void stopFire(boss_Red *self)
{
    boss_Attachment_stop(&self->effects->fireLeft);
    boss_Attachment_stop(&self->effects->fireRight);
}

/* The ends of the staff burn, and the two lights there come up in 2 seconds. */
static inline void burn(boss_Red *self)
{
    f32 brightness = 4.0f;
    f32 seconds = 2.0f;
    self->fireLight.target = brightness;
    self->fireLight.time = seconds;
    self->fireLight.speed = (brightness - self->fireLight.value) / seconds;
}

/* The lights go out in 2 seconds. */
static inline void dimLight(boss_Red *self)
{
    f32 seconds = 2.0f;
    self->fireLight.target = 0.0f;
    self->fireLight.time = seconds;
    self->fireLight.speed = -self->fireLight.value / seconds;
}

/* matching device: an inline function with parameters sets the zeros in the original order. */
static inline void startOneOf(s32 silence, boss_Sound *first, boss_Sound *second, boss_Sound *third, f32 seconds)
{
    boss_Attachment_startAfter(boss_pickSound(silence, first, second, third, 0, 0), seconds);
}

static inline void chooseNext(boss_Red *self)
{
    boss_bossBase_setState(self, boss_Red_chooseNextState(self, 0), true);
}

static inline void turnToPlayer(boss_Red *self, f32 share)
{
    (u128 &)self->direction = boss_slerpDirection((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), share);
}

static inline void killEnemies(s32 &mask)
{
    EntityKinds_constructFromFour(&mask, ENTITY_ENEMY, 0, 0, 0);
    entities_killKinds(mask);
}

static inline void hideShutter(Octaword &name, const char *text)
{
    setName(&name, text);
    if (Entity *shutter = entities_find(name))
        MessagePipe_sendText((MessagePipe *)shutter->query(D_006BF1A0), "disp_off");
}

static inline void openWarp(Octaword &name, const char *text, Octaword &message)
{
    setName(&name, text);
    if (Entity *warp = entities_find(name)) {
        if (MessagePipe *pipe = (MessagePipe *)warp->query(D_006BF1A0)) {
            message = D_006BF1B0;
            MessagePipe_send(pipe, message);
        }
    }
}

/* The end of the demo, or the player skipped it: he is gone, the pole stands there, the game goes on. */
static inline __attribute__((always_inline)) void endDemo(boss_Red *self, Octaword &name, BarRequest &pole, bool skipped)
{
    music_fadeTo(1.0f, 0.33f);
    screenFade_hideBars();
#ifndef VERSION_SCPS_15096
    if (skipped)
        screenFade_fromBlack(0.3f);
#endif
    boss_DemoEvent_end(&self->event);
    boss_releasePlayer();
    nextStep(self);
#ifndef VERSION_SCPS_15096
    if (!skipped)
        (s128 &)self->origin = vectorBits(0.0f, 0.0f, 0.0f, 0.0f);
#endif
    boss_pushPlayerTo(vectorBits(0.0f, 0.0f, -80.0f, 0.0f));
    boss_switchCamera("FixCamera", skipped ? 0.8f : 0.0f);
    self->stepDelay = 1.2f;
    BarRequest_construct(&pole);
    setName(&name, "hug1");
    pole.motion[0] = name;
    setName(&name, "hug1");
    pole.motion[1] = name;
    setName(&name, "dem_bs5a_nobori_m");
    pole.model = name;
    setName(&name, "");
    pole.unknown_80 = name;
    BarEntity_create(pole);
    if (skipped) {
        boss_createItems();
        boss_enableGenie();
    }
    Puppet_show(self->model, 0);
    boss_Lamp_show(&self->lamp, 0);
    if (skipped)
        (s128 &)self->origin = vectorBits(0.0f, 1000.0f, 0.0f, 0.0f);
    boss_Attachment_stop(&self->effects->demoFart);
    if (skipped) {
        boss_Attachment_stop(&self->effects->waveShot);
    } else {
        boss_createItems();
        boss_enableGenie();
    }
}

/*
 * The end of a fight in boss5_a and boss5_b: after about 11 seconds he flies off with a fart. The warp to the next
 * stage opens, and a pole appears that the player climbs. The button that skips demos ends it at once. The branch for
 * boss5_c is never used: there boss_Red_stateClearDemo plays the same motions.
 */
void boss_Red_stateDemo(boss_Red *self)
{
    Octaword modelName, warpName, name;
    BarRequest pole;
    s32 mask, mask2;

    switch (self->activeStep()) {
    case 0: /* the picture goes dark; not if the player was beaten at the same time */
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, RED_READY, true);
            return;
        }
        screenFade_toBlack(0.5f);
        boss_holdPlayer();
        stageCommand_beginModelEvent(&self->event);
        nextStep(self);
        self->stepDelay = 0.5f;
        break;
    case 1: /* the speech is opened, small enemies go */
        switch (boss_Red_getStage()) {
        case RED_STAGE_A:
            boss_Stream_play(&self->speech, "D_S007");
            break;
        case RED_STAGE_B:
            boss_Stream_play(&self->speech, "D_S008");
            break;
        }
        nextStep(self);
        killEnemies(mask);
        break;
    case 2: /* waits for the sound from the disc */
#ifdef VERSION_SCPS_15096
        self->demoRuns = false;
#else
        self->demoRuns = true;
#endif
        if (boss_Stream_hasStarted(&self->speech)) {
            nextStep(self);
            boss_disableGenie();
        }
        break;
    case 3: { /* the camera and the motions begin */
        screenFade_fromBlack(0.5f);
        if (!self->demoModel) {
            RedModel *climbed = (RedModel *)_Znwj(sizeof(RedModel));
            setName(&modelName, "dem_bs5a_nobori_m");
            boss_Puppet_construct(climbed, self, modelName, boss_Red_climbMotions, 1);
            self->demoModel = climbed;
            boss_Puppet_play(climbed, "Start");
            u128 start = vectorBits(0.0f, 40.0f, 0.0f, 0.0f);
            u128 end = vectorBits(0.0f, 0.0f, 0.0f, 0.0f);
            self->demoModelPlace.value = start;
            self->demoModelPlace.target = end;
            self->demoModelPlace.time = 2.0f;
            self->demoModelPlace.speed = scaled(subtract(end, start), 0.5f);
        }
        self->unknown_5A0 = vectorBits(0.0f, 0.0f, 0.0f, 0.0f);
        music_fadeTo(0.4f, 0.33f);
        nextStep(self);
        switch (boss_Red_getStage()) {
        case RED_STAGE_A:
            boss_holdPlayer();
            self->camera = new boss_Util_MotionCamera(boss_Red_demoCamerasA, 2, "boss5_a_demoCAM");
            playMotion(self, "Demo");
            boss_Attachment_startAfter(&self->effects->demoFart, 10.66f);
            self->stepDelay = 14.0f;
            openWarp(warpName, "warp_AtoB", name);
            boss_Attachment_startAfter(&self->effects->waveShot, 10.6f);
            boss_setEnemiesAllowed(0);
            break;
        case RED_STAGE_B:
            boss_holdPlayer();
            self->camera = new boss_Util_MotionCamera("dem_bs5b_cam1_m", "boss5_b_demoCAM");
            playMotion(self, "Demo2");
            Scene_removeFog(SceneManager_getFirst(getSceneManager()));
            boss_Attachment_startAfter(&self->effects->demoFart, 12.0f);
            self->stepDelay = 14.5f;
            openWarp(warpName, "warp_BtoC", modelName);
            boss_Attachment_startAfter(&self->effects->waveShot, 12.0f);
            hideShutter(name, "amado1_1_boss5_b");
            hideShutter(name, "amado1_2_boss5_b");
            hideShutter(name, "amado1_3_boss5_b");
            hideShutter(name, "amado1_4_boss5_b");
            hideShutter(name, "amado1_1_boss5_b"); /* so in the original; amado2_1 was probably meant */
            hideShutter(name, "amado2_2_boss5_b");
            hideShutter(name, "amado2_3_boss5_b");
            hideShutter(name, "amado2_4_boss5_b");
            break;
        case RED_STAGE_C:
            self->camera = new boss_Util_MotionCamera(boss_Red_demoCamerasC, 3, "boss5_c_demoCAM");
            playMotion(self, "Demo3");
            self->stepDelay = 7.5f;
            break;
        }
        boss_Util_MotionCamera_setUsesZoom(self->camera, 1);
        boss_switchCamera("CtrlCam", 0.0f);
        (s128 &)self->direction = vectorBits(0.0f, 0.0f, 1.0f, 0.0f);
        (s128 &)self->origin = vectorBits(0.0f, 0.0f, 0.0f, 0.0f);
        boss_pushPlayerTo(vectorBits(0.0f, 0.0f, 80.0f, 0.0f));
        screenFade_showBars(0);
        self->enemies = 0;
        killEnemies(mask2);
        self->fireLight.time = 1.0f;
        self->fireLight.target = 0.0f;
        self->fireLight.speed = -self->fireLight.value;
        stopFire(self);
        break;
    }
    case 4: /* the time of the demo is over */
        endDemo(self, name, pole, false);
        break;
    case 5: /* he stays out of the way until the stage ends */
        break;
    }
    if (boss_isSkipPressed() && self->step != 5 && self->step >= 3) {
        self->demoModelPlace.value = vectorBits(0.0f, 0.0f, 0.0f, 0.0f);
        self->demoModelPlace.time = 0.0f;
        boss_Puppet_setTime(self->model, 0, Puppet_getMotionLength(self->model, 0, 0));
        boss_Stream_stop(&self->speech);
        boss_Attachment_stop(&self->effects->waveShot);
        endDemo(self, name, pole, true);
    }
}

static inline void showScenery(Octaword &name, const char *object, bool visible)
{
    void *scene = SceneManager_getFirst(getSceneManager());
    setName(&name, object);
    Scene_findModel(scene, name)->visible = visible;
}

/* The matrix that moves by a vector; work is the matrix in which it is made. */
static inline void setTranslation(PlaceMatrix &out, PlaceMatrix &work, u128 way)
{
    struct Rows {
        u128 x;
        VuDoublewords y;
        u128 z;
        Vec w;
    } &m = (Rows &)work, &to = (Rows &)out;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)way, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (u128)x;
    m.y = y;
    m.z = (u128)z;
    to.x = m.x;
    to.y = m.y;
    to.z = m.z;
    to.w = m.w;
}

/* The player stands 450 units outside below the bridge, he lies before it. */
static inline __attribute__((always_inline)) void endClearDemo(boss_Red *self, WorldMatrix &work, WorldMatrix &place,
                                                              PlaceMatrix &translation, bool skipped)
{
    if (skipped)
        boss_Attachment_stop(&self->effects->clearDemo);
    boss_DemoEvent_end(&self->event);
    setTranslation(translation, (PlaceMatrix &)work, vectorBits(0.0f, -630.0f, 450.0f, 0.0f));
    makeLookMatrix(&work, vectorBits(0.0f, 0.0f, -1.0f, 0.0f));
    Matrix_construct(&place);
    Matrix_multiply(&place, &translation, &work);
    boss_placePlayer(place, 1);
    boss_switchCamera("FixCamera", 0.0f);
    boss_enableAndRecallGenie();
    (s128 &)self->origin = vectorBits(0.0f, -632.0f, 400.0f, 0.0f);
    boss_bossBase_setState(self, RED_WAIT_FOR_CATCH, true);
    boss_Attachment_start(&self->effects->stars);
    if (skipped)
        screenFade_fromWhite(0.2f);
    boss_DizzyStars_show(&self->stars, 1);
    if (!skipped)
        screenFade_fromWhite(0.2f);
}

/* The end of the last fight, in boss5_c: he crashes through the red wall and falls about 630 units. There he waits to be
 * caught. */
void boss_Red_stateClearDemo(boss_Red *self)
{
    Octaword name, firstName;
    WorldMatrix first;
    PlaceMatrix translation;
    WorldMatrix second;
    s32 mask;

    switch (self->activeStep()) {
    case 0: { /* a model that breaks replaces the wall; camera, motions and smoke begin */
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, RED_READY, true);
            return;
        }
        void *scene = SceneManager_getFirst(getSceneManager());
        setName(&firstName, "a_bs5_c_redkabe");
        Scene_findModel(scene, firstName)->visible = false;
        showScenery(name, "a_bs5_c_redkabe_koware", false);
        showScenery(name, "bs5_c_tower01", true);
        showScenery(name, "bs5_c_tower02", true);
        boss_Motion_set(&self->demoMotion, "eff_cube");
        self->unknown_5A0 = vectorBits(0.0f, 0.0f, 0.0f, 0.0f);
        RedModel *wall = (RedModel *)_Znwj(sizeof(RedModel));
        setName(&firstName, "dem_bs5c_wall_m");
        boss_Puppet_construct(wall, self, firstName, boss_Red_wallMotions, 1);
        self->demoModel = wall;
        boss_Puppet_play(wall, "Start");
        music_fadeTo(0.4f, 0.33f);
        nextStep(self);
        boss_holdPlayer();
        self->camera = new boss_Util_MotionCamera(boss_Red_clearDemoCameras, 3, "boss5_c_demoCAM");
        playMotion(self, "Demo3");
        self->stepDelay = 7.5f;
        boss_Util_MotionCamera_setUsesZoom(self->camera, 1);
        boss_switchCamera("CtrlCam", 0.0f);
        (s128 &)self->origin = vectorBits(0.0f, 0.0f, 0.0f, 0.0f);
        (s128 &)self->direction = vectorBits(0.0f, 0.0f, 1.0f, 0.0f);
        boss_pushPlayerTo(vectorBits(0.0f, 0.0f, 80.0f, 0.0f));
        screenFade_showBars(0);
        stageCommand_beginModelEvent(&self->event);
        self->enemies = 0;
        killEnemies(mask);
        self->staysOnBridge = false;
        boss_Attachment_start(&self->effects->clearDemo);
        self->fireLight.time = 1.0f;
        self->fireLight.target = 0.0f;
        self->fireLight.speed = -self->fireLight.value;
        stopFire(self);
        boss_Attachment_startAfter(&self->effects->demoSmokeStart, 0.066666663f);
        boss_Attachment_startAfter(&self->effects->demoSmoke[0], 3.133333f);
        boss_Attachment_startAfter(&self->effects->demoSmoke[1], 3.5999997f);
        boss_Attachment_startAfter(&self->effects->demoSmoke[2], 4.0999994f);
        boss_Attachment_startAfter(&self->effects->demoSmokeEnd, 4.6333327f);
        break;
    }
    case 1: /* until the camera has finished */
        if (self->camera->ended)
            nextStep(self);
        break;
    case 2:
        endClearDemo(self, second, first, translation, false);
        break;
    }
    if (boss_isSkipPressed())
        endClearDemo(self, first, second, translation, true);
}

/* Stands for at least 3 seconds and turns to the player. Whoever hits him meanwhile meets his guard. */
void boss_Red_stateWait(boss_Red *self)
{
    switch (self->activeStep()) {
    case 0: {
        playMotion(self, "Taiki");
        nextStep(self);
        boss_RedEffects *all = self->effects;
        self->guardsAll = true;
        boss_Attachment_start(boss_pickSound(2, &all->wait1, &all->wait2, 0, 0, 0));
        return;
    }
    case 2:
        guardAgainst(self, false, false);
        chooseNext(self);
        return;
    case 1:
        turnToPlayer(self, 2.0f * self->frameTime);
        if (stepTime(self) > 3.0f) {
            if (boss_Puppet_hasPlayed(self->model, 0)) {
                boss_bossBase_advance(self, BOSS_STEP);
                return;
            }
        } else {
            return;
        }
        break;
    }
}

/* The rotation about Y. */
static inline PlaceMatrix rotationY(f32 angle)
{
    PlaceMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = vector(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return PlaceMatrix(m);
}

/* A direction in the world of a matrix. */
static inline u128 transform(const PlaceMatrix &m, u128 vector)
{
    Vec v = (Vec)vector;
    s128 x = m.row[0], y = m.row[1], z = m.row[2], w = m.row[3];
    Vec sum = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)y, v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)z, v, 4, sum);
    return (u128)__builtin_mips5900_vmaddbc(15, sum, (Vec)w, v, 8, sum);
}

static inline bool isPlayerNear(boss_Red *self) { return boss_getDistanceToPlayer((u128 &)self->origin) < self->moveEndDistance; }

/* Walks sideways around the player, to the left or to the right, with 15 units per second. Ends after moveTime or when
 * the player is near. */
void boss_Red_stateMove(boss_Red *self)
{
    switch (self->activeStep()) {
    case 0:
        if (!Random_int(gameRandom, 0, 2)) {
            self->moveAngle = 1.5707964f;
            playMotion(self, "MoveL");
        } else {
            self->moveAngle = -1.5707964f;
            playMotion(self, "MoveR");
        }
        nextStep(self);
        self->guardsAll = true;
        break;
    case 1: {
        turnToPlayer(self, self->frameTime * 2.0f);
        /* matching device: the speed before the rotation, for the order in which the vectors are loaded. */
        f32 speed = 15.0f;
        u128 way = scaled(scaled(transform(rotationY(self->moveAngle), (u128 &)self->direction), speed), self->frameTime);
        (u128 &)self->origin = add((u128 &)self->origin, way);
        if (stepTime(self) > self->moveTime)
            nextStep(self);
        if (isPlayerNear(self))
            nextStep(self);
        break;
    }
    case 2:
        guardAgainst(self, false, false);
        chooseNext(self);
        break;
    }
}

/*
 * After a cut-in: six blows with the burning staff, each with a dash of comboStep units in 0.1 seconds, and a last one
 * in a circle. Then he is dizzy for the length of the motion "Furafura". All blows have one serial number: together
 * they hit the player once. The next combo comes when timeSinceCombo has reached the limit again.
 */
void boss_Red_stateCombo(boss_Red *self)
{
    switch (self->activeStep()) {
    case 0:
        self->unknown_58D = true;
        self->timeSinceCombo = 0.0f;
        self->blows.hit = false;
        playMotion(self, "Combo1");
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        self->blows.number = 0;
        self->blows.hit = false;
        self->blows.count = 0;
        boss_Attachment_start(&self->effects->fireLeft);
        boss_Attachment_start(&self->effects->fireRight);
        burn(self);
        boss_Cutin_create("UI_red_cutin1_m", 1, 0.4f);
        boss_Attachment_startAfter(&self->effects->comboVoice, 0.7f);
        self->cooldown = 1.0f;
        self->blows.serial = nextSerial();
        setReaction(self, 0, 0);
        guardAgainst(self, false, false);
        break;
    case 1: { /* the next blow */
        sprintf(self->blows.motion, "Combo%d", self->blows.number + 2);
        self->blows.count++;
        self->blows.number++;
        if (self->blows.number == 6)
            self->blows.number = 0;
        playMotion(self, self->blows.motion);
        self->dash.value = (u128 &)self->origin;
        self->dash.time = 0.1f;
        u128 target = add((u128 &)self->origin, scaled((u128 &)self->direction, self->comboStep));
        self->dash.target = target;
        self->dash.speed = scaled(subtract(target, self->dash.value), 1.0f / 0.1f);
        nextStep(self);
        boss_Attachment_start(&self->effects->dash);
        startOneOf(0, &self->effects->shout1, &self->effects->shout2, &self->effects->shout3, 1.0f);
        break;
    }
    case 2: {
        (u128 &)self->origin = self->dash.value;
        if (stepTime(self) >= 0.1f)
            nextStep(self);
        if (self->hits.hit && !self->blows.hit) { /* the first of them that hits */
            self->blows.hit = true;
            boss_Effect_setPosition(&self->effects->strongBlow, add((u128 &)getPlayer()->position, vector(0.0f, 15.0f, 0.0f, 0.0f)));
            boss_Attachment_start(&self->effects->strongBlow);
            boss_Attachment_start(&self->effects->shake);
        }
        u128 point = add(add((u128 &)self->origin, vector(0.0f, 15.0f, 0.0f, 0.0f)), scaled((u128 &)self->direction, 5.0f));
        boss_HitList_addSphere(&self->hits, point, self,
                      boss_makeHit("dashAttack", (u128 &)self->direction, (u128 &)self->origin, self->blows.serial), 15.0f);
        break;
    }
    case 3:
        turnToPlayer(self, 0.05f);
        if (boss_Puppet_hasPlayed(self->model, 0)) {
            nextStep(self);
            if (self->blows.count >= 6)
                boss_bossBase_setStep(self, 5);
        }
        if (self->hits.hit)
            self->blows.hit = true;
        break;
    case 4:
        boss_bossBase_setStep(self, 1);
        break;
    case 5: { /* the last blow */
        setReaction(self, 1, 1);
        guardAgainst(self, false, false);
        boss_Attachment_start(&self->effects->comboEnd);
        boss_Attachment_startAfter(&self->effects->comboLast, 0.2f);
        bool odd = self->blows.number & 1;
        playMotion(self, odd ? "ComboFinL" : "ComboFinR");
        nextStep(self);
        self->stepDelay = 0.2f;
        break;
    }
    case 6: {
        u128 up = vector(0.0f, 15.0f, 0.0f, 0.0f);
        boss_HitList_addSphere(&self->hits, add((u128 &)self->origin, up), self,
                      boss_makeHit("comboAttack1", (u128 &)self->direction, (u128 &)self->origin, self->blows.serial), 20.0f);
        if (stepTime(self) >= 1.5f)
            self->unknown_1A1 = true;
        if (stepTime(self) > 2.0f) {
            stopFire(self);
            dimLight(self);
            nextStep(self);
        }
        if (self->hits.hit && !self->blows.hit) { /* the first of them that hits */
            self->blows.hit = true;
            boss_Effect_setPosition(&self->effects->strongBlow, add((u128 &)getPlayer()->position, up));
            boss_Attachment_start(&self->effects->strongBlow);
        }
        break;
    }
    case 7:
        if (boss_Puppet_hasPlayed(self->model, 0)) {
            self->timeSinceCombo = 0.0f;
            nextStep(self);
        }
        break;
    case 8:
        boss_Attachment_start(&self->effects->dizzy);
        boss_Attachment_start(&self->effects->dizzySwing);
        self->unknown_1A1 = true;
        playMotion(self, "Furafura");
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        break;
    case 9:
        self->unknown_1A1 = false;
        nextStep(self);
        break;
    case 10:
        boss_Red_getStage();
        chooseNext(self);
        break;
    }
}
}

extern "C" {

static inline s128 raisedBy(boss_Red *self, f32 height)
{
    return (s128)add((u128 &)self->origin, vector(0.0f, height, 0.0f, 0.0f));
}

/* A point in front of him, at the height of his feet. */
static inline u128 pointAhead(boss_Red *self, f32 distance)
{
    Vec forward = self->direction;
    Vec place = self->origin;
    Vec way = __builtin_mips5900_vmulf(15, forward, distance, forward);
    return (u128)__builtin_mips5900_vadd(15, place, way, place);
}

static inline u128 pointAheadAndUp(boss_Red *self, f32 distance, f32 height)
{
    Vec place = (Vec)raisedBy(self, height);
    Vec forward = self->direction;
    Vec way = __builtin_mips5900_vmulf(15, forward, distance, forward);
    return (u128)__builtin_mips5900_vadd(15, place, way, place);
}

static inline void resetGuard(boss_Red *self)
{
    self->guards = false;
    self->guardBroke = false;
    self->guardDamage = 0.0f;
    self->guardSeconds = 0.0f;
    self->guardHits = 0;
}

/* His answer when the player is above him while he guards (onHit). Out of the state RED_GUARD it is an attack with a
 * shout, which hits the player within 40 units; out of any other state only the motion. */
void boss_Red_stateSomersault(boss_Red *self)
{
    switch (self->activeStep()) {
    case 0: {
        stopFire(self);
        f32 change = -self->fireLight.value;
        f32 seconds = 2.0f;
        self->fireLight.target = 0.0f;
        guardAgainst(self, false, false);
        self->fireLight.time = seconds;
        self->guards = false;
        self->fireLight.speed = change / seconds;
        if (self->previousState == RED_GUARD) {
            boss_Attachment_start(&self->effects->shout1);
            playMotion(self, "Solt1");
            nextStep(self);
            self->stepDelay = 0.2f;
        } else {
            playMotion(self, "Solt2");
            boss_bossBase_setStep(self, 2);
        }
        Puppet_setRate(self->model, 0, 1.5f);
        setReaction(self, 0, 0);
        break;
    }
    case 1: {
        Entity *player = getPlayer();
        if (boss_getDistanceToPlayer((u128 &)self->origin) < 40.0f) {
            Hit hit = boss_makeHit("somersault", 0, 0, nextSerial());
            player->onHit(self, 0, &hit);
            boss_Effect_setPosition(&self->effects->blow, add((u128 &)player->position, vector(0.0f, 15.0f, 0.0f, 0.0f)));
            boss_Attachment_start(&self->effects->blow);
        }
        nextStep(self);
        self->stepDelay = 0.2f;
        break;
    }
    case 2:
        if (boss_Puppet_hasPlayed(self->model, 0))
            nextStep(self);
        break;
    case 3:
        guardAgainst(self, false, false);
        Puppet_setRate(self->model, 0, 1.0f);
        chooseNext(self);
        break;
    }
}

/* One blow after 0.45 seconds: for 0.15 seconds the left end of the staff hits within 15 units. */
void boss_Red_stateShortAttack(boss_Red *self)
{
    WorldMatrix staff, point;
    Matrix_construct(&staff);
    /* matching device, in the whole function: both ends of setReaction share one last call, with variables of their own. */
    boss_HitReaction *reaction, *first, *second;
    s32 addsUp;
    s32 step = self->activeStep();
    switch (step) {
    case 0: {
        first = &self->reaction;
        playMotion(self, "Short");
        nextStep(self);
        self->stepDelay = 0.45f;
        boss_Attachment_startAfter(&self->effects->swing3, 0.45f);
        boss_Attachment_startAfter(&self->effects->blowStart, 0.45f);
        guardAgainst(self, false, true);
        self->unknown_7B = true;
        self->cooldown = 0.3f;
        boss_HitReaction_setFlinches(first, 0);
        reaction = first;
        addsUp = 0;
    setAddsUp:
        boss_HitReaction_setAddsUp(reaction, addsUp);
        break;
    }
    case 2:
        guardAgainst(self, false, false);
        self->unknown_1A1 = false;
        chooseNext(self);
        break;
    case 1: {
        getPointMatrix(&point, boss_Puppet_getModel(self->model), "mark_clubL");
        staff = point;
        u128 end = point.row[3].q;
        u128 direction = boss_getDirectionToPlayer(end);
        boss_HitList_addSphere(&self->hits, end, self, boss_makeHit("shortAttack", direction, 0, nextSerial()), 15.0f);
        if (stepTime(self) >= 0.15f) {
            nextStep(self);
            second = &self->reaction;
            /* matching device: stores the number of the step, which is 1. */
            (u8 &)self->awaitsMotion = step;
            (u8 &)self->unknown_1A1 = step;
            self->awaitedMotion = 0;
            boss_HitReaction_setFlinches(second, 1);
            reaction = second;
            addsUp = 1;
            goto setAddsUp;
        }
        break;
    }
    }
    if (self->hits.hit) {
        boss_Effect_setPosition(&self->effects->blow, add(boss_getPlayerPosition(), vector(0.0f, 10.0f, 0.0f, 0.0f)));
        boss_Attachment_start(&self->effects->blow);
    }
}

/* vector() once more.
 * matching device: the halves as unsigned quadwords, for the order of the instructions in the dash. */
static inline u128 half(f32 second, f32 first)
{
    u128 two;
    asm("ppacw %0,%1,%2" : "=r"(two) : "r"(second), "r"(first));
    return two;
}
static inline u128 vectorOfHalves(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = half(y, x);
    u128 zw = half(w, z);
    return (u128)__builtin_mips5900_ppacw((VuWords)zw, (VuWords)xy);
}

/* Adds the hit of the dash for this frame. */
static inline void hitAt(boss_Red *self, u128 point, f32 radius)
{
    Hit hit;
    makeHit(&hit, "dashAttack", (u128 &)self->direction, (u128 &)self->origin, self->blows.serial);
    addHit(&self->hits, point, self, &hit, radius);
}

static inline void showFirstHit(boss_Red *self)
{
    if (self->hits.hit) {
        if (!self->blows.hit) {
            self->blows.hit = true;
            boss_Effect_setPosition(&self->effects->strongBlow, add((u128 &)getPlayer()->position, vectorOfHalves(0.0f, 15.0f, 0.0f, 0.0f)));
            boss_Attachment_start(&self->effects->strongBlow);
        }
    }
}

/* The next state, in five tries another one than this. */
static inline void chooseOther(boss_Red *self)
{
    s32 next;
    s32 tries = 0;
    do {
        next = boss_Red_chooseNextState(self, 0);
        tries++;
        if (next != self->bossState)
            break;
    } while (tries < 5);
    guardAgainst(self, false, false);
    boss_bossBase_setState(self, next, true);
}

/* dashStart and dashReturn were static variables of the function below. */
static inline void makeDashVectors()
{
    if (!boss_Red_dashStartMade)
        boss_Red_dashStartMade = 1;
    if (!boss_Red_dashReturnMade)
        boss_Red_dashReturnMade = 1;
}

/* Turns to the player for a second. Then he dashes dashLength units forward in 0.15 seconds, and a quarter of that in
 * another 0.15, with the staff before him. In boss5_c he moves back to where he began. */
void boss_Red_stateDashAttack(boss_Red *self)
{
    makeDashVectors();
    switch (self->activeStep()) {
    case 0: {
        boss_Red_dashStart = (u128 &)self->origin;
        self->unknown_58D = true;
        if (boss_Red_getStage() != RED_STAGE_C)
            playMotion(self, "Tsuki");
        else
            playMotion(self, "Tsuki3");
        nextStep(self);
        self->dash.value = (u128 &)self->origin;
        self->dash.time = 0.0f;
        self->stepDelay = 0.4f;
        boss_Attachment_startAfter(&self->effects->fireLeft, 0.2f);
        boss_Attachment_startAfter(&self->effects->fireRight, 0.2f);
        boss_Attachment_startAfter(&self->effects->blowStart, 0.4f);
        boss_Attachment_startAfter(&self->effects->blowStart, 1.4f);
        boss_Attachment_startAfter(&self->effects->dash, 1.4f);
        boss_RedEffects *all = self->effects;
        boss_Attachment_start(boss_pickSound(0, &all->swing1, &all->swing2, &all->swing3, 0, 0));
        self->blows.hit = false;
        self->fireLight.target = 4.0f;
        self->fireLight.time = 2.0f;
        self->fireLight.speed = (4.0f - self->fireLight.value) / self->fireLight.time;
        setReaction(self, 0, 0);
        guardAgainst(self, false, true);
        break;
    }
    case 1:
        turnToPlayer(self, 0.05f);
        if (stepTime(self) >= 1.0f)
            nextStep(self);
        break;
    case 2: {
        if (stepTime(self) == 0.0f) {
            u128 target = add((u128 &)self->origin, scaled((u128 &)self->direction, self->dashLength));
            self->dash.time = 0.15f;
            self->dash.target = target;
            self->dash.speed = scaled(subtract(target, self->dash.value), 6.666666030883789f);
        }
        (u128 &)self->origin = self->dash.value;
        u128 up = vectorOfHalves(0.0f, 5.0f, 0.0f, 0.0f);
        hitAt(self, add(add((u128 &)self->origin, up), scaled((u128 &)self->direction, 20.0f)), 8.0f);
        hitAt(self, add(add((u128 &)self->origin, up), scaled((u128 &)self->direction, 30.0f)), 8.0f);
        if (stepTime(self) >= 0.15f)
            nextStep(self);
        showFirstHit(self);
        break;
    }
    case 3: {
        /* matching device: the distance is set before the first call, which gives it its register. */
        f32 distance = 20.0f;
        if (stepTime(self) == 0.0f) {
            u128 target = add((u128 &)self->origin, scaled(scaled((u128 &)self->direction, self->dashLength), 0.25f));
            (u128 &)self->origin = self->dash.value;
            self->dash.time = 0.15f;
            self->dash.target = target;
            self->dash.speed = scaled(subtract(target, self->dash.value), 6.666666030883789f);
        }
        u128 up = vectorOfHalves(0.0f, 5.0f, 0.0f, 0.0f);
        hitAt(self, add(add((u128 &)self->origin, up), scaled((u128 &)self->direction, distance)), 8.0f);
        hitAt(self, add(add((u128 &)self->origin, up), scaled((u128 &)self->direction, 30.0f)), 8.0f);
        if (stepTime(self) >= 0.15f) {
            if (boss_Red_getStage() != RED_STAGE_C) {
                playMotion(self, "Tsuki2");
                nextStep(self);
            } else
                boss_bossBase_setStep(self, 6);
        }
        showFirstHit(self);
        break;
    }
    case 4:
        stopFire(self);
        self->fireLight.target = 0.0f;
        self->fireLight.time = 2.0f;
        self->fireLight.speed = -self->fireLight.value / self->fireLight.time;
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = "Tsuki2";
        break;
    case 5:
        chooseOther(self);
        break;
    case 6: /* boss5_c: back to the start, with a speed for a third of a second; ends with the motion */
        stopFire(self);
        self->fireLight.target = 0.0f;
        self->fireLight.time = 2.0f;
        self->fireLight.speed = -self->fireLight.value / self->fireLight.time;
        nextStep(self);
        boss_Red_dashReturn = scaled(subtract(boss_Red_dashStart, (u128 &)self->origin), 3.0f);
        break;
    case 7:
        (u128 &)self->origin = add((u128 &)self->origin, scaled(boss_Red_dashReturn, self->frameTime));
        if (boss_Puppet_hasPlayed(self->model, 0))
            chooseOther(self);
        break;
    }
}

/* matching device, here and below: the step is a reference to a variable, so that no last call becomes a jump. */

/* Shoots a boss_HadouDan after 1.8 seconds and watches it: when it hits the player, a wave of flames follows. */
void boss_Red_stateFartWave(boss_Red *self)
{
    const s32 &step = self->activeStep();
    switch (step) {
    case 0:
        guardAgainst(self, false, false);
        resetGuard(self);
        playMotion(self, "Hadou");
        nextStep(self);
        self->stepDelay = 0.1f;
        boss_Attachment_start(&self->effects->charge);
        self->effects->charge.replaces = true;
        setReaction(self, 1, 1);
        guardAgainst(self, false, false);
        break;
    case 1:
        turnToPlayer(self, 0.3f);
        if (stepTime(self) >= 0.3f) {
            nextStep(self);
            boss_Effect_setPosition(&self->effects->waveCharge, pointAheadAndUp(self, 5.0f, 11.0f));
            boss_Effect_setDirection(&self->effects->waveCharge, (u128 &)self->direction);
            boss_Attachment_start(&self->effects->waveCharge);
        }
        break;
    case 2:
        turnToPlayer(self, 0.1f);
        boss_Effect_setDirection(&self->effects->waveCharge, (u128 &)self->direction);
        boss_Effect_setPosition(&self->effects->waveCharge, pointAheadAndUp(self, 5.0f, 11.0f));
        if (stepTime(self) >= 1.4f)
            nextStep(self);
        break;
    case 3: {
        boss_HadouDan *wave = new boss_HadouDan((u128)raisedBy(self, 11.0f), (u128 &)self->direction);
        self->wave = wave;
        EntityHandle_assign(&self->waveHandle, wave);
        nextStep(self);
        boss_Attachment_start(&self->effects->waveShot);
        boss_Attachment_start(&self->effects->wave);
        break;
    }
    case 4: {
        boss_HadouDan *wave = self->wave;
        EntityHandle *handle = &self->waveHandle;
        if (wave->hitPlayer) {
            EntityHandle_assign(handle, 0);
            boss_bossBase_setState(self, RED_FIRE_WAVE, true);
        } else if (wave->missed) {
            EntityHandle_assign(handle, 0);
            nextStep(self);
        }
        break;
    }
    case 5:
        chooseNext(self);
        break;
    }
}

/* Strikes the ground after 1.7 seconds: a boss_FireWave begins 30 units before him. */
void boss_Red_stateFireWave(boss_Red *self)
{
    const s32 &step = self->activeStep();
    switch (step) {
    case 0:
        playMotion(self, "FWave");
        boss_Attachment_start(&self->effects->fireLeft);
        boss_Attachment_start(&self->effects->fireRight);
        burn(self);
        nextStep(self);
        self->stepDelay = 1.35f;
        setReaction(self, 0, 0);
        guardAgainst(self, false, false);
        break;
    case 3: {
        s32 next = boss_Red_chooseNextState(self, 0);
        guardAgainst(self, false, false);
        boss_bossBase_setState(self, next, true);
        break;
    }
    case 2:
        nextStep(self);
        stopFire(self);
        dimLight(self);
        boss_Effect_setPosition(&self->effects->flame, pointAhead(self, 10.0f));
        boss_Attachment_start(&self->effects->flame);
        new boss_FireWave(pointAhead(self, 30.0f), (u128)self->direction);
        setReaction(self, 1, 1);
        boss_Attachment_start(&self->effects->shake);
        boss_Attachment_start(&self->effects->laugh2);
        boss_Attachment_start(&self->effects->fire);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        break;
    case 1:
        turnToPlayer(self, 0.1f);
        if (stepTime(self) >= 0.35f)
            nextStep(self);
        break;
    }
}

static inline f32 distance(u128 a, u128 b)
{
    Vec way = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
    way = __builtin_mips5900_vmul(15, way, way, way);
    way = __builtin_mips5900_vaddbc(11, way, way, 2, way);
    way = __builtin_mips5900_vaddbc(15, way, way, 4, way);
    f32 square;
    /* matching device: the low word of a vector moves to a float register. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(way));
    return __builtin_sqrtf(square);
}

/* The jump goes straight from here to the goal, with jumpSpeed. */
static inline void beginJump(boss_Red *self, u128 goal)
{
    /* matching device: copy the place as a vector so that it stays in a register of the vector unit. */
    Vec from = self->origin;
    *(Vec *)&self->jump.value = from;
    self->jump.target = goal;
    self->jump.time = 0.0f;
    f32 speed = self->jumpSpeed;
    Vec way;
    way = __builtin_mips5900_vsub(15, from, (Vec)goal, way);
    self->jump.time = __builtin_sqrtf(Vector_dot(way, way)) / speed;
    Vec change = __builtin_mips5900_vsub(15, (Vec)goal, (Vec)self->jump.value, (Vec)goal);
    self->jump.speed = (u128)__builtin_mips5900_vmulf(15, change, 1.0f / self->jump.time, change);
}

static inline u128 takeOffPoint(boss_Red *self)
{
    Vec place = self->origin;
    place = __builtin_mips5900_vadd(15, place, (Vec)m2c_ee_vec4_bits(0.0f, 20.0f, 0.0f, 0.0f), place);
    Vec forward = self->direction;
    forward = __builtin_mips5900_vmulf(15, forward, 5.0f, forward);
    return (u128)__builtin_mips5900_vadd(15, place, forward, place);
}

/* The effect of the fart that lifts him off: twice its normal size, downwards. */
static inline void placeTakeOff(boss_Red *self)
{
    boss_Effect_setPosition(&self->effects->takeOff, takeOffPoint(self));
    boss_Effect_setDirection(&self->effects->takeOff, m2c_ee_vec4_bits(0.0f, -1.0f, 0.0f, 0.0f));
    boss_Effect_setScale(&self->effects->takeOff, vector(2.0f, 2.0f, 2.0f, 0.0f));
}

/*
 * Jumps to the place on the edge of the arena that is farthest from the player (boss_Red_findJumpGoal), pushed by
 * farts: "JumpLp" repeats until he is there. Each time he touches the ground interact holds a player who is too near.
 * In boss5_c he goes back to his end of the bridge instead.
 */
void boss_Red_stateJump(boss_Red *self)
{
    if (boss_Red_getStage() == RED_STAGE_C) {
        boss_Red_stateJumpHome(self);
        return;
    }
    switch (self->activeStep()) {
    case 0: {
        playMotion(self, "Taiki");
        u128 goal = boss_Red_findJumpGoal(self);
        self->jumpGoal = goal;
        if (distance(goal, (u128 &)self->origin) <= 4.0f) {
            chooseNext(self);
        } else {
            self->jumpDirection = boss_getDirection((u128 &)self->origin, goal);
            while (boss_getCosine((u128 &)self->direction, self->jumpDirection) <= -0.998f) {
                /* exactly the opposite direction: he would not know which way to turn */
                (u128 &)self->direction = transform(rotationY(0.01f), (u128 &)self->direction);
            }
            /* matching device: a named zero that is set before the next call. */
            f32 zero = 0.0f;
            boss_getAngleBetween((u128 &)self->direction, self->jumpDirection);
            nextStep(self);
            boss_Effect_setPosition(&self->effects->landing, vector(zero, 3000.0f, zero, zero));
            self->lands = false;
            setReaction(self, 0, 0);
            guardAgainst(self, false, true);
        }
        break;
    }
    case 1:
        (u128 &)self->direction = boss_blendDirection((u128 &)self->direction, self->jumpDirection, 10.0f);
        if (stepTime(self) > 0.5f) {
            beginJump(self, self->jumpGoal);
            nextStep(self);
            setReaction(self, 0, 0);
            guardAgainst(self, false, false);
        }
        break;
    case 2: {
        f32 delay = 0.2f;
        playMotion(self, "Jump");
        nextStep(self);
        boss_Red_unknownJumpCount = 0;
        self->unknown_1A0 = true;
        placeTakeOff(self);
        boss_Attachment_startAfter(&self->effects->takeOff, delay);
        boss_Effect_setPosition(&self->effects->landing, (u128 &)self->origin);
        boss_Attachment_startAfter(&self->effects->landing, delay);
        boss_Attachment_startAfter(&self->effects->jump, delay);
        setReaction(self, 1, 0);
        self->cooldown = 1.0f;
        break;
    }
    case 3:
        if (stepTime(self) > 0.3f)
            (u128 &)self->origin = self->jump.value;
        else
            beginJump(self, self->jumpGoal);
        if (boss_Puppet_hasPlayed(self->model, 0)) {
            if (m2c_ee_eq128((u128 &)self->origin, self->jumpGoal)) {
                self->unknown_1A0 = false;
                nextStep(self);
                playMotion(self, "JumpFin");
                self->lands = false;
                self->awaitedMotion = 0;
                self->awaitsMotion = true;
            } else {
                playMotion(self, "JumpLp");
                placeTakeOff(self);
                boss_Attachment_start(&self->effects->takeOff);
                boss_Effect_setPosition(&self->effects->landing, (u128 &)self->origin);
                boss_Attachment_start(&self->effects->landing);
                boss_Attachment_start(&self->effects->jump);
                self->lands = true;
            }
        }
        break;
    case 4:
        setReaction(self, 1, 1);
        if (boss_getAngleBetween((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin)) > 0.0f)
            playMotion(self, "TurnL");
        else
            playMotion(self, "TurnR");
        nextStep(self);
        break;
    case 5:
        (u128 &)self->direction = boss_blendDirection((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), 10.0f);
        if (stepTime(self) > 0.5f)
            nextStep(self);
        break;
    case 6:
        chooseNext(self);
        break;
    }
}

static inline s32 isDifferent(s128 a, s128 b)
{
    s128 same = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce the comparison of the four words to one number. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0" : "=r"(result) : "r"(same));
    return result;
}

/* His end of the bridge in boss5_c. */
static inline u128 homePlace() { return m2c_ee_vec4_bits(0.0f, 0.0f, 110.0f, 0.0f); }

/* The jump in boss5_c: turns toward the end of the bridge and flies there in half a second. Nothing to do within 15
 * units of it. */
void boss_Red_stateJumpHome(boss_Red *self)
{
    const s32 &step = self->activeStep();
    switch (step) {
    case 0:
        if (distance(homePlace(), (u128 &)self->origin) < 15.0f) {
            chooseNext(self);
        } else {
            playMotion(self, "TurnR");
            nextStep(self);
            setReaction(self, 0, 0);
        }
        break;
    case 1:
        (u128 &)self->direction = boss_blendDirection((u128 &)self->direction, m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f), 10.0f);
        if (stepTime(self) > 0.5f) {
            self->jump.value = (u128 &)self->origin;
            self->jump.time = 0.0f;
            playMotion(self, "Jump2");
            nextStep(self);
            self->stepDelay = 0.3f;
        }
        break;
    case 2: {
        u128 goal = homePlace();
        self->jump.target = goal;
        self->jump.time = 0.5f;
        self->jump.speed = scaled(subtract(goal, self->jump.value), 2.0f);
        nextStep(self);
        break;
    }
    case 3:
        if (isDifferent(self->jump.value, homePlace())) {
            (u128 &)self->origin = self->jump.value;
        } else {
            nextStep(self);
            self->awaitedMotion = 0;
            self->awaitsMotion = true;
        }
        break;
    case 4:
        if (boss_getAngleBetween((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin)) > 0.0f)
            playMotion(self, "TurnL");
        else
            playMotion(self, "TurnR");
        nextStep(self);
        break;
    case 5:
        (u128 &)self->direction = boss_blendDirection((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), 10.0f);
        if (stepTime(self) > 0.5f)
            nextStep(self);
        break;
    case 6:
        chooseNext(self);
        break;
    }
}

/* Turns his back and leaves a boss_Fart, twice as large as normal. If it reached the player he lights it: with the
 * player within 40 units in the near way (RED_FART_EXPLOSION), otherwise in the far way. From 80 units on he shoots
 * instead. */
void boss_Red_stateFart(boss_Red *self)
{
    const s32 &step = self->activeStep();
    switch (step) {
    case 0:
        guardAgainst(self, false, false);
        resetGuard(self);
        if (boss_getDistanceToPlayer((u128 &)self->origin) >= 80.0f) {
            boss_bossBase_setState(self, RED_FART_WAVE, true);
        } else {
            playMotion(self, "Onara");
            Puppet_setRate(self->model, 0, 1.3f);
            nextStep(self);
            self->fartHit = false;
            self->stepDelay = 0.1f;
            setReaction(self, 0, 0);
            guardAgainst(self, false, false);
        }
        break;
    case 1:
        turnToPlayer(self, 0.3f);
        if (stepTime(self) >= 0.2f) {
            nextStep(self);
            self->awaitedMotion = 0;
            self->awaitsMotion = true;
        }
        break;
    case 2:
        nextStep(self);
        boss_Attachment_start(&self->effects->fart);
        boss_Attachment_start(&self->effects->jump);
        self->fart = new boss_Fart((u128)raisedBy(self, 11.0f), (u128 &)self->direction, self, 2.0f);
        self->unknown_1A1 = true;
        break;
    case 3:
    case 4:
        if (self->fart->hitPlayer)
            self->fartHit = true;
        if (self->fartTime <= stepTime(self)) {
            if (self->activeStep() == 3) {
                playMotion(self, "OnaraTurn");
                nextStep(self);
                setReaction(self, 1, 1);
            }
        }
        if (boss_Puppet_hasPlayed(self->model, "OnaraTurn")) {
            if (self->activeStep() == 4)
                nextStep(self);
        }
        break;
    case 5:
        self->unknown_1A1 = false;
        if (self->fartHit) {
            if (boss_getDistanceToPlayer((u128 &)self->origin) >= 40.0f)
                boss_bossBase_setState(self, RED_FART_EXPLOSION_2, true);
            else
                boss_bossBase_setState(self, RED_FART_EXPLOSION, true);
        } else {
            chooseNext(self);
        }
        break;
    }
}

/* Lights the fart with his staff after 1.15 seconds: an explosion 15 units before him hits within 30 units. */
void boss_Red_stateFartExplosion(boss_Red *self)
{
    switch (self->activeStep()) {
    case 0:
        playMotion(self, "Charge");
        nextStep(self);
        self->stepDelay = 1.15f;
        boss_Effect_setPosition(&self->effects->explosion, pointAhead(self, 15.0f));
        boss_Attachment_startAfter(&self->effects->explosion, 1.0f);
        boss_Effect_setPosition(&self->effects->sparks, pointAheadAndUp(self, 15.0f, 30.0f));
        boss_Attachment_startAfter(&self->effects->sparks, 0.9f);
        boss_Attachment_startAfter(&self->effects->fire, 0.9f);
        boss_Attachment_startAfter(&self->effects->explosionSound, 1.0f);
        boss_Attachment_startAfter(&self->effects->shake, 0.9f);
        setReaction(self, 0, 0);
        guardAgainst(self, false, true);
        break;
    case 3:
        guardAgainst(self, false, false);
        chooseNext(self);
        break;
    case 2:
        nextStep(self);
        self->stepDelay = 1.0f;
        break;
    case 1: {
        u128 direction = boss_getDirectionToPlayer(pointAhead(self, 15.0f));
        Hit hit = boss_makeHit("fireExp", direction, 0, nextSerial());
        boss_HitList_addSphere(&self->hits, pointAhead(self, 15.0f), self, hit, 30.0f);
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = "ChargeJump";
        break;
    }
    }
}

/* Lights the fart from farther away: a boss_FireWave runs to the player. */
void boss_Red_stateFartExplosion2(boss_Red *self)
{
    const s32 &step = self->activeStep();
    switch (step) {
    case 0:
        playMotion(self, "Charge2");
        boss_Attachment_startAfter(&self->effects->fireLeft, 0.5f);
        boss_Attachment_startAfter(&self->effects->fireRight, 0.5f);
        burn(self);
        nextStep(self);
        self->stepDelay = 0.7f;
        setReaction(self, 0, 0);
        guardAgainst(self, false, true);
        break;
    case 1:
        turnToPlayer(self, 0.1f);
        if (stepTime(self) > 0.65f)
            nextStep(self);
        break;
    case 2:
        stopFire(self);
        dimLight(self);
        boss_Effect_setPosition(&self->effects->flame, pointAhead(self, 10.0f));
        boss_Attachment_start(&self->effects->flame);
        new boss_FireWave(pointAhead(self, 30.0f), (u128)self->direction);
        boss_Attachment_start(&self->effects->shake);
        boss_Attachment_start(&self->effects->laugh2);
        boss_Attachment_start(&self->effects->fire);
        nextStep(self);
        self->stepDelay = 2.0f;
        break;
    case 3:
        nextStep(self);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        break;
    case 4:
        guardAgainst(self, false, false);
        chooseNext(self);
        break;
    }
}

/* Holds the staff before him; onHit counts what the hits do to the guard. After guardTime seconds he attacks: with a
 * fart if the player is within 40 units. When guardDamage has reached guardStrength the guard breaks. */
void boss_Red_stateGuard(boss_Red *self)
{
    switch (self->activeStep()) {
    case 0:
        playMotion(self, "Guard");
        self->guardsAll = false;
        self->guards = true;
        self->guardsShots = false;
        self->guardBroke = false;
        self->guardDamage = 0.0f;
        self->guardSeconds = 0.0f;
        self->guardHits = 0;
        nextStep(self);
        stopFire(self);
        return;
    case 1:
        self->guardSeconds += self->frameTime;
        turnToPlayer(self, 0.2f);
        if (self->guardSeconds >= self->guardTime) {
            boss_bossBase_setStep(self, 4);
            return;
        }
        if (self->guardDamage >= self->guardStrength) {
            boss_bossBase_setStep(self, 2);
            self->guardBroke = true;
        }
        return;
    case 5:
        return;
    case 2:
        playMotion(self, "GuardBreak");
        nextStep(self);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        break;
    case 3:
        self->guards = false;
        chooseNext(self);
        return;
    case 4:
        self->guards = false;
        if (boss_getDistanceToPlayer((u128 &)self->origin) < 40.0f)
            boss_bossBase_setState(self, RED_FART, true);
        else
            boss_bossBase_setState(self, RED_WAIT, true);
        return;
    }
}

/* Reels back until the motion "GuardBreak" is over. */
void boss_Red_stateCounter(boss_Red *self)
{
    const s32 &step = self->activeStep();
    switch (step) {
    case 0:
        self->guardBroke = self->guards = self->guardsShots = self->guardsAll = false;
        self->guardDamage = 0.0f;
        self->guardSeconds = 0.0f;
        self->guardHits = 0;
        stopFire(self);
        dimLight(self);
        playMotion(self, "GuardBreak");
        self->unknown_1A0 = true;
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        setReaction(self, 1, 1);
        (u128 &)self->direction = boss_getDirectionToPlayer((u128 &)self->origin);
        self->guards = false;
        break;
    case 1: {
        self->counters = 0;
        self->unknown_1A0 = false;
        s32 next = boss_Red_chooseNextState(self, 0);
        self->guardsAll = false;
        boss_bossBase_setState(self, next, true);
        break;
    }
    case 2:
        break;
    }
}

/* Lies on the ground. Without energy the demo begins; otherwise he gets up, blinks and jumps away. */
void boss_Red_stateDown(boss_Red *self)
{
    const s32 &step = self->activeStep();
    switch (step) {
    case 0: {
        self->guardBroke = self->guards = self->guardsShots = self->guardsAll = false;
        self->guardDamage = 0.0f;
        self->guardSeconds = 0.0f;
        self->guardHits = 0;
        stopFire(self);
        if (self->energy.energy < 0.0f) {
            playMotion(self, "Ko");
            boss_Attachment_startAfter(&self->effects->fall, 0.9f);
        } else {
            playMotion(self, "Down");
            boss_Attachment_startAfter(&self->effects->fall, 0.46f);
        }
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        boss_Attachment_startAfter(&self->effects->dust, 0.46f);
        Vec forward = self->direction;
        Vec way = __builtin_mips5900_vmulf(15, forward, 25.0f, forward);
        Vec place = self->origin;
        boss_Effect_setPosition(&self->effects->dust, (u128)__builtin_mips5900_vsub(15, place, way, place));
        self->unknown_7B = false;
        break;
    }
    case 1:
        if (self->energy.energy < 0.0f)
            boss_bossBase_setState(self, RED_DEMO, true);
        else {
            nextStep(self);
            self->stepDelay = 0.5f;
        }
        break;
    case 2:
        playMotion(self, "Recover");
        nextStep(self);
        self->blinkTime = self->downBlinkTime;
        self->cooldown = self->blinkTime + 0.4f;
        self->blinkDelay = 0.2f;
        self->unknown_7B = true;
        self->stepDelay = 2.0f;
        break;
    case 3:
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        break;
    case 4:
        Puppet_show(self->model, 1);
        if (self->previousState == RED_JUMP) {
            s32 next, tries;
            for (tries = 0; tries < 5; ++tries) {
                next = boss_Red_chooseNextState(self, 0);
                if (next != RED_JUMP)
                    break;
            }
            self->cooldown = 2.0f;
            boss_bossBase_setState(self, next, true);
        } else {
            boss_bossBase_setState(self, RED_JUMP, true);
        }
        break;
    case 5:
        boss_bossBase_setState(self, RED_DEMO, true);
        break;
    }
}

/* A row of a matrix, as four words or as two doublewords. */
union MatrixRow {
    VuWords words;
    VuDoublewords halves;
};

/* The matrix that changes nothing. */
struct UnitRows {
    MatrixRow row[4];
    UnitRows();             /* Matrix_construct */
    void setUnit()
    {
        VuDoublewords zero = (VuDoublewords)(__int128_t)0;
        VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
        row[3].words = (VuWords)w;
        VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
        row[1].halves = y;
        VuWords x = __builtin_mips5900_prot3w((VuWords)y);
        row[0].halves = (VuDoublewords)x;
        VuWords z = __builtin_mips5900_prot3w(x);
        row[2].halves = (VuDoublewords)z;
    }
};

struct BoxRotation {
    VuDoublewords x, y, z;
    VuWords w;
};

/* Beaten: lies there with stars over his head. A box of 20 x 20 x 30 units around him lets the net catch him. */
void boss_Red_stateWaitForCatch(boss_Red *self)
{
    switch (self->activeStep()) {
    case 0:
        playMotion(self, "Ko2");
        stopFire(self);
        nextStep(self);
        self->stepDelay = 0.5f;
        boss_Attachment_start(boss_pickSound(0, &self->effects->beaten1, &self->effects->beaten2, 0, 0, 0));
        boss_Attachment_startAfter(&self->effects->beaten1, 0.5f);
        boss_resetPlayCamera(0.3f);
        self->guardsShots = self->guardsAll = false;
        break;
    case 1: {
        u128 size = vector(20.0f, 20.0f, 30.0f, 0.0f);
        BoxRotation rotation;
        UnitRows unit;
        unit.setUnit();
        rotation.x = unit.row[0].halves;
        rotation.y = unit.row[1].halves;
        rotation.z = unit.row[2].halves;
        rotation.w = unit.row[3].words;
        boss_ShapeList_addBox(&self->shapes, 8, (u128 &)self->origin, &rotation, size, self, 0);
        break;
    }
    case 2:
        break;
    }
}

static inline u128 sameNumbers(f32 number)
{
    VuWords two = pair(number, number);
    return (u128)__builtin_mips5900_ppacw(two, two);
}

/* In the net, 1.3 seconds: he swells and shrinks, waits, and is drawn out long and thin while he turns. Then he is
 * removed. */
void boss_Red_stateCaught(boss_Red *self)
{
    const f32 &time = boss_bossBase_getTime(self, BOSS_STATE); /* matching device: a reference, as above */
    if (time < 0.3f) {
        f32 angle = fastSin(time * 5.235987f) * 6.2831855f;
        f32 width = 1.25f - fastCos(angle) * 0.25f;
        f32 height = fastCos(angle) * 0.25f + 0.75f;
        (u128 &)self->scale = vector(width, height, width, 1.0f);
    } else if (time < 0.9f) {
        (u128 &)self->scale = sameNumbers(1.0f);
    } else if (time < 1.3f) {
        Puppet_setContext(self->model, 11);
        f32 angle = (time - 0.9f) * 3.9269905f;
        f32 side = fastCos(angle);
        f32 width = side * side * 0.5f;
        f32 upright = fastCos(angle);
        f32 height = 4.0f - upright * upright * 3.0f;
        (u128 &)self->scale = vector(width, height, width, 1.0f);
        Puppet_setAngle(self->model, (1.0f - fastCos(angle)) * 25.132742f);
        (u128 &)self->direction = ((RedModel *)self->model)->heading();
    } else {
        Entity_kill(self);
    }
}
}

/* ---- What he does next ------------------------------------------------------------------------------------------- */

struct NextStates {
    s32 state[8];
};

extern "C" {
/* RED_WAIT, RED_MOVE, RED_SHORT_ATTACK, RED_COMBO, RED_FART, RED_FART_WAVE, RED_DASH_ATTACK, RED_JUMP: what the columns of
 * boss_mode_select.exdb mean for him */
extern const NextStates boss_Red_nextStates;

static inline f32 lengthOf(Vec v)
{
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 square;
    /* matching device: the low word of a vector moves to a float register. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(v));
    return __builtin_sqrtf(square);
}

/* boss5_c: he is more than 10 units away from his end of the bridge, and did not just jump there. */
static inline bool isAwayFromHome(boss_Red *self)
{
    bool result = false;
    Vec home = (Vec)vector(0.0f, 0.0f, 110.0f, 0.0f);
    Vec way = __builtin_mips5900_vsub(15, home, (Vec)(u128 &)self->origin, home);
#ifdef VERSION_SCPS_15096
    if (lengthOf(way) > 10.0f) {
        if (boss_Red_getStage() != RED_STAGE_C)
            /* matching device: the empty statement keeps the branch that sets the flag. */
            asm("");
        else
            result = true;
    }
#else
    if (lengthOf(way) > 10.0f && boss_Red_getStage() == RED_STAGE_C) {
        if (self->previousState == RED_JUMP)
            /* matching device: the empty statement keeps the branch that sets the flag. */
            asm("");
        else
            result = true;
    }
#endif
    return result;
}

/* The player stands at the wall of the arena, more than 100 units from the middle, and he is within 100 units: too
 * narrow. */
static inline bool isPlayerAtWall(boss_Red *self)
{
    bool result = false;
    u128 player = boss_getPlayerPosition();
    if (lengthOf((Vec)player) > 100.0f && boss_getDistanceToPlayer((u128 &)self->origin) < 100.0f) {
        if (boss_Red_getStage() == RED_STAGE_C)
            /* matching device: the empty statement keeps the branch that sets the flag. */
            asm("");
        else
            result = true;
    }
    return result;
}

/*
 * Returns the next state. In this order:
 *   1. RED_JUMP, if he is not at his place in boss5_c or the player stands at the wall
 *   2. RED_COMBO, if the last one is long enough ago (b_GenelalFloatTbl.exdb, row 0, column = stage); in boss5_c only
 *      with more than 40 % of his energy
 *   3. drawn with the weights of boss_mode_select.exdb: from the row of the distance to the player (row 0 of
 *      boss_distance.exdb), or from the row with the name situation, which nobody uses
 */
s32 boss_Red_chooseNextState(boss_Red *self, const char *situation)
{
    if (isAwayFromHome(self))
        return RED_JUMP;
    s32 choice;
    if (!situation)
        choice = boss_pickMode(boss_getDistanceLevel((u128 &)self->origin, boss_getPlayerPosition(), 0));
    else
        choice = boss_pickModeByName(situation);
    if (isPlayerAtWall(self))
        return RED_JUMP;
    if (boss_getGeneralFloat(0, boss_Red_getStage()) <= self->timeSinceCombo
        && (boss_Red_getStage() != RED_STAGE_C || self->energy.energy / self->energy.full > 0.4f)) {
        self->timeSinceCombo = 0.0f;
        return RED_COMBO;
    }
    NextStates states = boss_Red_nextStates;
    return states.state[choice];
}

static inline f32 greater(f32 a, f32 b)
{
    f32 result;
    /* matching device: one instruction across which the compiler does not move the pointer. */
    asm("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* A place on the circle. The empty constructor belongs to the class of vectors. */
struct Place {
    u128 vector;
    Place() {}
};

/* Of eight places on a circle of 90 units around the middle the one farthest from the player; in boss5_c his end of the
 * bridge. */
u128 boss_Red_findJumpGoal(boss_Red *)
{
    Place places[8];
    f32 farthest = 0.0f;
    s32 best = 0;
    if (boss_Red_getStage() == RED_STAGE_C)
        return vector(0.0f, 0.0f, 110.0f, 0.0f);
    f32 radius = 90.0f;
    f32 angleStep = 0.7853982f;
    s32 i;
    Place *place;
    /* matching device: an empty use, so that best is set before the loop. */
    asm("" : : "r"(best));
    for (i = 0, place = places; i < 8; ++i) {
        f32 angle = angleStep * i;
        f32 x = fastSin(angle) * radius;
        f32 z = fastCos(angle) * radius;
        place->vector = vector(x, 0.0f, z, 0.0f);
        f32 distance = boss_getDistanceToPlayer(place->vector);
        ++place;
        farthest = greater(farthest, distance);
        if (farthest == distance)
            best = i;
        /* matching device: a second use of i, for the order of the saved registers. */
        asm("" : : "r"(i));
    }
    return places[best].vector;
}

}

/* A matrix with its rows as words, for the interface of Entity. */
struct TranslationWords {
    VuWords x, y, z;
    Vec w;
    TranslationWords() {}
    TranslationWords(const TranslationWords &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    TranslationWords &operator=(const TranslationWords &m)
    {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

static inline TranslationWords translationWords(u128 way)
{
    TranslationWords m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)way, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = (VuWords)y;
    m.z = z;
    return TranslationWords(m);
}

static inline s32 isEqual(VuWords a, VuWords b)
{
    VuWords same = __builtin_mips5900_pceqw(a, b);
    s32 result;
    /* matching device: reduce the comparison of the four words to one number. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(same));
    return result;
}

static inline u128 raise(u128 place, f32 height)
{
    Vec v = (Vec)place;
    Vec up = (Vec)vector(0.0f, height, 0.0f, 0.0f);
    return (u128)__builtin_mips5900_vadd(15, v, up, v);
}

/* The only named point is "target0", where the player aims: 15 units above the ground, 5 when he is beaten, and out of
 * reach during the demo. */
bool boss_Red::getMatrix(u128 point, Matrix *out)
{
    if (isEqual((VuWords)point, (VuWords)D_006BF700)) {
        if (bossState == RED_WAIT_FOR_CATCH)
            *(TranslationWords *)out = translationWords(raise((u128 &)origin, 5.0f));
        else if (bossState == RED_DEMO)
            *(TranslationWords *)out = translationWords(raise((u128 &)origin, 10000.0f));
        else
            *(TranslationWords *)out = translationWords(raise((u128 &)origin, 15.0f));
        return true;
    }
    return false;
}

extern "C" {

/* The sum of the products of x, y and z. */
f32 Vector_dot(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vmul(15, a, b, a);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 number;
    /* matching device: the low word of a vector moves to a float register. */
    asm("sll %0,%1,0" : "=r"(number) : "r"(sum));
    return number;
}

struct EmptyName : Octaword {
    EmptyName() { lo = 0; hi = 0; }
};

/* Empty names, and the size that a pole has if nobody says anything else. */
void BarRequest_construct(BarRequest *self)
{
    self->unknown_A0 = -1.0f;
    self->unknown_00 = EmptyName();
    self->unknown_80 = EmptyName();
    self->height = 300.0f;
    self->unknown_A8 = 50.0f;
}
}

/* ---- The weapons ------------------------------------------------------------------------------------------------- */

static inline RedParam *readParam()
{
    void **table = configPool_findTable("b_RedParam.exdb", Exdbb_RedParam_getTypeName());
    return Exdbb_RedParam_getRow(table, boss_isRematch());
}

/* Moves 22 units forward and 4 up in one second, times its size, while its radius grows from 1 unit to 13
 * units, times its size. */
inline boss_Fart::boss_Fart(u128 position, u128 way, Entity *owner, f32 newSize)
    : boss_bossBase(nameOf(Octaword_fromText("Fart")), zeroVector(), ENTITY_BOSS), radius(this)
{
    (u128 &)origin = position;
    (u128 &)direction = way;
    boss = owner;
    size = newSize;
    releasePoint = readParam()->releasePoint;
    boss_Effect_init(&cloud, this, "fx_bs5_onara1_m", 0, 0x70);
    boss_Effect_setUniformScale(&cloud, size);
    addPart(parts, &place);
    addPart(parts, &radius);
    boss_Effect_setPosition(&cloud, (u128 &)origin);
    boss_Effect_setDirection(&cloud, (u128 &)direction);
    boss_Attachment_start(&cloud);
    u128 offset = scaled(add(scaled((u128 &)direction, 22.0f), joinPairs(pair(0.0f, 4.0f), (VuWords)pairOf(0.0f))), size);
    u128 from = (u128 &)origin;
    unknown_134 = 0.0f;
    unknown_138 = 0.0f;
    works = true;
    u128 to = add(from, offset);
    place.value = from;
    place.time = 1.0f;
    place.target = to;
    place.speed = scaled(subtract(to, from), 1.0f);
    hitPlayer = false;
    f32 end = newSize * 13.0f;
    radius.value = 1.0f;
    radius.time = 1.0f;
    radius.target = end;
    radius.speed = end - 1.0f;
}

inline boss_HadouDan::boss_HadouDan(u128 position, u128 way)
    : boss_bossBase(nameOf(Octaword_fromText("HadouDan")), zeroVector(), ENTITY_BOSS)
{
    RedParam *param = readParam();
    releasePoint = param->releasePoint;
    turn = param->hadouTrace;
    boss_Effect_init(&ball, this, "fx_bs5_hadou2_m", 0, 0x30);
    boss_Attachment_start(&ball);
    boss_Attachment_setStopsWithIt(&ball, 1);
    boss_Effect_init(&burst, this, "fx_bs5_hadou3_m", 0, 0x30);
    boss_Attachment_setStopsWithIt(&burst, 1);
    (u128 &)origin = position;
    turns = true;
    (u128 &)direction = way;
    boss_Effect_setDirection(&ball, way);
    missed = false;
    hitPlayer = false;
    speed = 4.0f;
    radius = 5.0f;
}

inline boss_FireWave::boss_FireWave(u128 position, u128 way)
    : boss_bossBase(nameOf(Octaword_fromText("FireWave")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), serial(nextSerial())
{
    boss_Effect_init(&flames, this, "fx_bs5_kaen2_m", 0, 0x10);
    boss_Effect_init(&flame, this, "fx_bs5_kaen1_m", 0, 0x10);
    boss_Effect_init(&burst, this, "fx_bs5_exp2_m", 0, 0x10);
    ended = false;
    start = position;
    speed = 60.0f;
    length = 40.0f;
    (u128 &)origin = position;
    (u128 &)direction = way;
    frames = 0;
    flameInterval = 3;
}

boss_RedEffects::~boss_RedEffects()
{
}

/* The fog of the fight goes away. */
extern "C" void boss_Red_clearFog(boss_Red *)
{
    Octaword name;
    setName(&name, "fog_handler_00");
    Entity *fog = entities_find(name);
    if (fog) {
        MessagePipe *pipe = (MessagePipe *)fog->query(D_006BF1A0);
        if (pipe)
            MessagePipe_sendText(pipe, "clear");
    }
}

const char *boss_Fart::getStateName(s32 state)
{
    if (state <= 0)
        return boss_Fart_stateNames[state];
    return 0;
}

void boss_Fart::onKill()
{
}

void boss_Fart::doUpdate()
{
    if (boss_bossBase_getTime(this, BOSS_STATE) >= 10.0f)
        Entity_kill(this);
    if (boss_bossBase_getTime(this, BOSS_STATE) >= 1.1f)
        works = false;
}

void boss_Fart::doPreDraw()
{
}

/* Holds the player who is inside, once. */
void boss_Fart::interact()
{
    if (works && hitPlayer != true) {
        FoundShapes found;
        f32 reach = radius.value;
        u128 middle = place.value;
        FoundObjects_constructInSphere(&found, middle, reach, boss, 4);
        for (s32 i = 0; i < found.count; i++) {
            if (isPlayer(found.entries[i].object)) {
                PlayerPart *player = (PlayerPart *)getPlayer()->query(D_006BF0A0);
                s32 held = player->hold(1, 1, releasePoint);
                (u8 &)hitPlayer = held;
                if ((held & 0xFF) == true)
                    break;
            }
        }
    }
}

const char *boss_HadouDan::getStateName(s32 state)
{
    if (state <= 0)
        return boss_HadouDan_stateNames[state];
    return 0;
}

void boss_HadouDan::onKill()
{
    boss_bossBase_releaseModels(this);
    boss_Effect_kill(&ball);
    boss_Effect_kill(&burst);
}

static inline s128 scaleByLane(s128 v, f32 factor)
{
    s128 bits;
    /* matching device: the factor as the first number of a vector. */
    asm("" : "=r"(bits) : "0"(factor));
    Vec x = (Vec)v, y = (Vec)bits;
    return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x);
}

static inline s128 addSigned(s128 a, s128 b)
{
    Vec x = (Vec)a, y = (Vec)b;
    return (s128)__builtin_mips5900_vadd(15, x, y, x);
}

/* Flies 4 units in each frame. It turns to the player until the player is more than 37 degrees beside its way. */
void boss_HadouDan::doUpdate()
{
    /* matching device: an empty loop, where the scheduling of the instructions begins anew. */
    while (0) {}
    const s128 &now = addSigned((s128 &)origin, scaleByLane((s128 &)direction, speed));
    (s128 &)origin = now;
    if (turns == true) {
        (u128 &)direction = boss_slerpDirection((u128 &)direction, boss_getDirectionToPlayer(now), turn);
        if (boss_getCosine(boss_getDirectionToPlayer((u128 &)origin), (u128 &)direction) < 0.8f)
            turns = false;
    }
    if (boss_bossBase_getTime(this, BOSS_STEP) > 10.0f) {
        missed = true;
        Entity_kill(this);
    }
    if (__builtin_sqrtf(Vector_dot((Vec)(u128 &)origin, (Vec)(u128 &)origin)) >= 200.0f) {
        missed = true;
        Entity_kill(this);
    }
    boss_Effect_setPosition(&ball, (u128 &)origin);
}

void boss_HadouDan::doPreDraw()
{
    boss_Effect_setPosition(&ball, (u128 &)origin);
}

/* Holds the player within 5 units, and stops turning then. */
void boss_HadouDan::interact()
{
    FoundShapes found;
    FoundObjects_constructInSphere(&found, (u128 &)origin, radius, 0, 4);
    for (s32 i = 0; i < found.count; i++) {
        if (isPlayer(found.entries[i].object)) {
            PlayerPart *player = (PlayerPart *)getPlayer()->query(D_006BF0A0);
            u8 held = player->hold(1, 1, releasePoint);
            if (held == true) {
                boss_Effect_setPosition(&burst, (u128 &)origin);
                boss_Effect_setDirection(&burst, (u128 &)direction);
                boss_Attachment_start(&burst);
                (u8 &)hitPlayer = held;
                turns = false;
            }
        }
    }
}

const char *boss_FireWave::getStateName(s32 state)
{
    if (state <= 0)
        return boss_FireWave_stateNames[state];
    return 0;
}

static inline s32 hasName(Entity *object, Octaword &name, const char *text)
{
    setName(&name, text);
    s32 same = 0;
    if (isEqual((VuWords)object->name.lo, (VuWords)name.lo))
        same = isEqual((VuWords)object->name.hi, (VuWords)name.hi) != 0;
    return same;
}

/* Hits along a line from its front to the place where it began, at most 40 units: the player, and everything else that
 * can be hit, except the boss. */
void boss_FireWave::interact()
{
    if (ended) {
        Entity_kill(this);
        return;
    }
    FoundShapes found;
    Hit hit;
    Octaword name;
    u128 now = (u128 &)origin;
    u128 end = start;
    u128 way = subtract(now, end);
    u128 front = subtract(add(now, vector(0.0f, 5.0f, 0.0f, 0.0f)), scaled((u128 &)direction, 5.0f));
    f32 distance = __builtin_sqrtf(Vector_dot((Vec)way, (Vec)way));
    f32 longest = length;
    s32 tooLong = longest < distance;
    if (tooLong & 0xFF)
        end = subtract((u128 &)origin, scaled((u128 &)direction, longest));
    FoundObjects_constructInCapsule(&found, front, end, 4.0f, this, 4);
    for (s32 i = 0; i < found.count; i++) {
        Entity *object = found.entries[i].object;
        if (isPlayer(object)) {
            makeHit(&hit, "fireWave", (u128 &)direction, (u128 &)origin, serial);
            /* matching device, here and below: compare by exclusive or. */
            if ((object->onHit(this, 0, &hit) ^ 1) == 0) {
                boss_Effect_setPosition(&burst, (u128 &)object->position);
                boss_Attachment_start(&burst);
                ended = true;
            }
        } else {
            if ((hasName(object, name, "Red") ^ 1) != 0) {
                makeHit(&hit, "fireWave", (u128 &)direction, (u128 &)origin, serial);
                object->onHit(this, 0, &hit);
            }
        }
    }
}

void boss_FireWave::onKill()
{
    boss_bossBase_releaseModels(this);
}

/* Runs 60 units per second and leaves a flame every third frame. It ends after 10 seconds or 100 units from the middle
 * of the stage. */
void boss_FireWave::doUpdate()
{
    /* matching device: a reference, so that the last call does not become a jump */
    const u128 &now = add((u128 &)origin, scaled(scaled((u128 &)direction, speed), frameTime));
    (u128 &)origin = now;
    ++frames;
    boss_Effect_setPosition(&flames, now);
    if (frames % flameInterval == 0)
        boss_Attachment_start(&flames);
    if (boss_bossBase_getTime(this, BOSS_STEP) >= 10.0f)
        Entity_kill(this);
    if (__builtin_sqrtf(Vector_dot((Vec)(u128 &)origin, (Vec)(u128 &)origin)) >= 100.0f)
        Entity_kill(this);
}
