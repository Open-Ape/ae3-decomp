/*
 * Specter, the last boss (stages specter1_c and specter2_a): the manager, the boss with his states, his weapons and doubles, the
 * floor of the second fight and the two demos at the beginning. The header says what the classes are; docs/game/bosses.md describes
 * the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/specter.h"
#include "game/bosses/specter_local.h"

/* The part "player" of the player. */
struct PlayerPart {
    virtual s32 getState();
    virtual void unknown_04();
    /* 0x08: an object takes hold of the player and puts it somewhere (holds = 1), or lets it go; here always without a place */
    virtual void place(s32 holds, const WorldMatrix *place);
};

struct ManagerSettings;                 /* the values that the game keeps from one stage to the next */

extern "C" {
extern boss_MotionEntry boss_Specter_motions[28];
extern boss_MotionEntry boss_Specter_chairMotions[22];
extern boss_MotionEntry boss_Floar_outerMotions[1];
extern boss_MotionEntry boss_Floar_centerMotions[1];
extern boss_MotionEntry boss_StartDemoSP1_turtleMotions[1];
extern boss_MotionEntry boss_StartDemoSP2_boyMotions[2];
extern boss_MotionEntry boss_StartDemoSP2_girlMotions[2];
extern const char *boss_Specter_effectNames[30];         /* for the debug menu */
extern const char *boss_LiftField_stateNames[1], *boss_Specter_stateNames[15], *boss_StartDemoSP1_stateNames[1];
extern const char *boss_StartDemoSP1_cameras[2], *boss_StartDemoSP2_stateNames[1], *boss_Floar_stateNames[1];
extern const char *boss_ThrowObjectSpecter_stateNames[1], *boss_LaserSpecter_stateNames[1], *boss_Explosion_stateNames[1];
extern const char *boss_ShildSp_stateNames[1], *boss_FakeSpecter_stateNames[1], *boss_MissileSpecter_stateNames[1];
/* The debug menu of the boss can change these three. */
extern f32 boss_ThrowObjectSpecter_fallDelay;   /* 1.5 seconds: the head waits above before each fall */
extern f32 boss_Specter_bodyAttackPause;        /* 2 seconds: he stands still after the body attacks */
extern f32 boss_Floar_rise;                     /* 4.5 units: a floor goes up before it sinks */
extern bool boss_Specter_stopsHelpers;          /* floors and doubles stand still; only set to false */
extern s32 boss_LiftField_nextFloor;            /* LIFT_ONE_BY_ONE */
extern bool boss_Floar_soundPlayed;             /* only one floor makes a sound in each frame */
extern bool boss_Floar_unknownFlag;
extern f32 game_pictureTime;                  /* seconds per frame */
extern s64 D_006A2F28;                  /* counts the blows: Hit::serial */
extern f32 D_00649918;                  /* the energy of the player (probably) */
extern u8 preference_hideAll, preference_boss_debug;       /* debug settings (probably): with the second one and without the first one the friend is
                                         * free from the beginning */

/* stage, tables */
const char *stage_getAreaName();            /* the name of the stage: specter1_c */
s32 Exdbb_SpecterParam_getTypeName();                    /* the type of b_SpecterParam.exdb */
SpecterParam *Exdbb_SpecterParam_getRow(s32 table, s32 row);
s32 ExdbMonkeyProfile_getTypeName();                    /* the type of monkeyprofile.exdb */
void *ExdbMonkeyProfile_findRow(s32 table, Octaword name); /* its row with this name, or 0 */
void *findDamageReceiver(const Octaword &boss); /* how the kinds of hits work on a boss */
void *DamageReceiver_getReaction(void *resistances, const Hit *hit);
f32 boss_getGeneralFloat(s32 row, s32 column); /* a number of b_GenelalFloatTbl.exdb */
s32 boss_pickModeByName(const char *row);     /* draws an attack from a row of boss_mode_select.exdb */
s32 boss_pickModeByNameOffset(const char *row, s32 distance); /* draws one from a row for a distance (probably) */
s32 boss_pickWeighted(const s32 *chances, s32 count); /* draws a number from 0 to count - 1; chances says how often each one comes */
s32 boss_getDistanceLevel(u128 a, u128 b, s32 row); /* the level of their distance in a row of boss_distance.exdb */
f32 Random_float(void *random, f32 low, f32 high); /* a number at random */
f32 Random_nextFloat(void *random);        /* the same, 0 to 1 */
void *getAreaValues();                  /* the ManagerSettings */
s32 Variables_getNumber(void *settings, const Octaword &name); /* whether this flag is set; only the low byte counts */
void Variables_setNumber(void *settings, const Octaword &name, s32 value);
void boss_createCamerasSpecter();                   /* creates the cameras of the stage (probably) */

/* player, other objects */
Entity *getPlayer();
void boss_pushPlayerTo(u128 place);         /* pushes the player to a place */
s32 isSlingshot(Entity *entity);      /* it is a shot of the slingshot */
Entity *entities_find(const Octaword &name);
void Entity_kill(Entity *entity);
void boss_releasePlayer();                   /* lets the player go again */
void boss_DemoEvent_reset(boss_DemoEvent *self); /* the player stays where the event puts it (probably) */
void boss_DemoEvent_setPlace(boss_DemoEvent *self, const WorldMatrix *place); /* where the player stands afterwards */
void boss_DebugMenus_release(boss_DebugMenus *menus); /* frees them */
s32 boss_Cutin_create(const char *picture, u8 releasesPlayer, f32 delay); /* a picture slides over the screen, the game stops */
void ShockWave_create(const Octaword &name, const char *kind, u128 position, Entity *owner);
Entity *Exploade_create(const Octaword &name, const char *kind, u128 position, u128 direction, Entity *owner);
struct boss_Drag *boss_Drag_construct(struct boss_Drag *self, Entity *target, s32, f32 seconds); /* pushes an object for some time */
void chipItems_drop(s32 kind, u128 position, u128 direction, s32 item, s32 count, s32, f32); /* an item falls down */
void Scene_deleteModel(void *scene, SceneryModel *model); /* takes an object out of the scene */
void *getSceneManager();                  /* the scenes that are loaded */
void *SceneManager_find(void *scenes, const Octaword &name);
void *getTexDb();                  /* the textures */
s32 TexDb_findText(void *textures, const char *name);
void Model_replaceTextureNumberIn(void *skeleton, s32 from, s32 to, const Octaword &material, s32); /* gives a part of a model another texture */
void Model_setTextureOffset(void *skeleton, const Octaword &material, s32, u128 offset); /* moves the texture of a part */

/* camera and picture */
void boss_resetPlayCamera(f32 seconds);        /* back to the camera behind the player */
void boss_beginFlagEvent();                   /* the rest of the game waits (an event without a demo) ... */
void boss_endFlagEvent();                   /* ... and goes on */
void screenGhost_start(f32 seconds, f32 strength); /* an effect on the whole picture */
void boss_Util_MotionCamera_setPlace(boss_Util_MotionCamera *self, const WorldMatrix *place); /* its motions begin there */

/* models, motions */
bool boss_Puppet_hasPlayed(PuppetModel *model, const char *motion); /* this motion is over; 0 for any */
void boss_Puppet_placeModel(PuppetModel *model); /* puts the bones where the motion wants them (probably) */
void Puppet_setShadowMark(PuppetModel *model, const Octaword &point); /* the point that its shadow follows (probably) */
void Puppet_setAngle(PuppetModel *model, f32 radians); /* turns it */
void Puppet_setContext(PuppetModel *model, s32 mode); /* the way the model is drawn (probably) */
void Puppet_attachModel(PuppetModel *model, const Octaword &part); /* hides a part of it (probably) */
void boss_Motion_set(boss_Motion *self, const char *name); /* begins a motion */
f32 boss_Motion_advance(boss_Motion *self);   /* moves it on */
s32 boss_Motion_findTrack(boss_Motion *self, const char *joint); /* the number of a joint */
u128 boss_Motion_getPosition(boss_Motion *self, s32 joint); /* its position (probably) */
u128 boss_Motion_getScale(boss_Motion *self, s32 joint); /* its scale (probably) */

/* effects, sounds, energy, hits */
void boss_Attachment_setStopsWithIt(boss_Attachment *self, s32 stopsWithIt);
void boss_Effect_setDirection(boss_Effect *self, u128 direction);
void boss_Effect_setMatrix(boss_Effect *self, const WorldMatrix &matrix);
/* picks one at random */
boss_Sound *boss_pickSound(s32 silence, boss_Sound *a, boss_Sound *b, boss_Sound *c, boss_Sound *d, boss_Sound *e);
void boss_Energy_init(boss_Energy *self, const char *name, u8 exact, f32 full);
void boss_Energy_addToDebugMenu(boss_Energy *self, Entity *owner, boss_DebugMenus *menus); /* shows it in the debug menu */
void boss_PlayerEnergy_watch(boss_PlayerEnergy *self, boss_PlayerListener *listener); /* tells the listener */
void boss_HitReaction_report(boss_HitReaction *self, boss_HitListener *listener); /* tells the listener what the hits did */
void boss_HitReaction_hit(boss_HitReaction *self, f32 power); /* counts a hit */
void boss_HitReaction_reset(boss_HitReaction *self);
void boss_HitReaction_setFlinches(boss_HitReaction *self, s32 flinches);
void boss_HitReaction_setAddsUp(boss_HitReaction *self, s32 addsUp);
void boss_ColorFlash_apply(boss_ColorFlash *self); /* gives the model its color */
void boss_HitList_addCapsule(boss_HitList *self, u128 from, u128 to, Entity *source, f32 radius, Hit hit); /* a hit along a line */
void boss_HitList_deliver(boss_HitList *self); /* delivers the hits */
void boss_ShapeList_enter(boss_ShapeList *self); /* in this frame others can hit the shapes */
void boss_DizzyStars_init(boss_DizzyStars *self, Entity *owner, const char *point, const RowMatrix &place);
void boss_DizzyStars_update(boss_DizzyStars *self); /* moves them on */
void boss_DizzyStars_show(boss_DizzyStars *self, u8 on);
void boss_enterMonkey(u128 position, const Octaword &profile); /* where the monkey is, for the gadget that finds monkeys */
void boss_markMonkey(const Octaword &profile); /* marks the monkey as caught in the collection */
u8 boss_isMonkeyPartHidden();
void boss_VectorSlide_update(boss_VectorSlide *self); /* moves it on */
void boss_Throw_solve(struct boss_Throw *self, s32 mode); /* works out what is missing of a jump; 2: time and speed */

/* directions, curves */
u128 boss_rotateToward(u128 from, u128 to, f32 rate); /* turns a direction toward another (probably also up and down) */
u128 boss_blendDirection(u128 from, u128 to, f32 rate); /* the same; rate per second */
f32 boss_getCosine(u128 a, u128 b);      /* the cosine of the angle about Y between two directions */
f32 Vector_dot(u128 a, u128 b);      /* the product of two vectors */
u128 multiplyMatrixVector(const WorldMatrix *m, u128 v); /* m * v */
u128 simd_withW(u128 v, f32 w);      /* v with another fourth number */
WorldMatrix *Matrix_fromQuaternion(WorldMatrix *out, Vec quaternion); /* the matrix of a rotation */
void Curve_setFourPoints(boss_Curve *self, u128 start, Vec second, Vec third, Vec end, s32 closed);
s32 Curve_move(boss_Curve *self, f32 length); /* moves on by a length */
u128 Curve_calculatePoint(boss_Curve *self);   /* works out the point */
u128 Curve_calculateTangent(boss_Curve *self);   /* and the tangent */

/* below */
void boss_specter_initStatics(s32 construct, s32 priority);
void boss_LiftField_stateOneByOne(boss_LiftField *self);
void boss_LiftField_stateWait(boss_LiftField *self);
void boss_LiftField_stateRestart(boss_LiftField *self);
s32 boss_LiftField_isStill(boss_LiftField *self);
void boss_Specter_readParameters(boss_Specter *self);
void boss_Specter_initEffects(boss_Specter *self);
void boss_Specter_stateFly(boss_Specter *self);
void boss_Specter_stateLaser(boss_Specter *self);
void boss_Specter_stateThrow(boss_Specter *self);
void boss_Specter_stateBodyAttack(boss_Specter *self);
void boss_Specter_stateSplit(boss_Specter *self);
void boss_Specter_stateDoubles(boss_Specter *self);
void boss_Specter_stateFall(boss_Specter *self);
void boss_Specter_stateExplosion(boss_Specter *self);
void boss_Specter_stateDownDamage(boss_Specter *self);
void boss_Specter_stateReturn(boss_Specter *self);
void boss_Specter_stateGoHigh(boss_Specter *self);
void boss_Specter_stateGoLow(boss_Specter *self);
void boss_Specter_stateCaught(boss_Specter *self);
s32 boss_Specter_chooseNextState(boss_Specter *self);
void boss_StartDemoSP1_initEffects(boss_StartDemoSP1 *self);
void boss_StartDemoSP1_statePlay(boss_StartDemoSP1 *self);
void boss_StartDemoSP2_stateCaptive(boss_StartDemoSP2 *self);
void boss_StartDemoSP2_stateBreak(boss_StartDemoSP2 *self);
void boss_StartDemoSP2_stateFree(boss_StartDemoSP2 *self);
void boss_StartDemoSP2_turnFriend(boss_StartDemoSP2 *self);
void boss_Floar_stateSink(boss_Floar *self);
void boss_ThrowObjectSpecter_stateFall(boss_ThrowObjectSpecter *self);
void boss_ShildSp_stateVanish(boss_ShildSp *self);
void boss_FakeSpecter_initEffects(boss_FakeSpecter *self);
void boss_FakeSpecter_stateAttack(boss_FakeSpecter *self);
void boss_FakeSpecter_stateVanish(boss_FakeSpecter *self);
void boss_FakeSpecter_vanish(boss_FakeSpecter *self);
s32 boss_FakeSpecter_findReal(void);
boss_FakeSpecter *boss_FakeSpecter_find(s32 number);
bool boss_FakeSpecter_areDone();
void boss_MissileSpecter_stateRise(boss_MissileSpecter *self);
void boss_MissileSpecter_stateFall(boss_MissileSpecter *self);
u128 Vector_withHeight(u128 v, f32 y);
PlaceMatrix *Matrix_makeTranslation(PlaceMatrix *out, Vec position);
}

static const ShortName playerPart = {"player"};
static const ShortName monkeyPart = {"monkey"};

static inline boss_Puppet *puppetOf(boss_bossBase *self) { return (boss_Puppet *)self->model; }

/* A number that no float can be larger than, for the limits of a debug menu. */
#define NO_LIMIT -largestNumber(), largestNumber()

static inline void play(boss_Specter *self, const char *motion)
{
    boss_Puppet_play(self->model, motion);
    boss_Puppet_play(self->chair, motion);
}

static inline void nextStep(boss_bossBase *self) { boss_bossBase_advance(self, BOSS_STEP); }
static inline f32 stepTime(boss_bossBase *self) { return boss_bossBase_getTime(self, BOSS_STEP); }
static inline void begin(boss_bossBase *self, s32 state) { boss_bossBase_setState(self, state, true); }

/* How his model reacts to hits: not at all during most attacks. */
static inline void setReaction(boss_Specter *self, s32 on)
{
    boss_HitReaction_setFlinches(&self->reaction, on);
    boss_HitReaction_setAddsUp(&self->reaction, on);
}

/* An object by its name, as one of the bosses. */
static inline boss_bossBase *find(const char *name)
{
    return (boss_bossBase *)entities_find(Octaword_fromText(name));
}

static inline void beginIfThere(const char *name, s32 state)
{
    boss_bossBase *object = find(name);
    if (object)
        begin(object, state);
}

/* All effects of the fight, for the debug menu. */
const char *boss_Specter_effectNames[30] = {
    "fx_sp2_chair1_m", "fx_sp2_chair2_m", "fx_sp2_shield2_m", "fx_bs2_laser2_m",
    "fx_bs2_laser3_m", "fx_bs2_laser4_m", "fx_bs2_laser5_m", "fx_bs2_laser6_m",
    "fx_sp2_missile2_m", "fx_sp2_missile3_m", "fx_sp2_beam1_m", "fx_sp2_beam2_m",
    "fx_sp2_beam3_m", "fx_sp2_beam4_m", "fx_sp2_beam5_m", "fx_sp2_warp1_m",
    "fx_sp2_warp2_m", "fx_sp2_yarare1_m", "fx_sp2_yarare2_m", "fx_sp2_ko_m",
    "fx_sp2_chairKo1_m", "fx_sp2_chairKo2_m", "fx_sp2_fall1_m", "fx_sp2_dome2_m",
    "fx_sp2_gorinage1_m", "fx_sp2_warp1_m", "fx_sp2_warp2_m", "fx_sp2_warp3_m",
    "fx_sp2_capsule_shock", "fx_sp2_capsule_broke",
};

/* The same as vector. matching device: other types for the halves. */
static inline u128 vectorWords(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = pair(y, x);
    Words zw = pair(w, z);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The place of an object as a vector whose numbers can be written one by one. */
#define placeIn(self) ((IndexedVector &)(self)->origin)

/* matching device: the name as a variable, for its place on the stack. */
static inline boss_bossBase *findByName(const char *text)
{
    Octaword name;
    return (boss_bossBase *)entities_find(writeName(&name, text));
}

/* ---- The stage and the motions ------------------------------------------------------------------------------------------ */

extern "C" {

s32 boss_Specter_getFight(void)
{
    return stage_getAreaName()[7] - '1';
}

boss_ManagerSpecter *boss_ManagerSpecter_create(const Octaword &name)
{
    return new boss_ManagerSpecter(name);
}

/* Fills the tables of motions. In the original the compiler makes this from the tables. */
void boss_specter_initStatics(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        boss_MotionEntry *body = boss_Specter_motions;
        boss_MotionEntry *chair = boss_Specter_chairMotions;
        boss_MotionEntry *outer = boss_Floar_outerMotions;
        boss_MotionEntry *center = boss_Floar_centerMotions;
        boss_MotionEntry *turtle = boss_StartDemoSP1_turtleMotions;
        boss_MotionEntry *boy = boss_StartDemoSP2_boyMotions;
        boss_MotionEntry *girl = boss_StartDemoSP2_girlMotions;
        SET_MOTION(body[0], "WAIT", "bos_sp2_wait1_a_m", true);
        SET_MOTION_THEN(body[1], "Laser0", "bos_sp2_laser1_a_m", "Laser1");
        SET_MOTION(body[2], "Laser1", "bos_sp2_laser2_a_m", true);
        SET_MOTION_THEN(body[3], "Laser2", "bos_sp2_laser3_a_m", "WAIT");
        SET_MOTION(body[4], "Golinage", "bos_sp2_gorinage1_a_m", false);
        SET_MOTION(body[5], "Missile", "bos_sp2_missile1_a_m", false);
        SET_MOTION(body[6], "BodyAttack", "bos_sp2_atack1_a_m", false);
        SET_MOTION_THEN(body[7], "Attack", "bos_sp2_atack2_a_m", "WAIT");
        SET_MOTION(body[8], "Damage", "bos_sp2_yarare1_a_m", false);
        SET_MOTION_THEN(body[9], "DamageEx0", "bos_sp2_yarare21_a_m", "DamageEx1");
        SET_MOTION(body[10], "DamageEx1", "bos_sp2_yarare22_a_m", true);
        SET_MOTION_THEN(body[11], "DamageEx2", "bos_sp2_yarare23_a_m", "DamageEx3");
        SET_MOTION(body[12], "DamageEx3", "bos_sp2_yarare24_a_m", true);
        SET_MOTION(body[13], "ExpAttack0", "bos_sp2_dome11_a_m", false);
        SET_MOTION_THEN(body[14], "ExpAttack1", "bos_sp2_dome12_a_m", "ExpAttack2");
        SET_MOTION(body[15], "ExpAttack2", "bos_sp2_dome13_a_m", true);
        SET_MOTION_THEN(body[16], "ExpAttack3", "bos_sp2_dome14_a_m", "ExpAttack4");
        SET_MOTION(body[17], "ExpAttack4", "bos_sp2_dome15_a_m", false);
        SET_MOTION_THEN(body[18], "ExpAttack5", "bos_sp2_dome16_a_m", "WAIT");
        SET_MOTION_THEN(body[19], "TriAttack0", "bos_sp2_triangle1_a_m", "TriAttack1");
        SET_MOTION(body[20], "TriAttack1", "bos_sp2_triangle2_a_m", true);
        SET_MOTION_THEN(body[21], "TriAttack2", "bos_sp2_triangle3_a_m", "TriAttack3");
        SET_MOTION(body[22], "TriAttack3", "bos_sp2_triangle4_a_m", false);
        SET_MOTION(body[23], "TriAttack4", "bos_sp2_triangle5_a_m", false);
        SET_MOTION(body[24], "Demo", "dem_sp1c_specter1_m", false);
        SET_MOTION(body[25], "Warp", "bos_sp2_warp1_a_m", false);
        SET_MOTION(body[26], "DownDamage", "bos_sp2_yarare3_a_m", false);
        SET_MOTION_THEN(body[27], "KoDamage", "bos_sp2_ko21_a_m", "DamageEx3");
        SET_MOTION(chair[0], "WAIT", "bos_sp2_wait1_b_m", true);
        SET_MOTION(chair[1], "Laser0", "bos_sp2_laser1_b_m", false);
        SET_MOTION(chair[2], "Laser1", "bos_sp2_laser2_b_m", false);
        SET_MOTION_THEN(chair[3], "Laser2", "bos_sp2_laser3_b_m", "WAIT");
        SET_MOTION(chair[4], "Golinage", "bos_sp2_gorinage1_b_m", false);
        SET_MOTION(chair[5], "Missile", "bos_sp2_missile1_b_m", false);
        SET_MOTION(chair[6], "BodyAttack", "bos_sp2_atack1_b_m", false);
        SET_MOTION_THEN(chair[7], "Attack", "bos_sp2_atack2_b_m", "WAIT");
        SET_MOTION(chair[8], "Damage", "bos_sp2_yarare1_b_m", false);
        SET_MOTION(chair[9], "DamageEx0", "bos_sp2_yarare21_b_m", false);
        SET_MOTION(chair[10], "DamageEx1", "bos_sp2_yarare22_b_m", false);
        SET_MOTION(chair[11], "DamageEx2", "bos_sp2_yarare23_b_m", false);
        SET_MOTION(chair[12], "DamageEx3", "bos_sp2_yarare24_b_m", false);
        SET_MOTION(chair[13], "DamageEx3", "bos_sp2_yarare24_b_m", false);
        SET_MOTION_THEN(chair[14], "ExpAttack5", "bos_sp2_dome16_b_m", "WAIT");
        SET_MOTION_THEN(chair[15], "TriAttack0", "bos_sp2_triangle1_b_m", "TriAttack1");
        SET_MOTION(chair[16], "TriAttack1", "bos_sp2_triangle2_b_m", true);
        SET_MOTION_THEN(chair[17], "TriAttack2", "bos_sp2_triangle3_b_m", "TriAttack3");
        SET_MOTION(chair[18], "TriAttack3", "bos_sp2_triangle4_b_m", false);
        SET_MOTION(chair[19], "TriAttack4", "bos_sp2_triangle5_b_m", false);
        SET_MOTION(chair[20], "Demo", "dem_sp1c_chiar1_m", false);
        SET_MOTION(chair[21], "Warp", "bos_sp2_warp1_b_m", false);
        SET_MOTION(outer[0], "Drop", "a_sp2_asiba_soto_anim", false);
        SET_MOTION(center[0], "Drop", "a_sp2_asiba_center_anim", false);
        SET_MOTION(turtle[0], "Demo", "dem_sp1c_tatol1_m", false);
        SET_MOTION(boy[0], "Wait", "pl_b_nrm_std_s_hand", true);
        SET_MOTION_THEN(boy[1], "Damage", "pl_b_nrm_dmg_s_smalls", "Wait");
        SET_MOTION(girl[0], "Wait", "pl_g_nrm_std_s_hand", true);
        SET_MOTION_THEN(girl[1], "Damage", "pl_g_nrm_dmg_s_smalls", "Wait");
    }
}

/* Called when the game starts. */
void boss_specter_constructStatics(void)
{
    boss_specter_initStatics(1, 0xFFFF);
}

}

/* ---- The manager -------------------------------------------------------------------------------------------------------- */

static inline bool isSameName(const Octaword &a, const Octaword &b) { return equalHalf(a.lo, b.lo) && equalHalf(a.hi, b.hi); }
static inline const Octaword &getStage() { return *(const Octaword *)stage_getAreaName(); }

/* In the first fight the demo comes first, unless it has been seen (demoSkip). */
inline boss_ManagerSpecter::boss_ManagerSpecter(const Octaword &name) : boss_Manager(name)
{
#ifndef VERSION_SCPS_15096
    boss = 0;
#endif
    boss_createCamerasSpecter();
    const Octaword &stage = getStage();
    Octaword firstStage = Octaword_fromText("specter1_c");
    if (isSameName(stage, firstStage)) {
        s32 seen = Variables_getNumber(getAreaValues(), Octaword_fromText("demoSkip")) & 0xFF;
        Variables_setNumber(getAreaValues(), Octaword_fromText("demoSkip"), 1);
        if (!seen) {
            new boss_StartDemoSP1;
            boss_switchCamera("CtrlCam", 0.0f);
        } else {
            boss = new boss_Specter;
            boss_switchCamera("BattleCamera", 0.0f);
        }
    } else if (isSameName(getStage(), Octaword_fromText("specter2_a"))) {
        boss = new boss_Specter;
        boss_switchCamera("BattleCamera", 0.0f);
        new boss_StartDemoSP2;
        new boss_LiftField;
    }
    boss_debugMenu_setEffects(boss_Specter_effectNames, 30);
}

inline boss_LiftField::boss_LiftField() : boss_bossBase(nameOf(Octaword_fromText("LiftField")), zeroVector(), ENTITY_BOSS)
{
    for (s32 i = 0; i < 9; i++)
        floors[i] = new boss_Floar(i);
    entersShapes = true;
    unknown_79 = true;
    share = 0.4f;
    boss_bossBase_setState(this, LIFT_FIRST_HALF, true);
}

/* ---- The boss ------------------------------------------------------------------------------------------------------------ */

/* Flies at startHight over the middle, at once in the state SPECTER_FLY. */
inline boss_Specter::boss_Specter()
    : boss_bossBase(nameOf(Octaword_fromText("Specter")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), energy(this, 0.0f), flash(this),
      unknown_2120(this, 0.0f), resistances(findDamageReceiver(Octaword_fromText("specter02")))
{
    radius = simd_Vector_make(0.0f, 0.0f, 30.0f, 0.0f);
    center = boss_getPlayerPosition();
    angle = Random_float(gameRandom, 0.0f, 100.0f);
    boss_Specter_readParameters(this);
    addPart(parts, &push);
    addPart(parts, &energy);
    addPart(parts, &move);
    addPart(parts, &chairMove);
    addPart(parts, &unknown_2120);
    addPart(parts, &doubles[0]);
    addPart(parts, &doubles[1]);
    addPart(parts, &doubles[2]);
    (u128 &)origin = vector(0.0f, startHight, 0.0f, 0.0f);
    unknown_2120.value = 1.0f;
    unknown_2120.time = 0.0f;

    model = new boss_Puppet(this, Octaword_fromText("bos_sp2_body"), boss_Specter_motions, 28);
    Puppet_addShapes(model, Octaword_fromText("col_sp2_body"));
    Puppet_addCollision(model, Octaword_fromText("col_sp2_body"));
    flash.skeleton = boss_Puppet_getModel(model);
    chair = new boss_Puppet(this, Octaword_fromText("bos_sp2_chair"), boss_Specter_chairMotions, 22);
    Puppet_addShapes(chair, Octaword_fromText("col_sp2_chair"));
    Puppet_addCollision(chair, Octaword_fromText("col_sp2_chair"));
    chair->firstShape() = 100;
    play(this, "WAIT");
    unknown_79 = true;
    entersShapes = true;
    boss_Specter_initEffects(this);
    f32 all = bodySize;
    (u128 &)scale = vector(all, all, all, 0.0f);
    sitsInChair = true;
    isHigh = true;
    boss_Energy_init(&energy, "specterHP", false, fullEnergy);
    boss_Energy_addToDebugMenu(&energy, this, &debugMenus);
    boss_bossBase_setState(this, SPECTER_FLY, true);
    boss_HitReaction_reset(&reaction);
    turnMode = SPECTER_TURNS;
    puppetOf(this)->unknown_AD() = true;
    puppetOf(this)->castsShadow() = true;
    specialTime = 0.0f;
    Puppet_setShadowMark(model, Octaword_fromText("mark_sp_waist"));
    puppetOf(this)->shadowHeight() = 160.0f;
    puppetOf(this)->shadowSize() = 10.0f;
    /* "wait for the fall", "pause after the body attack", "rise of the floor" */
    boss_DebugMenus_addFloat(&debugMenus, 0.1f, NO_LIMIT, this, 0, "落下待ち", &boss_ThrowObjectSpecter_fallDelay);
    boss_DebugMenus_addFloat(&debugMenus, 0.1f, NO_LIMIT, this, 0, "体当たりの隙", &boss_Specter_bodyAttackPause);
    boss_DebugMenus_addFloat(&debugMenus, 0.1f, NO_LIMIT, this, 0, "床上昇", &boss_Floar_rise);
}

/* The first time player and friend hang in two capsules, 30 units to the left and to the right of the middle and 60 units high. After a
 * lost fight the friend is at its place for the fight, 200 units to the side, from the beginning. */
inline boss_StartDemoSP2::boss_StartDemoSP2()
    : boss_bossBase(nameOf(Octaword_fromText("StartDemoSP2")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), flash(this)
{
    addPart(parts, &friendPlace);
    boss_Effect_init(&shocks[0], this, "fx_sp2_capsule_shock", 1, 1);
    boss_Effect_init(&shocks[1], this, "fx_sp2_capsule_shock", 0, 0x10);
    boss_Effect_init(&broken, this, "fx_sp2_capsule_broke", 1, 1);
    boss_Sound_init(&shockSound, this, "COM2_PC_Damage_Electric", 0);
    boss_Sound_init(&metalSound, this, "COM2_Explosion_Metal", 0);
    boss_Sound_init(&iceSound, this, "COM2_Explosion_Ice", 0);
    boss_Sound_init(&hitSound1, this, "COM2_Saru_Get5", 0);
    boss_Sound_init(&hitSound2, this, "COM2_Saru_Get2", 0);
    boss_Sound_init(&burstSound, this, "Mech_PunchGar_Bakuretu_Hit", 0);
    boss_Sound_init(&freeSound, this, "COM2_StageClear_Effect", 0);
    capsule = boss_bossBase_createScenery(this, "default", "a_sp2_a_capsule");
    if (!boss_getHero()) {
        friendModel = new boss_Puppet(this, Octaword_fromText("pl_g_nrm"), boss_StartDemoSP2_girlMotions, 2);
        Puppet_attachModel(friendModel, Octaword_fromText("pl_g_nrm_skirt2"));
        friendGoal = vector(200.0f, 60.0f, 0.0f, 0.0f);
    } else {
        friendModel = new boss_Puppet(this, Octaword_fromText("pl_b_nrm"), boss_StartDemoSP2_boyMotions, 2);
        friendGoal = vector(-200.0f, 60.0f, 0.0f, 0.0f);
    }
    boss_Puppet_play(friendModel, "Wait");
    unknown_79 = true;
    entersShapes = true;
    for (s32 i = 0; i < 2; ++i)
        swayTime[i] = Random_nextFloat(gameRandom);
    s32 isFree = Variables_getNumber(getAreaValues(), Octaword_fromText("demoEnd")) & 0xFF;
    bool skips = false;
    if (preference_boss_debug)
        skips = preference_hideAll == 0;
    isFree = skips ? 1 : isFree;
    if (!isFree) {
        scenery = boss_bossBase_createScenery(this, "default", "a_sp2_a_capsule");
        flash.skeleton = scenery;
        boss_bossBase_setState(this, CAPSULE_CLOSED, true);
        if (!boss_getHero()) {
            u128 place = vector(-30.0f, 60.0f, 0.0f, 0.0f);
            (u128 &)origin = place;
            boss_pushPlayerTo(place);
            boss_bossBase_setState(find("Specter"), SPECTER_START, true);
            boss_switchCamera("sp2StartFix", 0.0f);
            friendPlace.time = 0.0f;
            friendPlace.value = vector(30.0f, 60.0f, 0.0f, 0.0f);
            friendDirection = bits(normalize((Vec)vector(-0.5f, 0.0f, -1.0f, 0.0f)));
        } else {
            u128 place = vector(30.0f, 60.0f, 0.0f, 0.0f);
            (u128 &)origin = place;
            boss_pushPlayerTo(place);
            boss_bossBase_setState(find("Specter"), SPECTER_START, true);
            boss_switchCamera("sp2StartFix", 0.0f);
            friendPlace.time = 0.0f;
            friendPlace.value = vector(-30.0f, 60.0f, 0.0f, 0.0f);
            friendDirection = bits(normalize((Vec)vector(0.5f, 0.0f, -1.0f, 0.0f)));
        }
    } else {
        scenery = 0;
        friendPlace.value = friendGoal;
        friendPlace.time = 0.0f;
        boss_bossBase_setState(this, CAPSULE_FREE, true);
    }
    unknown_178 = boss_bossBase_createScenery(this, "default", "a_sp2_a_uso");
    capsuleEnergy = 21.0f;
}

void boss_ManagerSpecter::onDebugTriangle()
{
#ifndef VERSION_SCPS_15096
    if (boss)
        boss_bossBase_setState(boss, SPECTER_SPLIT, true);
#endif
}

void boss_ManagerSpecter::onDebugSquare()
{
}

/* ---- The floor ----------------------------------------------------------------------------------------------------------- */

const char *boss_LiftField::getStateName(s32 state)
{
    if (state < 1)
        return boss_LiftField_stateNames[state];
    return 0;
}

static inline void moveFloor(boss_LiftField *self, s32 number, s32 state)
{
    boss_bossBase_setState(self->floors[number], state, true);
}

/* Each pattern takes one frame; the floors do the rest by themselves. */
void boss_LiftField::doUpdate()
{
    switch ((u32)bossState) {
    case LIFT_READY:
        break;
    case LIFT_FIRST_HALF:
        moveFloor(this, 0, FLOAR_SINKS);
        moveFloor(this, 1, FLOAR_SINKS);
        moveFloor(this, 2, FLOAR_SINKS);
        moveFloor(this, 3, FLOAR_SINKS);
        boss_bossBase_setState(this, LIFT_WAIT, true);
        break;
    case LIFT_SECOND_HALF:
        moveFloor(this, 4, FLOAR_SINKS);
        moveFloor(this, 5, FLOAR_SINKS);
        moveFloor(this, 6, FLOAR_SINKS);
        moveFloor(this, 7, FLOAR_SINKS);
        boss_bossBase_setState(this, LIFT_WAIT, true);
        break;
    case LIFT_CROSS_1:
        moveFloor(this, 0, FLOAR_SINKS);
        moveFloor(this, 1, FLOAR_SINKS);
        moveFloor(this, 4, FLOAR_SINKS);
        moveFloor(this, 5, FLOAR_SINKS);
        boss_bossBase_setState(this, LIFT_WAIT, true);
        break;
    case LIFT_CROSS_2:
        moveFloor(this, 2, FLOAR_SINKS);
        moveFloor(this, 3, FLOAR_SINKS);
        moveFloor(this, 6, FLOAR_SINKS);
        moveFloor(this, 7, FLOAR_SINKS);
        boss_bossBase_setState(this, LIFT_WAIT, true);
        break;
    case LIFT_ONE_BY_ONE:
        boss_LiftField_stateOneByOne(this);
        break;
    case LIFT_ALMOST_ALL:
        moveFloor(this, 1, FLOAR_SINKS);
        moveFloor(this, 2, FLOAR_SINKS);
        moveFloor(this, 3, FLOAR_SINKS);
        moveFloor(this, 5, FLOAR_SINKS);
        moveFloor(this, 6, FLOAR_SINKS);
        moveFloor(this, 7, FLOAR_SINKS);
        boss_bossBase_setState(this, LIFT_WAIT, true);
        break;
    case LIFT_WAIT:
        boss_LiftField_stateWait(this);
        break;
    case LIFT_ALL_UP:
        moveFloor(this, 0, FLOAR_RETURNS);
        moveFloor(this, 1, FLOAR_RETURNS);
        moveFloor(this, 2, FLOAR_RETURNS);
        moveFloor(this, 3, FLOAR_RETURNS);
        moveFloor(this, 4, FLOAR_RETURNS);
        moveFloor(this, 5, FLOAR_RETURNS);
        moveFloor(this, 6, FLOAR_RETURNS);
        moveFloor(this, 7, FLOAR_RETURNS);
        break;
    case LIFT_RESTART:
        boss_LiftField_stateRestart(this);
        break;
    }
}

void boss_LiftField::doPreDraw()
{
}

extern "C" {

void boss_LiftField_stateOneByOne(boss_LiftField *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_LiftField_nextFloor = 0;
        nextStep(self);
        /* fall through */
    case 1:
        if (boss_LiftField_nextFloor < 8) {
            moveFloor(self, boss_LiftField_nextFloor, FLOAR_SINKS);
            /* matching device: read the counter and the number first, then store the counter. */
            s32 next = boss_LiftField_nextFloor;
            f32 second = 1.0f;
            asm("" : "+f"(second), "+r"(next));
            boss_LiftField_nextFloor = next + 1;
            asm("" : : : "memory");
            self->stepDelay = second;
            return;
        }
        boss_bossBase_setState(self, LIFT_WAIT, true);
        return;
    case 2:
        return;
    }
}

/* Two seconds after the last floor has come back the next pattern begins. The order is 1, 2, 3, 4, 5, 1 ...: share is always 0.4,
 * so that after LIFT_SECOND_HALF never LIFT_ONE_BY_ONE follows, and after LIFT_ONE_BY_ONE never LIFT_ALMOST_ALL but LIFT_FIRST_HALF. */
void boss_LiftField_stateWait(boss_LiftField *self)
{
    s32 next;
    switch (self->activeStep()) {
    case 0:
        if (boss_LiftField_isStill(self))
            nextStep(self);
        break;
    case 1:
        nextStep(self);
        self->stepDelay = 2.0f;
        break;
    case 2:
        next = self->previousState;
        switch (next) {
        case LIFT_FIRST_HALF:
        case LIFT_CROSS_1:
        case LIFT_CROSS_2:
            next++;
            break;
        case LIFT_SECOND_HALF:
            next = self->share > 0.5f ? LIFT_ONE_BY_ONE : LIFT_CROSS_1;
            break;
        case LIFT_ONE_BY_ONE:
            next = self->share > 0.25f ? LIFT_FIRST_HALF : LIFT_ALMOST_ALL;
            break;
        case LIFT_ALMOST_ALL:
        default:
            next = LIFT_FIRST_HALF;
            break;
        }
        boss_bossBase_setState(self, next, true);
        break;
    }
}

void boss_LiftField_stateRestart(boss_LiftField *self)
{
    switch (self->activeStep()) {
    case 0:
        moveFloor(self, 0, FLOAR_RETURNS);
        moveFloor(self, 1, FLOAR_RETURNS);
        moveFloor(self, 2, FLOAR_RETURNS);
        moveFloor(self, 3, FLOAR_RETURNS);
        moveFloor(self, 4, FLOAR_RETURNS);
        moveFloor(self, 5, FLOAR_RETURNS);
        moveFloor(self, 6, FLOAR_RETURNS);
        moveFloor(self, 7, FLOAR_RETURNS);
        nextStep(self);
        self->stepDelay = 0.5f;
        return;
    case 1:
        boss_bossBase_setState(self, Random_int(gameRandom, 0, 6) + 1, true);
        return;
    case 2:
        break;
    }
}

s32 boss_LiftField_isStill(boss_LiftField *self)
{
    for (s32 i = 0; i < 9; i++)
        if (self->floors[i]->bossState == FLOAR_SINKS)
            return 0;
    return 1;
}

void boss_Specter_readParameters(boss_Specter *self)
{
    SpecterParam *param = Exdbb_SpecterParam_getRow(configPool_findTable("b_SpecterParam.exdb", Exdbb_SpecterParam_getTypeName()), 0);
    self->fullEnergy = param->hpMax;
    self->turnSpeed = param->turnSpeed;
    self->bodySize = param->specterScalse;
    self->startHight = param->startHight;
    self->lowHight = param->lowHight;
    self->moveSpeed = param->moveSpeed;
    self->laserMoveSpeed = param->laserMoveSpeed;
    self->laserMissileStartDelay = param->laserMissileStartDelay;
    self->laserMissileStartInterval = param->laserMissileStartInterval;
    self->laserTargetSeekSpeed = param->laserTargetSeekSpeed;
    self->laserContinueTime = param->laserContinueTime;
    self->missileInterval = param->missileInterval;
    self->missileModeTime = param->missileModeTime;
    self->bodyAttackSpeed = param->bodyAttackSpeed;
    self->bodyAttackWaitTurn = param->bodyAttackWaitTurn;
    self->bodyAttackSpeedDown = param->bodyAttackSpeedDown;
    self->bodyAttackMaxTime = param->bodyAttackMaxTime;
    self->bodyAttackMoveTurn = param->bodyAttackMoveTurn;
    self->moveContinue = param->moveContinue;
    self->downReturnTime = param->downReturnTime;
    self->laserMissileCount = param->laserMissileCount;
    self->toHigherTime = param->toHigherTime;
    self->bodyAttackCount = param->bodyAttackCount;
    self->toLowerTime = param->toLowerTime;
    self->specialAttackTime = param->specialAttackTime;
}

/* The numbers behind the names of the effects are the way they follow the boss (0 not at all, 8 with a point of the model) and which
 * values they take over. */
void boss_Specter_initEffects(boss_Specter *self)
{
    boss_Effect_init(&self->chairEffect, self, "fx_sp2_chair1_m", 0, 0x80);
    boss_Attachment_start(&self->chairEffect);
    boss_Attachment_setStopsWithIt(&self->chairEffect, 1);
    boss_Effect_init(&self->laserCharge, self, "fx_sp2_laser5_m", 8, 8);
    boss_Attachment_setNode(&self->laserCharge, "mark_sp_fingerR");
    boss_Effect_init(&self->warp, self, "fx_sp2_warp1_m", 0, 0x10);
    boss_Effect_init(&self->ko, self, "fx_sp2_ko_m", 1, 1);
    for (s32 i = 0; i < 3; i++) {
        boss_Effect_init(&self->appearing[i], self, "fx_sp2_warp2_m", 0, 0x10);
        boss_Effect_init(&self->flying[i], self, "fx_sp2_warp3_m", 0, 0x10);
    }
    boss_Sound_init(&self->voiceKoreha, self, "spe_vo_koreha", 1);
    boss_Sound_init(&self->voiceUorya, self, "spe_vo_uorya", 1);
    boss_Sound_init(&self->voiceKiete, self, "spe_vo_kiete", 1);
    boss_Sound_init(&self->voiceHora, self, "spe_vo_hora", 1);
    boss_Sound_init(&self->voiceSorya, self, "spe_vo_sorya", 1);
    boss_Sound_init(&self->voiceKorede, self, "spe_vo_korede", 1);
    boss_Sound_init(&self->voiceHahaha, self, "spe_vo_hahaha", 1);
    boss_Sound_init(&self->voiceMiyabutta, self, "spe_vo_miyabutta", 1);
    boss_Sound_init(&self->voiceHazure, self, "spe_vo_hazure", 1);
    boss_Sound_init(&self->voiceItta, self, "spe_vo_itta", 1);
    boss_Sound_init(&self->voiceUwa, self, "spe_vo_uwa", 1);
    boss_Sound_init(&self->voiceKuso, self, "spe_vo_kuso", 1);
    boss_Sound_init(&self->voiceBokuno, self, "spe_vo_bokuno", 1);
    boss_Sound_init(&self->voiceKanpai, self, "spe_vo_kanpai", 1);
    boss_Sound_init(&self->voiceAkke, self, "spe_vo_akke", 1);
    boss_Sound_init(&self->voiceAhaha, self, "spe_vo_ahaha", 1);
    boss_Sound_init(&self->voiceYousha, self, "spe_vo_yousha", 1);
    boss_Sound_init(&self->flySound, self, "spe_flying_LP", 0);
    boss_Sound_init(&self->laserSound, self, "spe_laser_LP", 0);
    boss_Sound_init(&self->headFlySound, self, "spe_head_flying", 0);
    boss_Sound_init(&self->headLandSound, self, "spe_head_landing", 0);
    boss_Sound_init(&self->missileShotSound, self, "spe_missile_shot", 0);
    boss_Sound_init(&self->missileFlySound, self, "spe_missile_fly", 0);
    boss_Sound_init(&self->missileHitSound, self, "spe_a_missile_hit", 0);
    boss_Sound_init(&self->explosionSound, self, "spe_wide_attak", 0);
    boss_Sound_init(&self->bodyAttackSound, self, "spe_dush_attack", 0);
    boss_Sound_init(&self->splitSound, self, "spe_triple_start", 0);
    boss_Sound_init(&self->appearSound, self, "spe_triple_app", 0);
    boss_Sound_init(&self->tripleSound, self, "spe_triple_attack", 0);
    boss_Sound_init(&self->laserChargeSound, self, "ZAKO_buta_charge", 0);
    boss_Sound_init(&self->laserSuckSound, self, "COM3_Tamecyu", 0);
    boss_Sound_init(&self->fallSound, self, "COM2_Fall_B", 0);
    boss_Sound_init(&self->landingSound, self, "COM2_Landing_M", 0);
    boss_Sound_init(&self->dashSound, self, "st_saru_dars_force", 0);
    boss_Sound_init(&self->fireStartSound, self, "ZAKO_light_fire_start", 0);
    boss_Sound_init(&self->fireStopSound, self, "ZAKO_light_fire_stop", 0);
    boss_Sound_init(&self->dashSound, self, "st_saru_dars_force", 0);
    boss_Sound_init(&self->starsSound, self, "COM2_Saru_PiyoPiyo", 0);
    self->starsSound.atOwner = false;
    boss_Sound_init(&self->koSound, self, "ZAKO_mh_Explosion2", 0);
    self->voiceHahaha.atOwner = false;
    self->voiceItta.replaces = true;
    self->voiceUwa.replaces = true;
    self->voiceKuso.replaces = true;
    self->voiceBokuno.replaces = true;
    self->voiceKanpai.replaces = true;
    self->voiceAkke.replaces = true;
    boss_DizzyStars_init(&self->stars, self, "mark_sp_waist", rowMatrix((Vec)vector(0.0f, 5.0f, 0.0f, 0.0f)));
}

}

extern "C" {
/* matching device: the same functions with matrices that are copied row by row. */
PlaceMatrix getPlaceMatrix(void *skeleton, const char *point) asm("boss_getPointMatrix");
PlaceMatrix lookMatrix(u128 direction) asm("boss_makeLookMatrix");
void makeLookMatrix(PlaceMatrix *out, u128 direction) asm("boss_makeLookMatrix");
extern const u128 D_006C08B0;           /* "enemy" */
extern const u128 D_006C0EA0, D_006C0F80; /* "bash" */
extern const Octaword D_006C0870;       /* "ape_spe_00" */
}

/* A matrix whose empty constructor is called. */
struct MadeMatrix : WorldMatrix {
    MadeMatrix() { Matrix_construct(this); }
};

/* Assigned as four vectors. */
struct MatrixValue {
    u128 row[4];
    MatrixValue() { Matrix_construct(this); }
};
MatrixValue getMatrixValue(void *skeleton, const char *point) asm("boss_getPointMatrix");
static inline MatrixValue operator*(const MatrixValue &a, const RowMatrix &b)
{
    MatrixValue product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* The same number four times. */
static inline u128 sameNumbers(f32 number)
{
    Words both;
    /* matching device: pack the bits of the number as words. */
    asm("ppacw %0,%1,%1" : "=r"(both) : "r"(number));
    return (u128)__builtin_mips5900_ppacw(both, both);
}

static inline bool isSameKey(u128 a, u128 b)
{
    typedef short Halves __attribute__((vector_size(16)));
    /* matching device: the 64-bit half of the comparison is tested as a whole. */
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 low = full;
    s32 same;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(low));
    return same;
}

/* The rotation about Y in two given places. */
static inline void turnInPlace(PlaceMatrix &out, PlaceMatrix &m, f32 radians)
{
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = simd_Vector_make(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

/* The rotation about Y. */
static inline MatrixValue turnMatrix(f32 radians)
{
    MatrixValue m;
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(cosine, 0.0f, -sine, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(sine, 0.0f, cosine, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return MatrixValue(m);
}

/* The matrix that changes nothing. */
static inline WorldMatrix unitWorld()
{
    WorldMatrix m;
    Matrix_construct(&m);
    u128 w = (u128)m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    u128 y = (u128)m2c_ee_pcpyud((s128)w, 0);
    u128 x = (u128)m2c_ee_prot3w((s128)y);
    u128 z = (u128)m2c_ee_prot3w((s128)x);
    m.row[1].q = y;
    m.row[3].q = w;
    m.row[0].q = x;
    m.row[2].q = z;
    return WorldMatrix(m);
}

/* The matrix that changes nothing, as the rotation of a shape. */
static inline UnitRows unitRows()
{
    UnitRows m, copy;
    Matrix_construct(&m);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    m.w = (Words)last;
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    m.y = y;
    Words x = __builtin_mips5900_prot3w((Words)y);
    m.x = (Doublewords)x;
    Words z = __builtin_mips5900_prot3w(x);
    m.z = (Doublewords)z;
    copy.x = m.x;
    copy.y = m.y;
    copy.z = m.z;
    copy.w = m.w;
    return copy;
}

/* One number of a vector in memory, and a vector beside it. */
struct LaneOf { u128 *vector; s32 lane; };
struct LaneSample { LaneOf lane; u128 point; };
extern "C" void simd_VectorElement_construct(LaneOf *self, u128 *vector, s32 lane);    /* its constructor */
extern "C" void SegmentHit_destruct(LineHit *self);                           /* the destructor of LineHit */
LineHit findWall(u128 from, u128 to, Entity *finder, s32, s32) asm("LineHit_construct");

/* matching device: with an unused name, for its place on the stack. */
static inline boss_bossBase *findShield()
{
    Octaword unused, name;
    return (boss_bossBase *)entities_find(writeName(&name, "ShildSp"));
}

static inline void startShieldNamed(boss_Specter *)
{
    boss_bossBase *shield = findShield();
    if (shield)
        boss_bossBase_setState(shield, SHIELD_SHOWS, true);
    else
        new boss_ShildSp;
}

static inline void endShield()
{
    boss_bossBase *shield = findShield();
    if (shield)
        boss_bossBase_setState(shield, SHIELD_ENDS, true);
}

/* ---- The boss: what the rest of the game asks him ------------------------------------------------------------------------ */

/* The middle of his body: the shield stands there, and the net aims a little higher. */
bool boss_Specter::getMatrix(u128 point, Matrix *out)
{
    static const ShortName shieldPoint = {"shild"};
    static const ShortName targetPoint = {"target0"};

    if (equalHalf(point, (u128 &)shieldPoint) && model) {
        *(MatrixValue *)out = getMatrixValue(boss_Puppet_getModel(model), "mark_sp_waist");
        return true;
    }
    if (equalHalf(point, (u128 &)targetPoint) && model) {
        *(MatrixValue *)out = getMatrixValue(boss_Puppet_getModel(model), "mark_sp_waist") * rowMatrix((Vec)vectorMixed(0.0f, 2.0f, 0.0f, 0.0f));
        return true;
    }
    return false;
}

const char *boss_Specter::getStateName(s32 state)
{
    if (state < SPECTER_CAUGHT)
        return boss_Specter_stateNames[state];
    return 0;
}

inline boss_Specter::~boss_Specter() throw()
{
    delete chair;
}

void boss_Specter::onKill()
{
    boss_bossBase_releaseModels(this);
    delete chair;
    boss_Attachment_stop(&starsSound);
    boss_Attachment_stop(&chairEffect);
    boss_DizzyStars_show(&stars, 0);
    chair = 0;
}

/* The model flashes, but no more after he is beaten. */
void boss_Specter::onDamage(f32)
{
    if (bossState == SPECTER_FALL) {
        if (energy.energy / energy.full <= 0.0f)
            return;
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 1.0f, 1.0f);
        return;
    }
    boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 1.0f, 1.0f);
}

/* Runs the state, then turns him to the player and lets the chair follow him. */
void boss_Specter::doUpdate()
{
    boss_HitReaction_report(&reaction, this);
    boss_PlayerEnergy_watch(&playerEnergy, this);
    if (chair)
        boss_Puppet_update(chair);

    switch (bossState) {
    case SPECTER_FLY:
        boss_Specter_stateFly(this);
        break;
    case SPECTER_READY:
    default:
        break;
    case SPECTER_LASER:
        boss_Specter_stateLaser(this);
        break;
    case SPECTER_THROW:
        boss_Specter_stateThrow(this);
        break;
    case SPECTER_BODY_ATTACK:
        boss_Specter_stateBodyAttack(this);
        break;
    case SPECTER_SPLIT:
        boss_Specter_stateSplit(this);
        break;
    case SPECTER_DOUBLES:
        boss_Specter_stateDoubles(this);
        break;
    case SPECTER_BEATEN:
        energy.energy = -100.0f;
        boss_bossBase_setState(this, SPECTER_FALL, true);
        break;
    case SPECTER_FALL:
        boss_Specter_stateFall(this);
        break;
    case SPECTER_EXPLOSION:
        boss_Specter_stateExplosion(this);
        break;
    case SPECTER_DOWN_DAMAGE:
        boss_Specter_stateDownDamage(this);
        break;
    case SPECTER_RETURN:
        boss_Specter_stateReturn(this);
        break;
    case SPECTER_GO_HIGH:
        boss_Specter_stateGoHigh(this);
        break;
    case SPECTER_GO_LOW:
        boss_Specter_stateGoLow(this);
        break;
    case SPECTER_START:
        switch (activeStep()) {
        case 2:
            break;
        case 0: /* waits behind the capsule until boss_StartDemoSP2 begins his next state */
            (u128 &)origin = simd_Vector_make(0.0f, startHight, -100.0f, 0.0f);
            boss_bossBase_advance(this, BOSS_STEP);
            break;
        case 1:
            boss_bossBase_advance(this, BOSS_STEP);
            stepDelay = 0.5f;
            break;
        }
        break;
    case SPECTER_CAUGHT:
        boss_Specter_stateCaught(this);
        break;
    }

    if (model)
        boss_ColorFlash_update(&flash);
    u128 place;
    if (sitsInChair == true)
        place = (u128 &)origin;
    else
        place = chairMove.value;
    chairPlace = place;
    specialTime += frameTime;
    switch (turnMode) {
    case SPECTER_TURNS_NOT_THROW:
    default:
        break;
    case SPECTER_TURNS:
        (u128 &)direction = boss_rotateTowardAndStop((u128 &)direction, boss_getDirectionToPlayer((u128 &)origin), turnSpeed);
        break;
    case SPECTER_TURNS_AT_ONCE:
        /* matching device: a reference, so that the last call does not become a jump. */
        const u128 &towards = boss_getDirectionToPlayer((u128 &)origin);
        (u128 &)direction = towards;
        break;
    }
    boss_DizzyStars_update(&stars);
}

/* A hit makes him fall out of his chair, and his weapons end. If he lies there already: down damage, or the end of his energy. */
static inline __attribute__((always_inline)) void falter(boss_Specter *self)
{
    beginIfThere("Laser", LASER_ENDS);
    beginIfThere("ShildSp", SHIELD_ENDS);
    boss_Attachment_stop(&self->laserSound);
    boss_Attachment_stop(&self->flySound);
    if (self->bossState == SPECTER_FALL) {
        if (self->energy.energy / self->energy.full > 0.0f)
            boss_bossBase_setState(self, SPECTER_DOWN_DAMAGE, true);
        else
            boss_Puppet_play(self->model, "DamageEx2");
    } else if (self->bossState != SPECTER_EXPLOSION) {
        boss_bossBase_setState(self, SPECTER_FALL, true);
    }
}

void boss_Specter::onFlinch()
{
    falter(this);
}

void boss_Specter::onKnockDown()
{
    falter(this);
}

void boss_Specter::onPlayerHurt()
{
}

void boss_Specter::onPlayerBeaten()
{
    boss_Attachment_start(&voiceAkke);
}

void *boss_Specter::query(u128 part)
{
    if (isSameKey(part, (u128 &)monkeyPart))
        return boss_isMonkeyPartHidden() ? 0 : (boss_MonkeyPart *)this;
    return 0;
}

/* The chair is drawn where chairPlace is: for that moment the boss himself has this place. */
void boss_Specter::doPreDraw()
{
    boss_ColorFlash_apply(&flash);
    boss_ShapeList_enter(&shapes);
    if (model) {
        Puppet_setDirection(model, (u128 &)direction);
        model->scale = (u128 &)scale;
    }
    if (chair) {
        Puppet_setPosition(chair, &chairPlace);
        Puppet_setDirection(chair, (u128 &)direction);
        boss_Puppet *seat = chair;
        seat->scale = (u128 &)scale;
        u128 own = (u128 &)origin;
        (u128 &)origin = chairPlace;
        WorldMatrix place = getWorldMatrix();
        seat->matrix = place;
        (u128 &)origin = own;
        boss_Puppet_placeModel(chair);
    }
    if (chair)
        boss_Effect_setMatrix(&chairEffect, boss_getPointMatrix(boss_Puppet_getModel(chair), "mark_chair"));
    boss_ShapeList_enter(&shapes);
    if (model) {
        u128 waist = boss_getPointMatrix(boss_Puppet_getModel(model), "mark_sp_waist").row[3].q;
        boss_enterMonkey(waist, Octaword_fromText("ape_spe_00"));
    }
}

void boss_Specter::interact()
{
    boss_HitList_deliver(&hits);
}

void *boss_Specter::getProfile()
{
    Octaword name = D_006C0870;
    s32 table = configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName());
    return ExdbMonkeyProfile_findRow(table, name);
}

s32 boss_Specter::getMonkeyValue04()
{
    return 2;
}

f32 boss_Specter::getMonkeyValue08()
{
    return -1.0f;
}

f32 boss_Specter::getMonkeyValue0C()
{
    return -1.0f;
}

void boss_Specter::onMonkey14()
{
}

s32 boss_Specter::getMonkeyValue18()
{
    return 0;
}

/* The net has him. */
void boss_Specter::onMonkey1C()
{
    boss_bossBase_setState(this, SPECTER_CAUGHT, true);
}

void boss_Specter::onCaught()
{
    boss_DebugMenus_release(&debugMenus);
    Puppet_setContext(model, 13);
    boss_markMonkey(Octaword_fromText("ape_spe_00"));
}

void boss_Specter::followNet(u128, const WorldMatrix *net)
{
    (u128 &)origin = net->row[3].q;
}

static inline bool isReady(boss_bossBase *self) { return self->unknown_7B && self->cooldown <= 0.0f; }

/* Takes the power of a hit from his energy. All hits of one frame are measured from the same energy, so that only the strongest
 * counts; false if a stronger one was there before. */
static inline bool takeEnergy(boss_Specter *self, f32 power)
{
    f32 left = self->energy.before - power;
    if (self->energy.energy < left)
        return false;
    self->energy.energy = left;
    return true;
}

static inline bool shows(boss_bossBase *shield) { return shield && shield->bossState == SHIELD_SHOWS; }

/* Where the object is and where it looks; 0 if there is none. */
static inline u128 placeOf(boss_bossBase *object)
{
    if (!object) return simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    return (u128 &)object->origin;
}
static inline u128 directionOf(boss_bossBase *object)
{
    if (!object) return simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    return (u128 &)object->direction;
}

/* matching device: a hit as five whole vectors, for the order of the copy. */
struct HitBits {
    s128 row[5];
};

/*
 * Behind his shield nothing hurts him, and a shot of the slingshot flies back. The bullets of his own doubles do not count, nor hits
 * from enemies. Out of his chair only his body can be hit (the shapes of the chair have numbers from 100). While he is split, only
 * the real double passes its hits on to here, without a shape (-1): then he appears again and the doubles vanish.
 * Returns 0 for no effect, 1 if it counts, 2 for a hit without damage, 3 if a shot is thrown back.
 */
s32 boss_Specter::onHit(Entity *source, s32 shape, const Hit *hit)
{
    char text[32];
    Octaword name;
    if (!boss_isPlayerAlive())
        return 0;
    if (!isAlive(this))
        return 0;

    if (shows((boss_bossBase *)entities_find(writeName(&name, "ShildSp"))))
        return isSlingshot(source) ? 3 : 0;
    writeName(&name, "space3Way");
    if (hasName(source, name))
        return 0;
    if (m2c_ee_eq128(hit->kind, D_006C08B0))
        return 2;
    if (!sitsInChair && shape >= 100)
        return 0;
    if (!isReady(this))
        return 0;
#ifndef VERSION_SCPS_15096
    if (bossState == SPECTER_DOUBLES && shape != -1)
        return 0;
#endif

    boss_HitHistory *history = &lastHits;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    s32 next = lastHits.next;
    s32 slot = history->next;
    lastHits.next = next == 7 ? 0 : next + 1;
    (HitBits &)history->hit[slot] = (const HitBits &)*hit;
    DamageReceiver_getReaction(resistances, hit);
    f32 power = hit->power;
    boss_HitReaction_hit(&reaction, power);
    if (!takeEnergy(this, power))
        return 1;
    if (bossState == SPECTER_DOUBLES) {
        u128 *place = &(u128 &)origin;
        s32 real = boss_FakeSpecter_findReal();
        sprintf(text, "FakeSpecter%d", real);
        *place = placeOf((boss_bossBase *)entities_find(writeName(&name, text)));
        u128 *look = &(u128 &)direction;
        sprintf(text, "FakeSpecter%d", real);
        *look = directionOf((boss_bossBase *)entities_find(writeName(&name, text)));

        Puppet_show(model, 1);
        Puppet_show(chair, 1);
        play(this, "WAIT");
        for (s32 i = 0; i < 3; ++i) {
            boss_FakeSpecter *twin = boss_FakeSpecter_find(i);
            if (twin)
                boss_FakeSpecter_vanish(twin);
        }
        boss_Attachment_start(&chairEffect);
        reaction.knockDown = false;
        reaction.flinch = true;
        cooldown = 1.0f;
    }
    return 1;
}

/* ---- The states of the boss ---------------------------------------------------------------------------------------------- */

inline boss_MissileLauncher::boss_MissileLauncher(u128 position, s32 missiles, f32 delay, f32 secondsBetween, boss_Specter *owner,
                                                  u128 nowhere)
    : boss_bossBase(nameOf(Octaword_fromText("MissileLauncher")), nowhere, ENTITY_BOSS)
{
    time = delay;
    (u128 &)origin = position;
    count = missiles;
    interval = secondsBetween;
    boss = owner;
}

/* A vector that is a static variable of a function; the function sets a flag when it is made. */
struct StaticVector { u128 q; };

extern "C" {
extern s8 boss_Specter_velocityMade, boss_Specter_dashDirectionMade, boss_Specter_bodyAttackDirectionMade;
extern StaticVector boss_Specter_velocity;      /* units per second: what is left of the flight before, less in each frame */
extern StaticVector boss_Specter_dashDirection; /* of the present flight */
extern IndexedVector boss_Specter_bodyAttackDirection;
extern f32 boss_Specter_dashSeconds, boss_Specter_dashCount, boss_Specter_unusedDashSeconds, boss_Specter_dashSpeed;
extern s32 boss_Specter_bodyAttackNumber;
extern boss_ThrowObjectSpecter *boss_Specter_thrownObject;

static inline Vec addTo(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

/* The rotation about Y. matching device: made in one place and copied to the other one. */
static inline void makeRotationY(PlaceMatrix &out, f32 radians)
{
    PlaceMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vector(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

/* Normalized. matching device: the result takes the register of the length. */
static inline Vec directionTo(Vec v)
{
    Vec square = __builtin_mips5900_vmul(15, v, v, v);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    square = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, square, 1)), square);
    return square;
}

static inline bool isBehindPlayer(IndexedVector &place)
{
    f32 z = place[2];
    IndexedVector player;
    player.q = boss_getPlayerPosition();
    return z > player[2];
}

/*
 * Flies about: moveContinue flights, each 0.5 to 2 seconds long and in one of eight directions, most often diagonally forward or to a
 * side, seldom back. Each flight gets faster up to 120 units per second, and what is left of the speed of the one before is added. From more than 100 units away from the middle he turns back to it, and he keeps away from the
 * edge behind the player. At the beginning a launcher begins to fire missiles.
 */
void boss_Specter_stateFly(boss_Specter *self)
{
    const s32 chances[8] = { 20, 40, 30, 10, 5, 10, 30, 40 };
    /* the two static vectors are made */
    s8 &velocityMade = boss_Specter_velocityMade;
    if (!velocityMade)
        velocityMade = 1;
    if (!boss_Specter_dashDirectionMade)
        boss_Specter_dashDirectionMade = 1;
    switch (self->activeStep()) {
    case 0:
        boss_Specter_dashCount = 0.0f;
        nextStep(self);
        setReaction(self, 1);
        boss_Specter_velocity.q = zeroVector();
        boss_Attachment_start(&self->flySound);
        {
            /* matching device: the place of an unused name. */
            Octaword unused;
            s32 missiles = boss_pickModeByName("MISSILE") + 1;
            new boss_MissileLauncher((u128 &)self->origin, missiles, 0.0f, self->missileInterval, self,
                                     simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f));
        }
        /* fall through */
    case 1: { /* the next flight */
        self->turnMode = SPECTER_TURNS;
        s32 eighth = boss_pickWeighted(chances, 8);
        boss_Specter_unusedDashSeconds = boss_Specter_dashSeconds = ((f32)Random_int(gameRandom, 0, 4) + 1.0f) * 0.5f;
        StaticVector &way = boss_Specter_dashDirection;
        PlaceMatrix both;
        PlaceMatrix turn;
        makeRotationY(turn, (f32)eighth * 0.7853981853f);
        {
            PlaceMatrix look;
            makeLookMatrix(&look, bits(normalize((Vec)withHeight((u128 &)self->direction, 0.0f))));
            Matrix_construct(&both);
            Matrix_multiply(&both, &turn, &look);
        }
        IndexedVector &place = (IndexedVector &)self->origin;
        Vec ahead = (Vec)transform(both, vector(0.0f, 0.0f, 1.0f, 1.0f));
        boss_Specter_dashSpeed = 120.0f;
        way.q = bits(ahead);
        Vec level = (Vec)withHeight(place.q, 0.0f);
        if (length((u128)level) > 100.0f) {
            Vec inward = __builtin_mips5900_vsub(15, vuUnitW, vuUnitW, vuUnitW);
            inward = __builtin_mips5900_vsub(15, inward, level, inward);
            Vec back = __builtin_mips5900_vmul(15, inward, inward, inward);
            back = __builtin_mips5900_vaddbc(11, back, back, 2, back);
            back = __builtin_mips5900_vaddbc(15, back, back, 4, back);
            f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, back, 1));
            back = __builtin_mips5900_vmulf(15, inward, inverse, back);
            way.q = bits(normalize(addTo(ahead, back)));
        }
        if (place[2] > 50.0f)
            boss_Specter_dashDirection.q = bits(normalize(addTo((Vec)boss_Specter_dashDirection.q, (Vec)vector(0.0f, 0.0f, -1.0f, 0.0f))));
        if (isBehindPlayer(place))
            boss_Specter_dashDirection.q = bits(normalize(addTo((Vec)boss_Specter_dashDirection.q, (Vec)vector(0.0f, 0.0f, -1.0f, 0.0f))));
        nextStep(self);
    }
        /* fall through */
    case 2: {
        f32 part = stepTime(self) / boss_Specter_dashSeconds;
        f32 speed = boss_Specter_dashSpeed;
        Vec way = addTo(times(times((Vec)boss_Specter_dashDirection.q, speed), part), (Vec)boss_Specter_velocity.q);
        u128 place = bits(addTo((Vec)(u128 &)self->origin, times(way, self->frameTime)));
        (u128 &)self->origin = place;
        boss_bossBase *launcher = find("MissileLauncher");
        if (launcher)
            (u128 &)launcher->origin = place;
        boss_Specter_velocity.q = bits(times((Vec)boss_Specter_velocity.q, 0.9f));
        if (stepTime(self) > boss_Specter_dashSeconds) {
            speed = boss_Specter_dashSpeed;
            boss_Specter_velocity.q = bits(addTo(times((Vec)boss_Specter_dashDirection.q, speed), (Vec)boss_Specter_velocity.q));
            boss_Specter_dashCount += 1.0f;
            if (boss_Specter_dashCount < (f32)self->moveContinue) {
                boss_bossBase_setStep(self, 1);
            } else {
                boss_Attachment_stop(&self->flySound);
                boss_bossBase_setState(self, boss_Specter_chooseNextState(self), true);
            }
        }
        break;
    }
    }
}

/* Whether two vectors are the same in all bits. */
static inline s32 isSamePlace(u128 a, u128 b)
{
    typedef short Halves __attribute__((vector_size(16)));
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    u128 packed = (u128)__builtin_mips5900_ppach((Halves)(__int128_t)0, (Halves)mask);
    s64 differs;
    /* matching device: invert the packed mask with the 64-bit NOR. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(packed));
    /* matching device: read the 64-bit flag through its low word in t7, so the zero test stays a value. */
    register s64 wide asm("t7") = differs == 0;
    register s32 flag asm("t7");
    return flag;
}

static inline void startShield(boss_Specter *self)
{
    boss_bossBase *shield = find("ShildSp");
    if (shield)
        boss_bossBase_setState(shield, SHIELD_SHOWS, true);
    else
        new boss_ShildSp;
}

/*
 * Flies to his place at the edge (Z = -180), puts up the shield, and after a cut to another camera his beam comes out of the finger and
 * follows the player for laserContinueTime seconds, while missiles fall. Before the beam all floors come up and start a new pattern.
 */
void boss_Specter_stateLaser(boss_Specter *self)
{
    WorldMatrix finger;
    Matrix_construct(&finger);
    switch (self->activeStep()) {
    case 0: {
        setReaction(self, 0);
        self->turnMode = SPECTER_TURNS;
        f32 speed = self->laserMoveSpeed;
        self->move.time = 0.0f;
        self->move.value = (u128 &)self->origin;
        u128 goal = vector(0.0f, self->startHight, -180.0f, 0.0f);
        self->move.target = goal;
        u128 way = subtract(self->move.value, goal);
        f32 seconds = __builtin_sqrtf(Vector_dot(way, way)) / speed;
        self->move.time = seconds;
        self->move.speed = times(subtract(goal, self->move.value), 1.0f / seconds);
        nextStep(self);
        /* matching device: the unused name takes the place that the later steps share; the key has a type of its own, so its place is
         * not used again. */
        Octaword unused;
        struct Key { s128 part[2]; } key;
        writeName((Octaword *)&key, "ShildSp");
        boss_bossBase *shield = (boss_bossBase *)entities_find((Octaword &)key);
        if (shield)
            boss_bossBase_setState(shield, SHIELD_SHOWS, true);
        else
            new boss_ShildSp;
        break;
    }
    case 1: /* flies there */
        (u128 &)self->origin = self->move.value;
        if (isSamePlace((u128 &)self->origin, vector(0.0f, self->startHight, -180.0f, 0.0f))) {
            nextStep(self);
            boss_Attachment_stop(&self->flySound);
            boss_Attachment_start(&self->laserChargeSound);
            boss_Attachment_start(&self->laserSuckSound);
        }
        break;
    case 2: { /* raises his finger, seen from another camera */
        play(self, "Laser0");
        boss_Attachment_startAfter(&self->voiceKoreha, 0.1f);
        nextStep(self);
        self->stepDelay = 1.9f;
        boss_Attachment_start(&self->laserCharge);
        ((PlayerPart *)getPlayer()->query((u128 &)playerPart))->place(1, 0);
        stageCommand_beginModelEvent(&self->event);
        boss_holdPlayer();
        self->camera = new boss_Util_MotionCamera("cam_sp2_laser1_m", "cam_sp2_laser1");
        boss_Util_MotionCamera_setUsesZoom(self->camera, 1);
        RowMatrix place = rowMatrix(self->origin);
        boss_Util_MotionCamera_setPlace(self->camera, (WorldMatrix *)&place);
        boss_switchCamera("CtrlCam", 0.0f);
        break;
    }
    case 3: {
        boss_DemoEvent_end(&self->event);
        boss_releasePlayer();
        boss_bossBase *floor = findByName("LiftField");
        if (floor)
            boss_bossBase_setState(floor, LIFT_RESTART, true);
        boss_switchCamera("BattleCamera", 0.5f);
        boss_Util_MotionCamera_remove(self->camera);
        nextStep(self);
        self->stepDelay = 0.1f;
        break;
    }
    case 4: {
        boss_Attachment_stop(&self->laserChargeSound);
        boss_Attachment_stop(&self->laserSuckSound);
        boss_Attachment_stop(&self->laserCharge);
        new boss_MissileLauncher(add((u128 &)self->origin, vector(0.0f, 20.0f, 0.0f, 0.0f)), self->laserMissileCount,
                                 self->laserMissileStartDelay, self->laserMissileStartInterval, self,
                                 simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f));
        self->laser = new boss_LaserSpecter(self);
        boss_Attachment_start(&self->laserSound);
        nextStep(self);
        self->laserTarget = boss_getPlayerPosition();
        break;
    }
    case 5: { /* the beam follows the player */
        finger = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_sp_fingerR");
        self->laser->start = (u128 &)self->laser->origin = finger.row[3].q;
        u128 player = boss_getPlayerPosition();
        self->laserTarget = add(self->laserTarget,
                                times(times(subtract(player, self->laserTarget), self->laserTargetSeekSpeed), self->frameTime));
        (u128 &)self->laser->direction =
            bits(normalize((Vec)subtract(add(self->laserTarget, vector(0.0f, 5.0f, 0.0f, 0.0f)), finger.row[3].q)));
        if (stepTime(self) >= self->laserContinueTime)
            nextStep(self);
        break;
    }
    case 6: {
        play(self, "Laser2");
        boss_Attachment_stop(&self->laserSound);
        if (boss_bossBase *helper = findByName("Laser"))
            boss_bossBase_setState(helper, LASER_ENDS, true);
        nextStep(self);
        awaitAnyMotion(self);
        if (boss_bossBase *helper = findByName("ShildSp"))
            boss_bossBase_setState(helper, SHIELD_ENDS, true);
        setReaction(self, 1);
        break;
    }
    case 7:
        boss_bossBase_setState(self, boss_Specter_chooseNextState(self), true);
        break;
    }
}

static inline void holdPlayer(bool holds)
{
    ((PlayerPart *)getPlayer()->query((u128 &)playerPart))->place(holds, 0);
}

/* Every specialAttackTime seconds: flies behind the arena, and after a cut-in the big head falls on it (boss_ThrowObjectSpecter). He
 * waits until the head has gone. */
void boss_Specter_stateThrow(boss_Specter *self)
{
    switch (self->activeStep()) {
    case 0:
        setReaction(self, 1);
        self->move.time = 0;
        self->move.value = (u128 &)self->origin;
        self->move.target = m2c_ee_vec4_bits(0.0f, self->startHight, -100.0f, 0.0f);
        self->move.speed = times(subtract(self->move.target, self->move.value), 1.0f);
        self->turnMode = SPECTER_TURNS;
        boss_Specter_thrownObject = 0;
        self->move.time = 1.0f;
        nextStep(self);
        startShield(self);
        break;
    case 1:
        (u128 &)self->origin = self->move.value;
        if (stepTime(self) >= 1.5f)
            beginIfThere("LiftField", LIFT_ALL_UP);
        if (stepTime(self) >= 2.0f) {
            Entity *player = getPlayer();
            u128 part = (u128 &)playerPart;
            ((PlayerPart *)player->query(part))->place(1, 0);
            ((PlayerPart *)getPlayer()->query(part))->place(0, 0);
            boss_Cutin_create("UI_spt_cutin1_m", 1, 0.05f);
            boss_Attachment_start(&self->voiceYousha);
            nextStep(self);
            self->stepDelay = 0.1f;
        }
        break;
    case 2:
        holdPlayer(true);
        boss_switchCamera("DemoFixCamera", 0.0f);
        boss_DemoEvent_reset(&self->event);
        stageCommand_beginModelEvent(&self->event);
        self->turnMode = SPECTER_TURNS_NOT_THROW;
        (u128 &)self->origin = m2c_ee_vec4_bits(0.0f, self->startHight, -100.0f, 0.0f);
        (u128 &)self->direction = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
        play(self, "Golinage");
        awaitAnyMotion(self);
        boss_Specter_thrownObject = new boss_ThrowObjectSpecter;
        nextStep(self);
        self->stepDelay = 2.0f;
        setReaction(self, 0);
        break;
    case 3: {
        IndexedVector player;
        player.q = boss_getPlayerPosition();
        if (player[0] > 0.0f)
            boss_switchCamera("AttackFixCamera", 0.0f);
        else
            boss_switchCamera("AttackFixCamera2", 0.0f);
        boss_DemoEvent_end(&self->event);
        boss_releasePlayer();
        beginIfThere("LiftField", LIFT_RESTART);
        nextStep(self);
        break;
    }
    case 4:
        if (boss_Specter_thrownObject->isDone == true) {
            nextStep(self);
            boss_switchCamera("BattleCamera", 0.6f);
        }
        break;
    case 5:
        beginIfThere("ShildSp", SHIELD_ENDS);
        setReaction(self, 1);
        self->cooldown = 0.5f;
        boss_bossBase_setState(self, SPECTER_FLY, true);
        self->specialTime = 0.0f;
        break;
    }
}

static inline u128 upwards(f32 y)
{
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    return (u128)m2c_ee_ppacw(zw, xy);
}

static inline f32 heightOf(u128 v) { return firstOf((Vec)(u128)__builtin_mips5900_prot3w((Words)v)); }
static inline bool isLess(f32 a, f32 b) { return a < b; }

/* matching device: boss_HitList_addCapsule with such a hit. */
void addHitLine(boss_HitList *self, u128 from, u128 to, Entity *source, f32 radius, boss_HitValues hit) asm("boss_HitList_addCapsule");

/*
 * Only down at lowHight: flies at the player with bodyAttackSpeed, bodyAttackCount times. One flight ends when he has passed the
 * player, before a wall or after bodyAttackMaxTime seconds; he slides on and turns. What is 10 units before him gets a hit with a power
 * of 20. If the player is below the floor (Y under -5) the attack ends early.
 */
void boss_Specter_stateBodyAttack(boss_Specter *self)
{
    f32 fullSpeed = self->bodyAttackSpeed;
    if (!boss_Specter_bodyAttackDirectionMade)
        boss_Specter_bodyAttackDirectionMade = 1;
    switch (self->activeStep()) {
    case 0: {
        self->turnMode = SPECTER_TURNS_NOT;
        self->fallSpeed = upwards(0.0f);
        play(self, "BodyAttack");
        boss_Attachment_start(&self->voiceHora);
        self->bodySpeed = fullSpeed;
        boss_Specter_bodyAttackNumber = 0;
        startShieldNamed(self);
        boss_Attachment_start(&self->dashSound);
        nextStep(self);
        break;
    }
    case 1: /* turns to the player */
        (u128 &)self->direction = boss_rotateToward((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), self->bodyAttackWaitTurn);
        if (boss_Puppet_hasPlayed(self->model, 0)) {
            nextStep(self);
            boss_Attachment_start(&self->voiceSorya);
            boss_Attachment_start(&self->bodyAttackSound);
        }
        break;
    case 2: { /* flies */
        placeIn(self).q = bits(add((Vec)placeIn(self).q, times(times((Vec)(u128 &)self->direction, self->bodySpeed), self->frameTime)));
        bool low = isLess(placeIn(self)[1], self->lowHight);
        if (low) {
            placeIn(self)[1] = placeIn(self)[1] + (self->lowHight - placeIn(self)[1]) * self->frameTime;
            (u128 &)self->direction =
                bits(normalize((Vec)withHeight((u128 &)self->direction, heightOf((u128 &)self->direction) * 0.5f)));
        }
        if (boss_getCosine((u128 &)self->direction, boss_getDirectionToPlayer(placeIn(self).q)) < 0.2f)
            nextStep(self);
        Vec start = add((Vec)placeIn(self).q, (Vec)upwards(5.0f));
        LineHit wall;
        LineHit_construct(&wall, (u128)start, bits(add(start, times((Vec)(u128 &)self->direction, 30.0f))), self, 0, 0);
        if (wall.found)
            nextStep(self);
        if (stepTime(self) >= self->bodyAttackMaxTime)
            nextStep(self);
        Vec level = (Vec)boss_getDirectionToPlayer(placeIn(self).q);
        Vec now = (Vec)(u128 &)self->direction;
        Vec turned = add(times(times(subtract(level, now), self->bodyAttackMoveTurn), self->frameTime), now);
        (u128 &)self->direction = (u128)turned;
        (u128 &)self->direction = bits(normalize(turned));
        Vec goal = add((Vec)boss_getPlayerPosition(), (Vec)upwards(15.0f));
        Vec wanted = directionTo(subtract(goal, (Vec)placeIn(self).q));
        Vec last = (Vec)(u128 &)self->direction;
        (u128 &)self->direction = bits(add(times(times(subtract(wanted, last), self->bodyAttackMoveTurn), self->frameTime), last));
        boss_Specter_bodyAttackDirection.q = (u128 &)self->direction;
        boss_HitValues hit;
#ifdef VERSION_SCPS_15096
        hit.direction = 0;
#else
        /* matching device: read the direction once through an integer register. */
        register s128 heading asm("t7") = (s128 &)self->direction;
        hit.direction = heading;
#endif
        s128 none = 0;
        hit.position = none;
        hit.power = 20.0f;
        hit.kind = none;
        hit.serial = nextSerial();
        /* matching device: keep the start point in vf3 and the sum in vf2. */
        register Vec from asm("vf3");
        register Vec v asm("vf2");
#ifdef VERSION_SCPS_15096
        Vec h = (Vec)(u128 &)self->direction;
        /* matching device: load the start point after the direction and keep vf2 for the sum. */
        asm("lqc2 %0,%2" : "=j"(from), "=j"(v) : "m"(placeIn(self).q), "j"(h));
        /* matching device: scale into vf2 so vf1 is free for the upward offset. */
        asm("vmulx.xyzw %0,%1,%2x" : "+j"(v) : "j"(h), "j"(10.0f));
#else
        /* matching device: load the start point only after the direction has been read. */
        asm("lqc2 %0,%1" : "=j"(from) : "m"(placeIn(self).q), "r"(heading));
        Vec h;
        /* matching device: reserve the register of the sum from here onwards. */
        asm("qmtc2 %2,%0" : "=j"(h), "=j"(v) : "r"(heading));
        /* matching device: scale after the direction has been stored in the hit. */
        asm("vmulx.xyzw %0,%1,%2x" : "+j"(v) : "j"(h), "j"(10.0f), "m"(hit.direction));
#endif
        v = __builtin_mips5900_vadd(15, from, v, v);
        Vec up = (Vec)upwards(10.0f);
        /* matching device: copy the sum before the upward offset is added. */
        asm("" : "=j"(from) : "0"(v));
        asm("vadd.xyzw %0,%0,%1" : "+j"(v) : "j"(up));
        addHitLine(&self->hits, (u128)from, (u128)v, self, 10.0f, hit);
        break;
    }
    case 3: /* slides on and becomes slower */
        (u128 &)self->origin = bits(add((Vec)(u128 &)self->origin,
                                        times(times((Vec)boss_Specter_bodyAttackDirection.q, self->bodySpeed), self->frameTime)));
        self->bodySpeed -= fullSpeed * self->bodyAttackSpeedDown * self->frameTime;
        (u128 &)self->direction = boss_rotateToward((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), self->bodyAttackWaitTurn);
        if (self->bodySpeed <= 0.0f) {
            self->bodySpeed = fullSpeed;
            nextStep(self);
        }
        break;
    case 4: {
        if (++boss_Specter_bodyAttackNumber < self->bodyAttackCount) {
            play(self, "BodyAttack");
            boss_bossBase_setStep(self, 1);
        } else {
            endShield();
            play(self, "WAIT");
            boss_bossBase_setState(self, SPECTER_GO_HIGH, true);
            self->stepDelay = boss_Specter_bodyAttackPause;
            self->move.value = (u128 &)self->origin;
            self->move.time = 0.0f;
            (u128 &)self->direction = bits(normalize((Vec)withHeight((u128 &)self->direction, 0.0f)));
            boss_Attachment_startAfter(&self->voiceHahaha, 0.2f);
            self->turnMode = SPECTER_TURNS;
        }
        IndexedVector player;
        player.q = boss_getPlayerPosition();
        if (player[1] < -5.0f) {
            endShield();
            play(self, "WAIT");
            (u128 &)self->direction = bits(normalize((Vec)withHeight((u128 &)self->direction, 0.0f)));
            boss_bossBase_setState(self, SPECTER_GO_HIGH, true);
            boss_Attachment_startAfter(&self->voiceHahaha, 0.2f);
            self->stepDelay = boss_Specter_bodyAttackPause;
            self->move.value = (u128 &)self->origin;
            self->move.time = 0.0f;
            self->turnMode = SPECTER_TURNS;
        }
        break;
    }
    case 5:
        boss_bossBase_setState(self, boss_Specter_chooseNextState(self), true);
        break;
    }
}

/* The places where the doubles stand: a circle with a radius of 60 units around the player, 10 units high. */
static inline Vec onCircle(boss_Specter *self, const PlaceMatrix &turn)
{
    Vec way = (Vec)multiplyMatrixVector((const WorldMatrix *)&turn, self->radius);
    return __builtin_mips5900_vmulf(15, way, 2.0f, way);
}

/* matching device: what the steps of stateSplit have on the stack, in this order. */
struct SplitPlaces {
    union { Octaword key; char text[32]; };
    Octaword name;
    PlaceMatrix matrix, scratch;
};

/* getWorldMatrix. matching device: with the place for the result given by hand. */
static inline void writeWorldMatrix(PlaceMatrix *out, boss_bossBase *self)
{
    typedef void (*Method)(PlaceMatrix *, boss_bossBase *);
    (*(Method **)self)[0x2C / 4](out, self);
}

/* Only down at lowHight: disappears in a flash, three lights fly to places around the player, and a boss_FakeSpecter appears at each of
 * them. The first one is the real one. All floors come up for it. */
void boss_Specter_stateSplit(boss_Specter *self)
{
    SplitPlaces places;
    switch (self->activeStep()) {
    case 0:
        if (boss_bossBase *floor = (boss_bossBase *)entities_find(writeName(&places.name, "LiftField")))
            boss_bossBase_setState(floor, LIFT_ALL_UP, true);
        nextStep(self);
        self->stepDelay = 0.1f;
        break;
    case 1: {
        ((PlayerPart *)getPlayer()->query((u128 &)playerPart))->place(1, 0);
        stageCommand_beginModelEvent(&self->event);
        boss_holdPlayer();
        self->camera = new boss_Util_MotionCamera("cam_sp2_warp1_m", "cam_sp2_warp1");
        writeWorldMatrix(&places.matrix, self);
        boss_Util_MotionCamera_setPlace(self->camera, (WorldMatrix *)&places.matrix);
        boss_switchCamera("CtrlCam", 0.0f);
        play(self, "Warp");
        boss_Attachment_startAfter(&self->warp, 1.0f);
        Vec up = (Vec)vector(0.0f, 20.0f, 0.0f, 0.0f);
        boss_Effect_setPosition(&self->warp, (u128)__builtin_mips5900_vadd(15, (Vec)(u128 &)self->origin, up, up));
        nextStep(self);
        self->stepDelay = 1.5f;
        boss_Attachment_start(&self->voiceKorede);
        self->unknown_7B = false;
        break;
    }
    case 2:
        self->unknown_2120.time = 0.5f;
        self->unknown_2120.target = 0.0f;
        self->unknown_2120.speed = -self->unknown_2120.value / self->unknown_2120.time;
        nextStep(self);
        self->stepDelay = 0.5f;
        break;
    case 3: { /* the lights fly in half a second */
        boss_switchCamera("triAttack", 0.5f);
        nextStep(self);
        boss_Util_MotionCamera_remove(self->camera);
        boss_DemoEvent_end(&self->event);
        boss_releasePlayer();
        if (boss_bossBase *floor = (boss_bossBase *)entities_find(writeName(&places.key, "LiftField")))
            boss_bossBase_setState(floor, LIFT_RESTART, true);
        self->center = boss_getPlayerPosition();
        self->angle = Random_float(gameRandom, 0.0f, 100.0f);
        for (s32 i = 0; i < 3; ++i) {
            u128 *start = &self->doubles[i].value;
            *start = (u128 &)self->origin;
            self->doubles[i].time = 0.0f;
            turnInPlace(places.matrix, places.scratch, i * 2.09439492f + self->angle * 0.2f);
            Vec offset = onCircle(self, places.matrix);
            Vec place = __builtin_mips5900_vadd(15, (Vec)self->center, offset, offset);
            (Vec &)self->doubles[i].target = (Vec)Vector_withHeight((u128)place, 10.0f);
            self->doubles[i].time = 0.5f;
            Vec rest = __builtin_mips5900_vsub(15, (Vec &)self->doubles[i].target, (Vec &)self->doubles[i].value, place);
            (Vec &)self->doubles[i].speed = __builtin_mips5900_vmulf(15, rest, 2.0f, rest);
            boss_Attachment_start(&self->flying[i]);
        }
        Puppet_show(self->model, 0);
        Puppet_show(self->chair, 0);
        boss_Attachment_stop(&self->chairEffect);
        boss_Attachment_start(&self->splitSound);
        break;
    }
    case 4: {
        s32 i;
        for (i = 0; i < 3; ++i) {
            boss_VectorSlide *way = &self->doubles[i];
            boss_Effect_setPosition(&self->flying[i], way->value);
        }
        if (stepTime(self) > 0.5f) {
            for (i = 0; i < 3; ++i) {
                boss_Attachment_start(&self->appearing[i]);
                boss_VectorSlide *way = &self->doubles[i];
                boss_Effect_setPosition(&self->appearing[i], way->value);
                boss_Attachment_stop(&self->flying[i]);
            }
            nextStep(self);
            self->stepDelay = 0.3f;
        }
        break;
    }
    case 5:
        (u128 &)self->origin = self->doubles[0].value;
        for (s32 i = 0; i < 3; ++i) {
            new boss_FakeSpecter(i, i == 0);
            boss_VectorSlide *way = &self->doubles[i];
            u128 place = way->value;
            sprintf(places.text, "FakeSpecter%d", i);
            if (boss_bossBase *twin = (boss_bossBase *)entities_find(writeName(&places.name, places.text)))
                (u128 &)twin->origin = place;
        }
        boss_Attachment_start(&self->appearSound);
        boss_bossBase_setState(self, SPECTER_DOUBLES, true);
#ifndef VERSION_SCPS_15096
        play(self, "WAIT");
#endif
        break;
    }
}

/* matching device: the name and the text have one type, so that both can use either place on the stack. */
struct Characters { char text[32]; };

static inline boss_FakeSpecter *findDouble(s32 number)
{
    Characters name, text;
    sprintf(text.text, "FakeSpecter%d", number);
    writeName((Octaword *)&name, text.text);
    return (boss_FakeSpecter *)entities_find((Octaword &)name);
}

/* Lets it shoot, volleys times. */
static inline void startDouble(s32 number, f32 delay, s32 volleys)
{
    boss_FakeSpecter *twin = findDouble(number);
    if (twin) {
        boss_bossBase_setState(twin, FAKE_ATTACKS, true);
        twin->volleys = volleys;
        twin->stepDelay = delay;
    }
}

static inline MadeMatrix &setRotationY(MadeMatrix &m, f32 radians)
{
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = simd_Vector_make(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return m;
}

static inline MadeMatrix turnAboutY(f32 radians)
{
    MadeMatrix m;
    return setRotationY(m, radians);
}

static inline u128 placeOfDouble(s32 number)
{
    boss_FakeSpecter *twin = findDouble(number);
    return !twin ? simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f) : (u128 &)twin->origin;
}
static inline u128 directionOfDouble(s32 number)
{
    boss_FakeSpecter *twin = findDouble(number);
    return !twin ? simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f) : (u128 &)twin->direction;
}

/*
 * The three doubles go slowly around the place where the player was and shoot. With at least 66 % of his energy they shoot once and at
 * the same time, with at least 33 % once and one after the other (half a second), below that three times. When all have shot, he comes
 * back at the place of the real one. A hit on it ends the state in onHit.
 */
void boss_Specter_stateDoubles(boss_Specter *self)
{
    switch (self->activeStep()) {
    case 0: {
        f32 share = self->energy.before / self->energy.full;
        if (share >= 0.66f) {
            startDouble(0, 0.0f, 1);
            startDouble(1, 0.0f, 1);
            startDouble(2, 0.0f, 1);
        } else if (share >= 0.33f) {
            startDouble(0, 0.0f, 1);
            startDouble(1, 0.5f, 1);
            startDouble(2, 1.0f, 1);
        } else {
            startDouble(0, 0.0f, 3);
            startDouble(1, 0.0f, 3);
            startDouble(2, 0.0f, 3);
        }
        nextStep(self);
        self->stepDelay = 0.02f;
        break;
    }
    case 1:
        self->unknown_7B = true;
        break;
    }

    self->angle += game_pictureTime;
    (u128 &)self->origin = vector(0.0f, 10000.0f, 0.0f, 0.0f); /* out of sight */
    for (s32 i = 0; i < 3; i++) {
        MadeMatrix turn = turnAboutY(i * 2.0943949f + self->angle * 0.2f);
        Vec offset = (Vec)multiplyMatrixVector(&turn, self->radius);
        Vec center = (Vec)self->center;
        offset = __builtin_mips5900_vmulf(15, offset, 2.0f, offset);
        u128 place = Vector_withHeight((u128)__builtin_mips5900_vadd(15, center, offset, center), 10.0f);
        boss_FakeSpecter *twin = findDouble(i);
        if (twin)
            (u128 &)twin->origin = place;
    }
    if (boss_FakeSpecter_areDone()) {
        s32 real = boss_FakeSpecter_findReal();
        u128 *place = &(u128 &)self->origin;
        *place = placeOfDouble(real);
        u128 *look = &(u128 &)self->direction;
        *look = directionOfDouble(real);
        Puppet_show(self->model, 1);
        Puppet_show(self->chair, 1);
        boss_Attachment_start(&self->chairEffect);
        play(self, "WAIT");
        play(self, "WAIT");
        for (s32 i = 0; i < 3; i++) {
            boss_FakeSpecter *twin = boss_FakeSpecter_find(i);
            if (twin)
                boss_FakeSpecter_vanish(twin);
        }
        boss_bossBase_setState(self, SPECTER_GO_HIGH, true);
    }
}

/* A jump or a fall, for boss_Throw_solve. */
struct boss_Throw {
    f32 start, end;         /* heights */
    f32 time;               /* seconds */
    f32 peak;               /* height */
    f32 gravity;            /* units per second per second */
    f32 speed;              /* at the beginning, upwards */
};

/* The vector with zeros. */
static inline u128 noVector() { return (u128)__builtin_mips5900_vsub(15, vuUnitW, vuUnitW, vuUnitW); }

/* A box for the boss that lies on the floor: the net can catch him there. */
static inline PlaceMatrix unitMatrix()
{
    PlaceMatrix m;
    Matrix_construct(&m);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.w = (u128)last;
    m.x = x;
    m.y = y;
    m.z = z;
    return PlaceMatrix(m);
}
void boss_ShapeList_addBox(boss_ShapeList *self, s32 mask, u128 position, const PlaceMatrix *rotation, u128 size, Entity *owner, s32 number);

/*
 * Falls out of his chair into the middle of the arena, in an arc that first goes 40 units up, while the chair flies off behind him. He
 * lies there for 3 seconds and can be hit. If the hit took the last of his energy, the rest of the game waits and the picture becomes
 * white during the fall; then he stays there with another face until the net catches him.
 */
void boss_Specter_stateFall(boss_Specter *self)
{
    switch (self->activeStep()) {
    case 0: {
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, SPECTER_READY, true);
            break;
        }
        /* matching device: a named zero stays in one register for the stores and the test of the energy. */
        f32 zero = 0.0f;
        setReaction(self, 0);
        boss_switchCamera("BattleCamera", 0.2f);
        self->turnMode = SPECTER_TURNS_NOT;
        boss_Throw jump;
        jump.peak = placeIn(self)[1] + 40.0f;
        jump.start = placeIn(self)[1];
        jump.end = zero;
        jump.time = 0.5f;
        jump.gravity = 490.0f;
        jump.speed = 5.0f;
        boss_Throw_solve(&jump, 2); /* time and speed are worked out anew from heights and gravity */
        self->fallSpeed = times(subtract(noVector(), placeIn(self).q), 1.0f / jump.time);
        ((IndexedVector &)self->fallSpeed)[1] = jump.speed;
        boss_Puppet_play(self->model, "DamageEx0");
        self->sitsInChair = false;
        self->chairMove.value = placeIn(self).q;
        self->chairMove.time = zero;
        PlaceMatrix look = lookMatrix((u128 &)self->direction);
        u128 behind = transform(look, vector(0.0f, 60.0f, -180.0f, 0.0f));
        self->chairMove.time = 10.0f;
        self->chairMove.target = behind;
        self->chairMove.speed = times(subtract(behind, self->chairMove.value), 1.0f / 10.0f);
        if (self->previousState != SPECTER_DOUBLES)
            boss_Attachment_start(boss_pickSound(0, &self->voiceUwa, &self->voiceKuso, 0, 0, 0));
        boss_Attachment_start(&self->fallSound);
        nextStep(self);
        if (self->energy.before / self->energy.full < zero) {
            screenFade_toWhite(0.8f);
            boss_holdPlayer();
            boss_resetPlayCamera(0.8f);
            boss_beginFlagEvent();
            /* matching device: the place of an unused text. */
            Octaword unused, name;
            boss_bossBase *floor = (boss_bossBase *)entities_find(writeName(&name, "LiftField"));
            if (floor)
                boss_bossBase_setState(floor, LIFT_ALL_UP, true);
        }
#ifndef VERSION_SCPS_15096
        Puppet_show(self->model, 1);
        Puppet_show(self->chair, 1);
#endif
        break;
    }
    case 1: {
        f32 seconds = self->frameTime;
        placeIn(self).q = add(placeIn(self).q, times(self->fallSpeed, seconds));
        self->fallSpeed = add(self->fallSpeed, times(vector(0.0f, -490.0f, 0.0f, 0.0f), seconds));
        if (placeIn(self)[1] < 0.0f) {
            boss_Attachment_start(&self->missileHitSound);
            boss_Attachment_start(&self->landingSound);
            placeIn(self)[1] = 0.0f;
            boss_Puppet_play(self->model, "DamageEx2");
            setReaction(self, 1);
            if (self->energy.before / self->energy.full < 0.0f) {
                screenFade_fromWhite(0.5f);
                boss_endFlagEvent();
                boss_releasePlayer();
                boss_bossBase_setStep(self, 4);
                screenGhost_start(2.0f, 0.4f);
                boss_Attachment_start(&self->ko);
                boss_Attachment_startAfter(&self->voiceBokuno, 1.0f);
                boss_Attachment_startAfter(&self->voiceKanpai, 5.0f);
                self->stepDelay = 1.0f;
                boss_Attachment_start(&self->starsSound);
                boss_DizzyStars_show(&self->stars, 1);
                s32 usual = TexDb_findText(getTexDb(), "bos_spt_face00");
                s32 beaten = TexDb_findText(getTexDb(), "bos_spt_face01");
                {
                    void *skeleton = boss_Puppet_getModel(self->model);
                    Model_replaceTextureNumberIn(skeleton, usual, beaten, Octaword_fromText("sortOff__spt_mouse"), 0);
                }
                {
                    void *skeleton = boss_Puppet_getModel(self->model);
                    Model_replaceTextureNumberIn(skeleton, usual, beaten, Octaword_fromText("sortOff__spt_eye"), 0);
                }
            } else {
                nextStep(self);
                self->stepDelay = 3.0f;
            }
        }
        break;
    }
    case 2:
        self->turnMode = SPECTER_TURNS_NOT;
        boss_Puppet_play(self->model, "ExpAttack0");
        nextStep(self);
        awaitAnyMotion(self);
        break;
    case 3:
        boss_bossBase_setState(self, SPECTER_RETURN, true);
        break;
    case 4: { /* beaten: waits for the net */
        u128 size = vector(15.0f, 20.0f, 15.0f, 0.0f);
        PlaceMatrix rotation = unitMatrix();
        boss_ShapeList_addBox(&self->shapes, 8, (u128 &)self->origin, &rotation, size, self, 0);
        break;
    }
    }
}

/* After down damage: a dome of energy grows around him. Meanwhile he cannot be hit. */
void boss_Specter_stateExplosion(boss_Specter *self)
{
    switch ((u32)self->activeStep()) {
    case 0:
        self->turnMode = SPECTER_TURNS_NOT;
        boss_Attachment_start(&self->voiceKiete);
        boss_Puppet_play(self->model, "ExpAttack1");
        nextStep(self);
        self->stepDelay = 1.5f;
        boss_Attachment_start(&self->unknown_1CA0);
        return;
    case 1:
        nextStep(self);
        boss_Attachment_start(&self->explosionSound);
        new boss_Explosion;
        self->unknown_7B = false;
        self->stepDelay = 0.2f;
        /* fall through */
    default:
        return;
    case 2:
        cameras_shake(8.0f, 8.0f, 0.5f, 0.0f);
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = "ExpAttack1";
        break;
    case 3:
        self->unknown_7B = true;
        boss_bossBase_setState(self, SPECTER_RETURN, true);
        return;
    case 4:
        boss_bossBase_setState(self, SPECTER_RETURN, true);
        return;
    }
}

/* Hit again while he lies there: his model shows it, then his explosion follows. Hits do not interrupt this. */
void boss_Specter_stateDownDamage(boss_Specter *self)
{
    switch (self->activeStep()) {
    case 2:
        return;
    case 0: {
        boss_HitReaction *reaction = &self->reaction;
        boss_HitReaction_setAddsUp(reaction, 0);
        boss_HitReaction_setFlinches(reaction, 0);
        boss_Puppet_play(self->model, "DownDamage");
        boss_Attachment_start(&self->voiceItta);
        nextStep(self);
        awaitAnyMotion(self);
        return;
    }
    case 1:
        boss_bossBase_setState(self, SPECTER_EXPLOSION, true);
        return;
    }
}

/* He and his chair fly to the middle at startHight, where they meet. */
void boss_Specter_stateReturn(boss_Specter *self)
{
    /* matching device: keep the step in s2 across the calls for the motions. */
    register s32 step asm("s2") = -1;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    switch (step) {
    case 0: {
        setReaction(self, 0);
        boss_Puppet_play(self->model, "ExpAttack3");
        f32 seconds = self->downReturnTime;
        self->move.time = 0.0f;
        (Vec &)self->move.value = self->origin;
        /* matching device: a reference, so that the last calls do not become jumps. */
        const u128 &goal = vector(0.0f, self->startHight, 0.0f, 0.0f);
        self->move.target = self->chairMove.target = goal;
        self->move.time = self->chairMove.time = seconds;
        Vec own = __builtin_mips5900_vsub(15, (Vec)goal, (Vec &)self->move.value, (Vec)goal);
        Vec other = __builtin_mips5900_vsub(15, (Vec)goal, (Vec &)self->chairMove.value, (Vec)goal);
        (Vec &)self->move.speed = __builtin_mips5900_vmulf(15, own, 1.0f / seconds, own);
        (Vec &)self->chairMove.speed = __builtin_mips5900_vmulf(15, other, 1.0f / seconds, other);
        nextStep(self);
        break;
    }
    case 1:
        (u128 &)self->origin = (u128)(Vec &)self->move.value;
        if (self->downReturnTime <= stepTime(self)) {
            play(self, "ExpAttack5");
            /* matching device: step is 1 here, the value of true. */
            (u8 &)self->isHigh = step;
            (u8 &)self->sitsInChair = step;
            self->cooldown = 1.0f;
            begin(self, SPECTER_FLY);
        }
        break;
    case 2:
        break;
    }
}

/* matching device: keep the result in a register of the vector unit up to the store. */
static inline Vec speedTo(u128 goal, u128 from, f32 rate)
{
    Vec way = __builtin_mips5900_vsub(15, (Vec)goal, (Vec)from, (Vec)goal);
    return __builtin_mips5900_vmulf(15, way, rate, way);
}

/* Up to startHight in one second; toHigherTime is not used. */
void boss_Specter_stateGoHigh(boss_Specter *self)
{
    switch (self->activeStep()) {
    case 0: {
        /* matching device: keep the address across nextStep. */
        register boss_VectorSlide *move asm("s0") = &self->move;
        self->move.value = (u128 &)self->origin;
        self->move.target = withHeight((u128 &)self->origin, self->startHight);
        f32 one = 1.0f;
        (Vec &)self->move.speed = speedTo(self->move.target, self->move.value, one);
        self->turnMode = SPECTER_TURNS;
        self->move.time = one;
        /* matching device: keep the address through the stores of the vectors. */
        asm("" : "+r"(move));
        nextStep(self);
        boss_VectorSlide_update(move);
        break;
    }
    case 1:
        nextStep(self);
        self->stepDelay = 1.0f;
        break;
    case 2:
        self->isHigh = true;
        begin(self, SPECTER_FLY);
        break;
    }
    (u128 &)self->origin = self->move.value;
}

/* Down to lowHight in toLowerTime seconds. There he attacks from close by. The game moves him twice in each frame, so that he arrives
 * after half of the time. */
void boss_Specter_stateGoLow(boss_Specter *self)
{
    switch (self->activeStep()) {
    case 0: {
        boss_VectorSlide *move = &self->move;
        f32 seconds = self->toLowerTime;
        u128 place = (u128 &)self->origin;
        self->move.value = place;
        self->move.time = seconds;
        /* matching device: a reference, so that the last calls do not become jumps. */
        const u128 &goal = withHeight(place, self->lowHight);
        self->turnMode = SPECTER_TURNS;
        self->move.target = goal;
        Vec way = (Vec)bits(subtract((Vec)goal, (Vec)place));
        self->move.speed = bits(times(way, 1.0f / seconds));
        nextStep(self);
        boss_VectorSlide_update(move);
        break;
    }
    case 2:
        self->isHigh = false;
        begin(self, boss_Specter_chooseNextState(self));
        break;
    case 1:
        boss_VectorSlide_update(&self->move);
        (u128 &)self->origin = self->move.value;
        if (self->toLowerTime < stepTime(self))
            nextStep(self);
        break;
    }
}

/* He is in the net: he swells and shrinks, waits, and is drawn out long and thin while he turns. Then he is removed. */
void boss_Specter_stateCaught(boss_Specter *self)
{
    const f32 &time = boss_bossBase_getTime(self, BOSS_STATE); /* matching device: a reference, as above */
    if (time < 0.3f) {
        f32 angle = fastSin(time * 5.235987f) * 6.2831855f;
        f32 width = 1.25f - fastCos(angle) * 0.25f;
        f32 height = fastCos(angle) * 0.25f + 0.75f;
        (u128 &)self->scale = vectorMixed(width, height, width, 1.0f);
    } else if (time < 0.9f) {
        (u128 &)self->scale = sameNumbers(1.0f);
    } else if (time < 1.3f) {
        Puppet_setContext(self->model, 11);
        f32 angle = (time - 0.9f) * 3.9269905f;
        f32 side = fastCos(angle);
        f32 width = side * side * 0.5f;
        f32 upright = fastCos(angle);
        f32 height = 4.0f - upright * upright * 3.0f;
        (u128 &)self->scale = vectorMixed(width, height, width, 1.0f);
        Puppet_setAngle(self->model, (1.0f - fastCos(angle)) * 25.132742f);
        (u128 &)self->direction = puppetOf(self)->heading();
    } else {
        Entity_kill(self);
    }
}

/*
 * What comes next:
 *   high, and specialAttackTime seconds have gone by     SPECTER_THROW
 *   high                                                 a draw from the row HDMG12: SPECTER_GO_LOW, or by the distance to the player
 *                                                        from the row HA20: SPECTER_FLY or SPECTER_LASER (the number drawn + 1)
 *   low, has just come down                              by the distance from the row LA20: SPECTER_BODY_ATTACK or SPECTER_SPLIT
 *   low                                                  SPECTER_GO_HIGH
 */
s32 boss_Specter_chooseNextState(boss_Specter *self)
{
    /* matching device: the result in t5. */
    register s32 state asm("t5");

    if (self->isHigh) {
        state = SPECTER_THROW;
        if (self->specialAttackTime < self->specialTime) {
            self->specialTime = 0.0f;
        } else {
            s32 drawn = boss_pickModeByName("HDMG12");
            state = SPECTER_GO_LOW;
            if (drawn != 1)
                state = boss_pickModeByNameOffset("HA20", boss_getDistanceLevel((u128 &)self->origin, boss_getPlayerPosition(), 0)) + 1;
        }
    } else {
        state = SPECTER_GO_HIGH;
        if (self->bossState == SPECTER_GO_LOW)
            state = boss_pickModeByNameOffset("LA20", boss_getDistanceLevel((u128 &)self->origin, boss_getPlayerPosition(), 0)) == 0
                        ? SPECTER_BODY_ATTACK : SPECTER_SPLIT;
    }
    /* matching device: keep the surrounding instructions in order. */
    asm volatile("" : : : "memory");
    return state;
}

}

/* ---- The demo of the first fight ----------------------------------------------------------------------------------------- */

const char *boss_StartDemoSP1::getStateName(s32 state)
{
    if (state <= 0)
        return boss_StartDemoSP1_stateNames[state];
    return 0;
}

inline boss_StartDemoSP1::~boss_StartDemoSP1() throw()
{
    delete body;
    delete chair;
}

void boss_StartDemoSP1::onKill()
{
    boss_bossBase_releaseModels(this);
    delete body;
    body = 0;
    delete chair;
    chair = 0;
    boss_Effect_kill(&chairEffect);
    for (s32 i = 0; i < 4; i++)
        boss_Effect_kill(&engines[i]);
}

/* Begins as soon as the speech can play. */
void boss_StartDemoSP1::doUpdate()
{
    switch (bossState) {
    case DEMO_WAITS:
        if (boss_Stream_hasStarted(&speech)) {
            boss_StartDemoSP1_initEffects(this);
            body = 0;
            chair = 0;
            camera = new boss_Util_MotionCamera(boss_StartDemoSP1_cameras, 2, "sp1_c_demoCAM");
            boss_Util_MotionCamera_setUsesZoom(camera, 1);
            boss_switchCamera("CtrlCam", 0.0f);

            model = new boss_Puppet(this, Octaword_fromText("vhc_fts"), boss_StartDemoSP1_turtleMotions, 1);
            Puppet_addShapes(model, Octaword_fromText("vhc_fts"));
            Puppet_addCollision(model, Octaword_fromText("vhc_fts"));
            boss_Puppet_play(model, "Demo");

            body = new boss_Puppet(this, Octaword_fromText("bos_sp2_body"), boss_Specter_motions, 28);
            boss_Puppet_play(body, "Demo");

            chair = new boss_Puppet(this, Octaword_fromText("bos_sp2_chair"), boss_Specter_chairMotions, 22);
            Puppet_addShapes(chair, Octaword_fromText("col_sp2_chair"));
            Puppet_addCollision(chair, Octaword_fromText("col_sp2_chair"));
            boss_Puppet_play(chair, "Demo");

            WorldMatrix look = boss_makeLookMatrix((Vec)vector(0.0f, 0.0f, -1.0f, 0.0f));
            boss_DemoEvent_setPlace(&event, &look);
            boss_Motion_set(&face, "dem_sp1c_faceanm_m");
            face.time = 1.0f;
            boss_bossBase_setState(this, DEMO_PLAYS, true);
            boss_Puppet_play(chair, "Demo");
            boss_Puppet_play(model, "Demo");
            screenFade_fromBlack(0.5f);
        }
        break;
    case DEMO_PLAYS:
        boss_StartDemoSP1_statePlay(this);
        break;
    }
}

extern "C" {

/* The fight begins: the boss appears, and the player stands 100 units before the middle. */
static inline void endDemo(boss_StartDemoSP1 *self)
{
    Entity_kill(self);
    new boss_Specter;
    boss_Util_MotionCamera_remove(self->camera);
    boss_switchCamera("BattleCamera", 0.0f);
    boss_pushPlayerTo(vector(0.0f, 0.0f, 100.0f, 0.0f));
    boss_DemoEvent_end(&self->event);
}

/* From 3.5 to 4 seconds on the player moves with the turtle. The demo ends with the motion of its camera or with a button. */
void boss_StartDemoSP1_statePlay(boss_StartDemoSP1 *self)
{
    boss_Puppet_update(self->body);
    boss_Puppet_update(self->chair);
    boss_Motion_advance(&self->face);
    if (stepTime(self) > 3.5f && stepTime(self) <= 4.0f) {
        WorldMatrix point = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_player2");
        Vec down = (Vec)vector(0.0f, 10.0f, 0.0f, 0.0f);
        Vec place = (Vec)point.row[3].q;
        boss_pushPlayerTo((u128)__builtin_mips5900_vsub(15, place, down, place));
    }
    if (self->camera->ended)
        endDemo(self);
    if (boss_isSkipPressed())
        endDemo(self);
}

}

static inline f32 secondOf(u128 v) { return firstOf((Vec)(u128)__builtin_mips5900_prot3w((Words)v)); }

/* A joint of a motion has the number of the face that he shows. */
void boss_StartDemoSP1::doPreDraw()
{
    if (body) {
        char text[32] __attribute__((aligned(16)));
        sprintf(text, "bos_spt_face0%d", (s32)(secondOf(boss_Motion_getPosition(&face, boss_Motion_findTrack(&face, "dem_sp1c_faceanm"))) + 0.5f));
        s32 usual = TexDb_findText(getTexDb(), "bos_spt_face00");
        s32 now = TexDb_findText(getTexDb(), text);
        void *skeleton = boss_Puppet_getModel(body);
        Model_replaceTextureNumberIn(skeleton, usual, now, Octaword_fromText("sortOff__spt_mouse"), 0);
    }
    if (chair)
        boss_Effect_setMatrix(&chairEffect, boss_getPointMatrix(boss_Puppet_getModel(chair), "mark_chair"));
}

/* ---- The demo of the second fight ---------------------------------------------------------------------------------------- */

const char *boss_StartDemoSP2::getStateName(s32 state)
{
    if (state <= 0)
        return boss_StartDemoSP2_stateNames[state];
    return 0;
}

void boss_StartDemoSP2::onKill()
{
    boss_bossBase_releaseModels(this);
    boss_bossBase_removeScenery(this, unknown_178);
    boss_bossBase_removeScenery(this, capsule);
    delete friendModel;
    friendModel = 0;
    unknown_178 = 0;
}

extern "C" f64 sin(f64);

/* Player and friend float up and down, each in its own way: sway[0] moves the capsule of the player, sway[1] the friend. */
void boss_StartDemoSP2::doUpdate()
{
    if (friendModel)
        boss_Puppet_update(friendModel);
    switch (bossState) {
    case CAPSULE_CLOSED:
        boss_StartDemoSP2_stateCaptive(this);
        break;
    case CAPSULE_FREE:
        boss_StartDemoSP2_stateFree(this);
        break;
    case CAPSULE_BREAKS:
        boss_StartDemoSP2_stateBreak(this);
        break;
    }
    for (s32 i = 0; i < 2; ++i) {
        f32 seconds = swayTime[i] += frameTime;
        union { f32 number; s32 bits; } height;
        height.number = sin(seconds) * 3.0 + sin(seconds * 0.5f + 0.5f) * 2.0 + sin(seconds * 3.5f + 1.0f);
        /* matching device: the zeros in s0 and the height in t6. */
        register s32 zero asm("s0") = 0;
        asm("" : "+r"(zero));
        register s32 y asm("t6") = height.bits;
        asm("" : "+r"(y));
        sway[i].offset = (u128)m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, zero), m2c_ee_ppacw_bits(y, zero));
    }
    boss_ColorFlash_update(&flash);
    /* matching device: an empty statement, so that the last call does not become a jump. */
    asm volatile("");
}

extern "C" {

extern s32 boss_StartDemoSP2_shockCount;

/* After 3 seconds a shock of electricity takes 10 points of energy from the player, and again after 3 seconds, six times. If the player
 * has not broken the own capsule by then, the fight begins all the same, with the laser. */
void boss_StartDemoSP2_stateCaptive(boss_StartDemoSP2 *self)
{
    switch (self->activeStep()) {
    case 0:
        nextStep(self);
        boss_StartDemoSP2_shockCount = 0;
        break;
    case 1:
        nextStep(self);
        boss_Attachment_startAfter(&self->shocks[0], 2.5f);
        boss_Attachment_startAfter(&self->shocks[1], 2.5f);
        boss_Effect_setPosition(&self->shocks[1], self->friendPlace.value);
        boss_Attachment_startAfter(&self->shockSound, 2.5f);
        self->stepDelay = 3.0f;
        break;
    case 2: {
        Entity *player = getPlayer();
        boss_HitValues hit;
        hit.direction = 0;
        hit.position = 0;
        hit.power = 10.0f;
        hit.kind = 0;
        hit.serial = nextSerial();
        player->onHit(self, 0, (const Hit *)&hit);
        boss_Puppet_play(self->friendModel, "Damage");
        if (boss_StartDemoSP2_shockCount < 5)
            boss_bossBase_setStep(self, 1);
        else
            nextStep(self);
        ++boss_StartDemoSP2_shockCount;
        break;
    }
    case 3: {
        /* matching device: the place of an unused name. */
        Octaword unused;
        Octaword name;
        boss_switchCamera("BattleCamera", 2.0f);
        if (((boss_bossBase *)entities_find(writeName(&name, "Specter")))->bossState != SPECTER_LASER)
            boss_bossBase_setState((boss_bossBase *)entities_find(writeName(&name, "Specter")), SPECTER_LASER, true);
        nextStep(self);
        break;
    }
    }
}

/* One second later the capsule of the player is gone, and Specter begins to fly about. */
void boss_StartDemoSP2_stateBreak(boss_StartDemoSP2 *self)
{
    /* matching device: the place of an unused name. */
    Octaword unused, name;
    switch (self->activeStep()) {
    case 2:
        break;
    case 0:
        boss_Attachment_start(&self->broken);
        nextStep(self);
        self->stepDelay = 1.0f;
        break;
    case 1:
        self->unknown_79 = false;
        self->entersShapes = false;
        boss_bossBase_removeScenery(self, self->scenery);
        boss_Attachment_start(&self->iceSound);
        boss_Attachment_start(&self->metalSound);
        boss_Attachment_start(&self->burstSound);
        boss_Attachment_start(&self->freeSound);
        self->scenery = 0;
        self->flash.skeleton = 0;
        boss_bossBase_setState(self, CAPSULE_FREE, true);
        boss_switchCamera("BattleCamera", 2.0f);
        if (((boss_bossBase *)entities_find(writeName(&name, "Specter")))->bossState != SPECTER_LASER)
            boss_bossBase_setState((boss_bossBase *)entities_find(writeName(&name, "Specter")), SPECTER_FLY, true);
        break;
    }
}

/* The friend flies to the side of the arena in 10 seconds, still in its capsule. From now on a lost fight begins without this demo (demoEnd). */
void boss_StartDemoSP2_stateFree(boss_StartDemoSP2 *self)
{
    switch (self->activeStep()) {
    case 2:
        break;
    case 0: {
        Variables_setNumber(getAreaValues(), Octaword_fromText("demoEnd"), 1);
        Vec goal = (Vec)self->friendGoal;
        Vec way = __builtin_mips5900_vsub(15, goal, (Vec)self->friendPlace.value, goal);
        self->friendPlace.target = (u128)goal;
        self->friendPlace.time = 10.0f;
        self->friendPlace.speed = (u128)__builtin_mips5900_vmulf(15, way, 0.099999994f, way);
        nextStep(self);
        break;
    }
    case 1:
        nextStep(self);
        self->stepDelay = 0.5f;
        break;
    }
    boss_StartDemoSP2_turnFriend(self);
}

}

static inline WorldMatrix worldTranslation(Vec position)
{
    WorldMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    WorldMatrix result;
    (Vec &)result.row[3] = w;
    result.row[0].q = (u128)x;
    result.row[1].q = (u128)y;
    result.row[2].q = (u128)z;
    return result;
}

WorldMatrix boss_StartDemoSP2::getWorldMatrix()
{
    return worldTranslation(add(origin, (Vec)sway[0].offset));
}

/* A hit on the capsule of the player. Each one shakes the picture; 21 points together break it. */
s32 boss_StartDemoSP2::onHit(Entity *, s32, const Hit *hit)
{
    boss_HitHistory *history = &lastHits;
    if (!isAlive(this))
        return 0;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    s32 now = bossState;
    s32 next = lastHits.next;
    s32 slot = history->next;
    lastHits.next = next == 7 ? 0 : next + 1;
    (HitBits &)history->hit[slot] = (const HitBits &)*hit;
    /* matching device: finish the copy before the energy is loaded. */
    asm("" : : : "memory");
    capsuleEnergy -= hit->power;
    if (now == CAPSULE_CLOSED && capsuleEnergy <= 0.0f)
        boss_bossBase_setState(this, CAPSULE_BREAKS, true);
    cameras_shake(1.5f, 1.5f, 0.5f, 0.0f);
    boss_Attachment_start(&hitSound1);
    boss_Attachment_start(&hitSound2);
    boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.65f, 1.0f);
    return 1;
}

extern "C" {

/* withHeight as a function of its own; other files use it, too. */
u128 Vector_withHeight(u128 v, f32 y)
{
    return withHeight(v, y);
}

/* The matrix that moves something to a position. */
PlaceMatrix *Matrix_makeTranslation(PlaceMatrix *out, Vec position)
{
    /* matching device: a register for the position and one for the last row. */
    register Vec from asm("vf2") = position;
    register Vec last asm("vf1") = __builtin_mips5900_vmove(7, from, last);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    last = __builtin_mips5900_vmove(8, vuUnitW, last);
    out->y = (u128)y;
    out->x = (u128)m2c_ee_prot3w(y);
    out->z = (u128)m2c_ee_prot3w((s128)out->x);
    (Vec &)out->w = last;
    return out;
}

}

/* ---- The big head: constructor ------------------------------------------------------------------------------------------- */

/* It looks more damaged if the player fights this boss again. */
inline boss_ThrowObjectSpecter::boss_ThrowObjectSpecter()
    : boss_bossBase(nameOf(Octaword_fromText("ThrowObject")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    count = Exdbb_SpecterParam_getRow(configPool_findTable("b_SpecterParam.exdb", Exdbb_SpecterParam_getTypeName()), 0)->throwObjectAttackCount;
    addPart(parts, &place);
    boss_Effect_init(&landing, this, "fx_sp2_gorinage1_m", 0, 1);
    boss_Sound_init(&flySound, this, "spe_head_flying", 0);
    boss_Sound_init(&landSound, this, "spe_head_landing", 0);
    if (!boss_isRematch())
        scenery = boss_bossBase_createScenery(this, "default", "bos_goa_head");
    else
        scenery = boss_bossBase_createScenery(this, "default", "bos_goa_head_dmg");
    (u128 &)origin = vector(0.0f, 0.0f, -300.0f, 0.0f);
    boss_bossBase_setState(this, HEAD_FALLS, true);
    isDone = false;
    (u128 &)direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
}

/* ---- The launcher -------------------------------------------------------------------------------------------------------- */

void boss_MissileLauncher::onKill()
{
    boss_bossBase_releaseModels(this);
}

void boss_MissileLauncher::doUpdate()
{
    if (time <= 0.0f) {
        count--;
        time = interval;
        u128 goal = boss_getPlayerPosition();
        if (count) {
            MatrixValue turn = turnMatrix(Random_float(gameRandom, 0.0f, 100.0f));
            goal = add(goal, multiplyMatrixVector((WorldMatrix *)&turn, vectorMixed(0.0f, 0.0f, 40.0f, 0.0f)));
        }
        new boss_MissileSpecter(add((u128 &)origin, vectorMixed(0.0f, 30.0f, 0.0f, 0.0f)), goal, boss);
        if (count <= 0)
            Entity_kill(this);
    }
    time -= frameTime;
}

/* ---- The laser, the explosion: constructors ------------------------------------------------------------------------------ */

inline boss_LaserSpecter::boss_LaserSpecter(boss_Specter *owner)
    : boss_bossBase(nameOf(Octaword_fromText("Laser")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), boss(owner), hit(this)
{
    speedSetting = Exdbb_SpecterParam_getRow(configPool_findTable("b_SpecterParam.exdb", Exdbb_SpecterParam_getTypeName()), 0)->laserSpeed;
    scenery = boss_bossBase_createScenery(this, "default", "fx_sp2_laser1_m");
    speed = speedSetting;
    width = 1.0f;
    length = 0.0f;
    u128 up = vector(0.0f, 1.0f, 0.0f, 0.0f);
    boss_HitValues values((s128)up, (s128 &)origin, 20.0f, 0, nextSerial());
    hit = values;

    boss_Effect_init(&tip, this, "fx_sp2_laser2_m", 0, 0x10);
    boss_Attachment_setStopsWithIt(&tip, 1);
    boss_Attachment_start(&tip);
    boss_Effect_init(&muzzle, this, "fx_sp2_laser3_m", 1, 0x10);
    boss_Attachment_setStopsWithIt(&muzzle, 1);
    boss_Attachment_start(&muzzle);
    boss_Effect_init(&impact, this, "fx_sp2_laser4_m", 0, 0x30);
    boss_Attachment_setStopsWithIt(&impact, 1);
    boss_Attachment_start(&impact);
    boss_Effect_init(&struck, this, "fx_sp2_laser6_m", 0, 0x10);
    boss_Attachment_setStopsWithIt(&struck, 1);
    boss_bossBase_setState(this, LASER_SHINES, true);
}

inline boss_Explosion::boss_Explosion()
    : boss_bossBase(nameOf(Octaword_fromText("Explosion")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    boss_Effect_init(&flash, this, "fx_sp2_dome2_m", 2, 1);
    boss_Attachment_start(&flash);
    scenery = boss_bossBase_createScenery(this, "default", "fx_sp2_dome1_m");
    ((u8 *)scenery)[0x33] = 1;                      /* unknown */
    (u128 &)scale = vector(0.0f, 0.0f, 0.0f, 0.0f);
    unknown_124 = 6.0f;
    serial = nextSerial();
    boss_Motion_set(&growth, "fx_sp2_dome_scale_m");
}

/* ---- One part of the floor ----------------------------------------------------------------------------------------------- */

const char *boss_Floar::getStateName(s32 state)
{
    if (state <= 0)
        return boss_Floar_stateNames[state];
    return 0;
}

void boss_Floar::doUpdate()
{
    if (!boss_Specter_stopsHelpers) {
        boss_VectorSlide_update(&place);
        switch (bossState) {
        case 0:
        case FLOAR_RESTS:
            break;
        case FLOAR_SINKS:
            boss_Floar_stateSink(this);
            break;
        case FLOAR_RETURNS:
            if (activeStep() == 0) {
                u128 goal = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
                Vec way = __builtin_mips5900_vsub(15, (Vec)goal, (Vec)place.value, (Vec)place.value);
                place.target = goal;
                place.time = 0.04f;
                place.speed = (u128)__builtin_mips5900_vmulf(15, way, 25.0f, way);
                boss_bossBase_advance(this, BOSS_STEP);
            }
            break;
        }
        (u128 &)origin = place.value;
    }
}

void boss_Floar::doPreDraw()
{
    boss_Floar_soundPlayed = false;
    boss_Floar_unknownFlag = false;
}

static inline void moveTo(boss_Floar *self, f32 height, f32 seconds)
{
    u128 goal = vector(0.0f, height, 0.0f, 0.0f);
    self->place.target = goal;
    self->place.time = seconds;
    Vec way = __builtin_mips5900_vsub(15, (Vec)goal, (Vec)self->place.value, (Vec)goal);
    self->place.speed = (u128)__builtin_mips5900_vmulf(15, way, 1.0f / seconds, way);
}

extern "C" void boss_Floar_stateSink(boss_Floar *self)
{
    switch (self->activeStep()) {
    case 0: { /* shakes, and goes up a little */
        boss_Puppet_play(self->model, "Drop");
        nextStep(self);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        if (!boss_Floar_soundPlayed)
            boss_Attachment_start(&self->moveSound);
        /* matching device: registers for the height and for all zeros; the goal is packed before the flag is set. */
        Vec from = (Vec)self->place.value;
        register f32 rise asm("t5") = boss_Floar_rise;
        register f32 zero asm("t7") = 0.0f;
        u128 goal = vectorWords(zero, rise, zero, zero);
        boss_Floar_soundPlayed = true;
        self->place.target = goal;
        self->place.time = 0.5f;
        Vec way = __builtin_mips5900_vsub(15, (Vec)goal, from, (Vec)goal);
        self->place.speed = (u128)__builtin_mips5900_vmulf(15, way, 2.0f, way);
        break;
    }
    case 1:
        nextStep(self);
        self->stepDelay = 0.2f;
        break;
    case 2: /* down */
        moveTo(self, -30.0f, 0.6f);
        nextStep(self);
        self->stepDelay = 4.0f;
        break;
    case 3: /* back */
        moveTo(self, 0.0f, 1.0f);
        nextStep(self);
        self->stepDelay = 1.0f;
        break;
    case 4:
        begin(self, FLOAR_RESTS);
        break;
    }
}

/* ---- The shield, the doubles: constructors ------------------------------------------------------------------------------- */

static inline WorldMatrix worldOf(boss_bossBase *self) { return self->getWorldMatrix(); }

inline boss_ShildSp::boss_ShildSp()
    : boss_bossBase(nameOf(Octaword_fromText("ShildSp")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), alpha(this)
{
    scenery = boss_bossBase_createScenery(this, "default", "fx_sp2_shield1_m");
    addPart(parts, &alpha);
    boss_Effect_init(&glow, this, "fx_sp2_shield2_m", 2, 0x80);
    /* matching device: through the base class, so that the call stays a virtual one. */
    WorldMatrix place = worldOf(this);
    boss_Effect_setPosition(&glow, place.row[3].q);
    boss_Attachment_start(&glow);
    alpha.value = 0.0f;
    alpha.time = 0.0f;
    boss_bossBase_setState(this, SHIELD_SHOWS, true);
}

extern "C" {

static inline void hide(boss_FakeSpecter *self)
{
    Puppet_show(self->model, 0);
    Puppet_show(self->chair, 0);
    puppetOf(self)->shapeMask() = 0;
    self->chair->shapeMask() = 0;
}

/* The boss himself appears where the real one is. */
void boss_FakeSpecter_vanish(boss_FakeSpecter *self)
{
    if (self->isReal == true) {
        hide(self);
        boss_Effect_kill(&self->chairEffect);
    }
    boss_bossBase_setState(self, FAKE_VANISHES, true);
}

/* -1 if there is none. */
s32 boss_FakeSpecter_findReal(void)
{
    for (s32 i = 0; i < 3; i++) {
        Octaword name;
        char text[32];
        sprintf(text, "FakeSpecter%d", i);
        boss_FakeSpecter *twin = (boss_FakeSpecter *)entities_find(writeName(&name, text));
        if (twin && twin->isReal)
            return i;
    }
    return -1;
}

boss_FakeSpecter *boss_FakeSpecter_find(s32 number)
{
    struct { Octaword name; char text[32]; } local;
    sprintf(local.text, "FakeSpecter%d", number);
    return (boss_FakeSpecter *)entities_find(writeName(&local.name, local.text));
}

bool boss_FakeSpecter_areDone()
{
    Octaword name;
    char text[32];
    s32 i = 0;
    do {
        sprintf(text, "FakeSpecter%d", i++);
        boss_FakeSpecter *twin = (boss_FakeSpecter *)entities_find(writeName(&name, text));
        if (twin && twin->bossState != FAKE_IS_DONE)
            return false;
    } while (i < 3);
    return true;
}

void boss_StartDemoSP1_initEffects(boss_StartDemoSP1 *self)
{
    boss_Effect_init(&self->chairEffect, self, "fx_sp2_chair1_m", 0, 0x80);
    boss_Attachment_start(&self->chairEffect);
    boss_Attachment_setStopsWithIt(&self->chairEffect, 1);
    for (s32 i = 0; i < 4; i++) {
        boss_Effect_init(&self->engines[i], self, "fx_sp1_Tburner1_m", 8, 8);
        boss_Attachment_start(&self->engines[i]);
    }
    boss_Attachment_setNode(&self->engines[0], "mark_legL1");
    boss_Attachment_setNode(&self->engines[1], "mark_legR1");
    boss_Attachment_setNode(&self->engines[2], "mark_legL2");
    boss_Attachment_setNode(&self->engines[3], "mark_legR2");
    boss_Sound_init(&self->turtleSound1, self, "gol_a_turtle_d014_1", 0);
    boss_Sound_init(&self->turtleSound2, self, "gol_a_turtle_d014_2", 0);
    boss_Sound_init(&self->turtleSound3, self, "gol_a_turtle_d014_3", 0);
    boss_Sound_init(&self->turtleSound4, self, "gol_a_turtle_d014_4", 0);
    boss_Attachment_startAfter(&self->turtleSound1, 0.0f);
    boss_Attachment_startAfter(&self->turtleSound2, 1.0f);
    boss_Attachment_startAfter(&self->turtleSound3, 4.0f);
    boss_Attachment_startAfter(&self->turtleSound4, 7.0f);
    self->turtleSound1.atOwner = false;
    self->turtleSound2.atOwner = false;
    self->turtleSound3.atOwner = false;
    self->turtleSound4.atOwner = false;
}

}

/* ---- The big head -------------------------------------------------------------------------------------------------------- */

/* A player who touches it is thrown away from the middle, with a power of 20. */
void boss_ThrowObjectSpecter::onTouch(Entity *other, s32, s32, u128)
{
    if (isAlive(this) && isPlayer(other)) {
        s128 kind = (s128)D_006C0EA0;
        Vec away = normalize((Vec)boss_getPlayerPosition());
        boss_HitValues hit;
        hit.position = 0;
        /* matching device: onHit is read from the table in t4 before the hit is complete, and the old number of the blow stays in t5. */
        typedef s32 (*OnHit)(Entity *, Entity *, s32, const boss_HitValues *);
        register OnHit *methods asm("t4") = *(OnHit **)other;
        OnHit onHit = methods[0x18 / 4];
        register s64 now asm("t7") = D_006A2F28;
        register s64 serial asm("t5") = now;
        asm("" : "+r"(now), "+r"(serial));
        D_006A2F28 = now + 1;
        hit.direction = (s128)away;
        hit.power = 20.0f;
        hit.kind = kind;
        hit.serial = serial;
        onHit(other, this, 0, &hit);
    }
}

const char *boss_ThrowObjectSpecter::getStateName(s32 state)
{
    if (state <= 0)
        return boss_ThrowObjectSpecter_stateNames[state];
    return 0;
}

void boss_ThrowObjectSpecter::onKill()
{
    boss_bossBase_releaseModels(this);
}

void boss_ThrowObjectSpecter::doUpdate()
{
    if (bossState == HEAD_FALLS)
        boss_ThrowObjectSpecter_stateFall(this);
}

/* Others touch it as a box of 50 by 10 by 80 units (probably half of the edges). */
void boss_ThrowObjectSpecter::doPreDraw()
{
    u128 size = vector(50.0f, 10.0f, 80.0f, 0.0f);
    UnitRows rotation = unitRows();
    Vec offset = (Vec)vector(0.0f, 20.0f, 10.0f, 0.0f);
    collision_addBox(1, bits(add(origin, offset)), &rotation, size, this, 0);
}

extern "C" {

extern s32 boss_ThrowObjectSpecter_fallsLeft;

static inline s32 limitColumn(s32 column)
{
    s32 low, high;
    /* matching device: the packed minimum and maximum, each followed by the extension of its sign. */
    asm("pmaxw %0,%1,%2" : "=r"(low) : "r"(column), "r"(0));
    asm("sll %0,%1,0" : "=r"(low) : "r"(low));
    asm("pminw %0,%1,%2" : "=r"(high) : "r"(low), "0"(5));
    asm("sll %0,%1,0" : "=r"(high) : "r"(high));
    return high;
}

static inline void moveHead(boss_ThrowObjectSpecter *self, u128 from, u128 goal, f32 seconds, f32 rate)
{
    self->place.target = goal;
    self->place.time = seconds;
    Vec way = __builtin_mips5900_vsub(15, (Vec)goal, (Vec)from, (Vec)goal);
    self->place.speed = (u128)__builtin_mips5900_vmulf(15, way, rate, way);
}

static inline void dropItem(s32 item)
{
    chipItems_drop(1, vector(0.0f, 0.0f, 0.0f, 0.0f), vector(0.0f, 1.0f, 0.0f, 0.0f), item, 1, 0, 0.0f);
}

/*
 * Comes up behind the arena, moves above its middle and falls down count times, each time with a shock wave. After the last fall an
 * item falls there, 4 or 11 (it is not known what they are): how often it is 4 stands in row 0 of b_GenelalFloatTbl.exdb, with a column
 * for each 20 points of energy of the player. Then the head goes away.
 */
void boss_ThrowObjectSpecter_stateFall(boss_ThrowObjectSpecter *self)
{
    u128 below = vector(0.0f, -200.0f, -220.0f, 0.0f);
    u128 behind = vector(0.0f, 100.0f, -220.0f, 0.0f);
    u128 above = vector(0.0f, 100.0f, 0.0f, 0.0f);
    u128 middle = vector(0.0f, 0.0f, 0.0f, 0.0f);
    switch (self->activeStep()) {
    case 0:
        self->place.value = below;
        moveHead(self, below, behind, 1.5f, 0.66666663f);
        boss_Attachment_start(&self->flySound);
        nextStep(self);
        self->stepDelay = 1.5f;
        boss_ThrowObjectSpecter_fallsLeft = self->count;
        break;
    case -1: /* waits for the next step: only here it moves */
        (u128 &)self->origin = self->place.value;
        break;
    case 1:
        nextStep(self);
        moveHead(self, self->place.value, above, 1.0f, 1.0f);
        boss_Attachment_start(&self->flySound);
        self->stepDelay = boss_ThrowObjectSpecter_fallDelay;
        break;
    case 2:
        nextStep(self);
        moveHead(self, self->place.value, middle, 0.2f, 4.9999995f);
        boss_Attachment_start(&self->flySound);
        self->stepDelay = 0.2f;
        break;
    case 3:
        if (--boss_ThrowObjectSpecter_fallsLeft >= 0) {
            boss_bossBase_setStep(self, 2);
            ShockWave_create(Octaword_fromText("test"), "spcter", vector(0.0f, 0.0f, 0.0f, 0.0f), self);
            cameras_shake(8.0f, 8.0f, 0.5f, 0.0f);
            moveHead(self, self->place.value, above, 1.2f, 0.83333325f);
            boss_Attachment_start(&self->landSound);
            self->stepDelay = 1.2f;
        }
        if (boss_ThrowObjectSpecter_fallsLeft == 0) {
            f32 chance = boss_getGeneralFloat(0, limitColumn((s32)D_00649918 / 20));
            if (Random_float(gameRandom, 0.0f, 1.0f) < chance)
                dropItem(4);
            else
                dropItem(11);
            boss_bossBase_setStep(self, 4);
            self->stepDelay = 1.0f;
        }
        break;
    case 4:
        nextStep(self);
        moveHead(self, self->place.value, behind, 1.0f, 1.0f);
        boss_Attachment_start(&self->flySound);
        self->stepDelay = 1.0f;
        break;
    case 5:
        self->isDone = true;
        nextStep(self);
        moveHead(self, self->place.value, below, 2.0f, 0.5f);
        boss_Attachment_start(&self->flySound);
        self->stepDelay = 4.0f;
        break;
    case 6:
        Entity_kill(self);
        break;
    }
}

}

/* ---- The missile: constructor -------------------------------------------------------------------------------------------- */

/* The first curve goes from the boss up to a height of 100. */
inline boss_MissileSpecter::boss_MissileSpecter(u128 position, u128 goal, boss_Specter *owner)
    : boss_bossBase(nameOf(Octaword_fromText("Missile")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), serial(nextSerial())
{
    SpecterParam *param = Exdbb_SpecterParam_getRow(configPool_findTable("b_SpecterParam.exdb", Exdbb_SpecterParam_getTypeName()), 0);
    target = goal;
    (u128 &)origin = position;
    riseGravity = param->riseGravity;
    riseFirstSpeed = param->riseFirstSpeed;
    riseAccelerator = param->riseAccelerator;
    downGravity = param->downGravity;
    downAccelerator = param->downAccelerator;
    boss_Effect_init(&jet, this, "fx_sp2_missile2_m", 1, 1);
    boss_Attachment_start(&jet);
    boss_Attachment_setStopsWithIt(&jet, 1);
    boss_Sound_init(&shotSound, this, "spe_missile_shot", 0);
    boss_Sound_init(&flySound, this, "spe_missile_fly", 0);
    boss_Sound_init(&hitSound, this, "spe_a_missile_hit", 0);
    boss_bossBase_setState(this, MISSILE_RISES, true);
    scenery = boss_bossBase_createScenery(this, "default", "fx_sp2_missile1_m");
    innerMark = boss_bossBase_createScenery(this, "default", "fx_sp2_shoujun1_m");
    outerMark = boss_bossBase_createScenery(this, "default", "fx_sp2_shoujun2_m");
    innerMark->visible = false;
    outerMark->visible = false;

    /* the direction in which it begins is 0: the curve is a line */
    Vec none = (Vec)vector(0.0f, 0.0f, 0.0f, 0.0f);
    u128 towards = (u128)none;
    u128 offset = (u128)none;
    u128 ground = withHeight(position, 0.0f);
    u128 high = withHeight(position, 100.0f);
    u128 second = add(ground, times(offset, 3.0f));
    u128 first = add(position, offset);
    u128 third = add(ground, times(times(towards, 3.0f), 4.0f));
    u128 last = add(high, times(times((u128)none, 3.0f), 0.0f));
    boss_Curve rise;
    Curve_setFourPoints(&rise, first, (Vec)second, (Vec)third, (Vec)last, 0);
    curve = rise;
    boss = owner;
    boss_Attachment_start(&flySound);
}

/* ---- The laser ----------------------------------------------------------------------------------------------------------- */

const char *boss_LaserSpecter::getStateName(s32 state)
{
    if (state <= 0)
        return boss_LaserSpecter_stateNames[state];
    return 0;
}

void boss_LaserSpecter::onKill()
{
    boss_bossBase_releaseModels(this);
}

inline boss_LaserSpecter::~boss_LaserSpecter() throw()
{
    Entity_kill(this);
}

static inline Vec endOf(boss_LaserSpecter *self)
{
    Vec towards = self->direction;
    Vec way = __builtin_mips5900_vmulf(15, towards, self->length, towards);
    Vec from = (Vec &)self->start;
    return __builtin_mips5900_vadd(15, from, way, from);
}

void boss_LaserSpecter::doUpdate()
{
    switch (bossState) {
    case 0:
        break;
    case LASER_SHINES: {
        length += speed * frameTime;
        (Vec &)end = endOf(this);
        LineHit wall = findWall((u128)(Vec &)start, (u128)(Vec &)end, this, 0, 0);
        if (wall.found) {
            LaneSample sample;
            sample.point = wall.point;
            simd_VectorElement_construct(&sample.lane, &sample.point, 3);
            length *= simd_Vector_get(*sample.lane.vector, sample.lane.lane);
            (Vec &)end = endOf(this);
            boss_Effect_setDirection(&impact, wall.normal);
        }
        SegmentHit_destruct(&wall);
        break;
    }
    case LASER_ENDS:
        width -= frameTime * 2.0f;
        if (width <= 0.0f) {
            boss_bossBase_releaseModels(this);
            boss_Attachment_stop(&tip);
            boss_Attachment_stop(&muzzle);
            boss_Attachment_stop(&impact);
            Entity_kill(this);
        }
        break;
    }
    boss_Effect_setPosition(&tip, end);
    boss_Effect_setPosition(&muzzle, start);
    boss_Effect_setPosition(&impact, end);
    (u128 &)scale = vector(width, width, length * 0.1f, 0.0f);
}

/* Hits everything along the beam except for the boss. */
void boss_LaserSpecter::interact()
{
    FoundShapes found;
    FoundObjects_constructOnLine(&found, start, end, boss, 4);
    for (s32 i = 0; i < found.count; i++) {
        Entity *target = found.entries[i].object;
        s32 shape = found.entries[i].shape;
#ifndef VERSION_SCPS_15096
        hit.direction = (s128 &)direction;
#endif
        s32 result = target->onHit(this, shape, (const Hit *)&hit) ^ 1;
        if (!result) {
            boss_Effect_setPosition(&struck, (u128 &)found.entries[i].object->position);
            boss_Attachment_start(&struck);
        }
    }
}

/* ---- The explosion ------------------------------------------------------------------------------------------------------- */

const char *boss_Explosion::getStateName(s32 state)
{
    if (state <= 0)
        return boss_Explosion_stateNames[state];
    return 0;
}

void boss_Explosion::onKill()
{
    boss_bossBase_releaseModels(this);
}

extern "C" f32 boss_Explosion_scroll, boss_ShildSp_scroll;

static inline void setColor(SceneryModel *const &model, const f32 &alpha)
{
    if (model) {
        Model_enableTint(model, 1);
        Model_setTintShare(model, 1.0f);
        Model_setTintColor(model, vectorWords(1.0f, 1.0f, 1.0f, alpha));
    }
}

/* Its size and brightness are those of the motion growth. */
void boss_Explosion::doUpdate()
{
    boss_Explosion_scroll -= frameTime;
    u128 offset = vectorWords(0.0f, boss_Explosion_scroll, 0.0f, 0.0f);
    Model_setTextureOffset(scenery, Octaword_fromText("sortOff__dome"), 0, offset);
    if (boss_Explosion_scroll >= 1.0f)
        boss_Explosion_scroll -= 1.0f;
    if (boss_Explosion_scroll <= -1.0f)
        boss_Explosion_scroll += 1.0f;
    s32 joint = boss_Motion_findTrack(&growth, "group_dome");
    (u128 &)scale = boss_Motion_getScale(&growth, joint);
    IndexedVector color;
    color.q = boss_Motion_getPosition(&growth, joint);
    setColor(scenery, color[1]);
    boss_Motion_advance(&growth);
    if (growth.ended)
        Entity_kill(this);
}

/* boss_Drag: moves the player for half a second. */
struct boss_Drag {
    u8 pad00[0x70];
    u128 velocity;          /* 0x70: units per second */
    u8 pad80[0x10];
};

/* normalize. matching device: length and result have registers of their own. */
static inline Vec normalizeCopy(u128 q)
{
    Vec square = (Vec)q;
    Vec v = (Vec)q;
    asm("" : "+j"(square), "+j"(v));
    square = lengthSquared(square);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, square, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* Hits the player inside of the dome with a power of 20. If the player is less than 100 units away from the middle, the hit also pushes
 * outwards for half a second, with 120 units per second less the distance. */
void boss_Explosion::interact()
{
    IndexedVector &size = (IndexedVector &)scale;
    FoundShapes found;
    FoundObjects_constructInSphere(&found, (u128 &)origin, size[0] * 5.0f, this, 4);
    for (s32 i = 0; i < found.count; ++i) {
        /* matching device: kept in s2. */
        register Entity *target asm("s2") = found.entries[i].object;
        if (isPlayer(target)) {
            f32 distance = __builtin_sqrtf(Vector_dot((u128 &)target->position, (u128 &)target->position));
            /* matching device: kept in s1. */
            register u128 away asm("s1") = bits(normalizeCopy(withHeight((u128 &)target->position, 0.0f)));
            s32 shape = found.entries[i].shape;
            boss_HitValues hit;
            hit.direction = (s128)away;
            hit.position = 0;
            hit.power = 20.0f;
            hit.kind = (s128)D_006C0F80;
            hit.serial = serial;
            s32 result = target->onHit(this, shape, (const Hit *)&hit) ^ 1;
            /* matching device: keep the comparison apart from the branch. */
            asm("" : "+r"(result));
            if (!result && distance < 100.0f) {
                boss_Drag *drag = (boss_Drag *)operator new(sizeof(boss_Drag));
                boss_Drag_construct(drag, target, 0, 0.5f);
                drag->velocity = times(add(away, vector(0.0f, 0.0f, 0.0f, 0.0f)), 120.0f - distance);
            }
        }
    }
}

/* ---- The shield ---------------------------------------------------------------------------------------------------------- */

const char *boss_ShildSp::getStateName(s32 state)
{
    if (state <= 0)
        return boss_ShildSp_stateNames[state];
    return 0;
}

void boss_ShildSp::onKill()
{
    boss_bossBase_releaseModels(this);
    boss_Attachment_stop(&glow);
}

void boss_ShildSp::doUpdate()
{
    boss_ShildSp_scroll += frameTime * 0.1f;
    u128 offset = vectorWords(0.0f, boss_ShildSp_scroll, 0.0f, 0.0f);
    Model_setTextureOffset(scenery, Octaword_fromText("sortOff__lambert_shield"), 0, offset);
    if (boss_ShildSp_scroll >= 1.0f)
        boss_ShildSp_scroll -= 1.0f;
    if (boss_ShildSp_scroll <= -1.0f)
        boss_ShildSp_scroll += 1.0f;
    switch (bossState) {
    case SHIELD_SHOWS:
        switch (activeStep()) {
        case 0:
            alpha.time = 0.5f;
            alpha.target = 1.0f;
            alpha.speed = (alpha.target - alpha.value) / alpha.time;
            boss_bossBase_advance(this, BOSS_STEP);
            break;
        case 1:
            boss_bossBase_advance(this, BOSS_STEP);
            stepDelay = 0.5f;
            break;
        case 2:
            break;
        }
        break;
    case SHIELD_ENDS:
        boss_ShildSp_stateVanish(this);
        break;
    }
    setColor(scenery, alpha.value);
}

void boss_ShildSp::doPreDraw()
{
    boss_Effect_setMatrix(&glow, getWorldMatrix());
}

extern "C" void boss_ShildSp_stateVanish(boss_ShildSp *self)
{
    switch (self->activeStep()) {
    case 0:
        self->alpha.target = 0.0f;
        self->alpha.time = 0.2f;
        self->alpha.speed = -self->alpha.value / 0.2f;
        boss_Attachment_stop(&self->glow);
        nextStep(self);
        self->stepDelay = 0.5f;
        return;
    case 1:
        nextStep(self);
        Entity_kill(self);
        return;
    case 2:
        return;
    }
}

/* Where the point "shild" of the boss is; in the middle of the world while there is no boss. */
WorldMatrix boss_ShildSp::getWorldMatrix()
{
    static const ShortName shieldPoint = {"shild"};
    WorldMatrix place = unitWorld();
    Entity *boss = findByName("Specter");
    if (boss)
        boss->getMatrix((u128 &)shieldPoint, (Matrix *)&place);
    return place;
}

/* ---- The doubles --------------------------------------------------------------------------------------------------------- */

extern "C" {

static inline void startEffect(boss_Effect *effect, boss_bossBase *owner, const char *name)
{
    boss_Effect_init(effect, owner, name, 0, 0x80);
    boss_Attachment_start(effect);
    boss_Attachment_setStopsWithIt(effect, 1);
}

/* Only the effect at the chair shows which one is real. */
void boss_FakeSpecter_initEffects(boss_FakeSpecter *self)
{
    if (self->isReal)
        startEffect(&self->chairEffect, self, "fx_sp2_chair1_m");
    else
        startEffect(&self->chairEffect, self, "fx_sp2_chair2_m");
    boss_Effect_init(&self->muzzle, self, "fx_sp2_beam2_m", 8, 8);
    boss_Attachment_setNode(&self->muzzle, "mark_sp_handR");
    boss_Effect_init(&self->vanishing, self, "fx_sp2_warp2_m", 0, 0x10);
    boss_Sound_init(&self->voiceHit, self, "spe_vo_miyabutta", 1);
    boss_Sound_init(&self->voiceMissed, self, "spe_vo_hazure", 1);
    boss_Sound_init(&self->voiceLaugh, self, "spe_vo_hahaha", 1);
    self->voiceHit.replaces = true;
    self->voiceLaugh.replaces = true;
    boss_Sound_init(&self->shotSound, self, "COM3_Rifle_Shoot", 0);
}

}

const char *boss_FakeSpecter::getStateName(s32 state)
{
    if (state <= 0)
        return boss_FakeSpecter_stateNames[state];
    return 0;
}

/* Every hit makes a double vanish, except for the bullets of the others. The real one passes the hit on to the boss, without a shape,
 * and vanishes only if it counts there. In the Japanese version it always vanishes, and the boss gets the shape. */
s32 boss_FakeSpecter::onHit(Entity *source, s32 shape, const Hit *hit)
{
    /* matching device: the result in t5. */
    register s32 handled asm("t5");
    s32 alive = boss_isPlayerAlive();
    handled = 0;
    if (alive && isAlive(this)) {
        Octaword bullet = Octaword_fromText("space3Way");
        bool own = hasName(source, bullet);
        handled = 0;
        if (!own && bossState != FAKE_VANISHES) {
#ifdef VERSION_SCPS_15096
            boss_bossBase_setState(this, FAKE_VANISHES, true);
            if (isReal) {
                entities_find(Octaword_fromText("Specter"))->onHit(source, shape, hit);
                boss_Attachment_start(&voiceHit);
            } else {
                boss_Attachment_start(&voiceMissed);
            }
#else
            if (isReal) {
                s32 result = entities_find(Octaword_fromText("Specter"))->onHit(source, -1, hit) ^ 1;
                if (!result) {
                    boss_Attachment_start(&voiceHit);
                    boss_bossBase_setState(this, FAKE_VANISHES, true);
                }
            } else {
                boss_Attachment_start(&voiceMissed);
                boss_bossBase_setState(this, FAKE_VANISHES, true);
            }
#endif
            handled = 1;
        }
    }
    return handled;
}

void boss_FakeSpecter::onKill()
{
    boss_bossBase_releaseModels(this);
    delete chair;
    chair = 0;
}

inline boss_FakeSpecter::~boss_FakeSpecter() throw()
{
    Entity_kill(this);
}

void boss_FakeSpecter::doUpdate()
{
    if (!boss_Specter_stopsHelpers) {
        if (chair)
            boss_Puppet_update(chair);
        switch (bossState) {
        case FAKE_ATTACKS:
            boss_FakeSpecter_stateAttack(this);
            break;
        case FAKE_VANISHES:
            boss_FakeSpecter_stateVanish(this);
            break;
        case FAKE_IS_DONE:
            break;
        }
        (u128 &)direction = boss_getDirectionToPlayer((u128 &)origin);
    }
}

void boss_FakeSpecter::doPreDraw()
{
    Puppet_setPosition(chair, &(u128 &)origin);
    Puppet_setDirection(model, (u128 &)direction);
    Puppet_setDirection(chair, (u128 &)direction);
    model->scale = (u128 &)scale;
    boss_Puppet *seat = chair;
    seat->scale = (u128 &)scale;
    {
        WorldMatrix place = getWorldMatrix();
        seat->matrix = place;
    }
    boss_Puppet_placeModel(chair);
    if (chair)
        boss_Effect_setMatrix(&chairEffect, boss_getPointMatrix(boss_Puppet_getModel(chair), "mark_chair"));
}

extern "C" {

static inline void shoot(boss_FakeSpecter *self, Octaword &name, u128 from, const u128 &towards)
{
    Bullet_create(writeName(&name, "space3Way"), "space3Way", from, towards, self);
}

/* Takes aim for two seconds and shoots three bullets, one straight on and two a fifth of a radian to the sides; volleys times. */
void boss_FakeSpecter_stateAttack(boss_FakeSpecter *self)
{
    /* matching device: names with places of their own on the stack, and two matrices that change their parts. */
    Octaword unused0, first;
    PlaceMatrix a, b;
    Octaword unused1, second, unused2, third;
    s32 step = self->activeStep();
    switch (step) {
    case 0:
        boss_Puppet_play(self->model, "TriAttack2");
        boss_Puppet_play(self->chair, "TriAttack2");
        boss_Attachment_start(&self->muzzle);
        boss_Attachment_start(&self->unknown_4C0);
        nextStep(self);
        self->stepDelay = 2.0f;
        break;
    case 1: {
        /* matching device: two registers stay taken, so that step goes to the stack. */
        register s32 taken1 asm("s6");
        register s32 taken2 asm("s7");
        asm volatile("" : "=r"(taken1), "=r"(taken2));
        u128 own = (u128 &)self->origin;
        u128 up = simd_Vector_make(0.0f, 10.0f, 0.0f, 0.0f);
        u128 from = (u128)__builtin_mips5900_vadd(15, (Vec)own, (Vec)up, (Vec)up);
        shoot(self, first, from, (u128 &)self->direction);
        turnInPlace(a, b, 0.2f);
        u128 towards = multiplyMatrixVector((WorldMatrix *)&a, (u128 &)self->direction);
        shoot(self, second, from, towards);
        turnInPlace(b, a, -0.2f);
        towards = multiplyMatrixVector((WorldMatrix *)&b, (u128 &)self->direction);
        shoot(self, third, from, towards);
        boss_Attachment_start(&self->shotSound);
        nextStep(self);
        self->awaitedMotion = "TriAttack3";
        self->awaitsMotion = step; /* matching device: step is 1 here, the value of true */
        break;
    }
    case 2:
        if (--self->volleys > 0) {
            boss_bossBase_setStep(self, 0);
        } else {
            boss_Puppet_play(self->model, "TriAttack4");
            boss_Puppet_play(self->chair, "TriAttack4");
            boss_bossBase_setState(self, FAKE_IS_DONE, true);
        }
        break;
    }
}

/* The real one is gone at once, the others burst first. */
void boss_FakeSpecter_stateVanish(boss_FakeSpecter *self)
{
    switch (self->activeStep()) {
    case 1:
        hide(self);
        nextStep(self);
        self->stepDelay = 3.5f;
        return;
    case 0:
        if (self->isReal == true) {
            hide(self);
        } else {
            boss_Attachment_start(&self->vanishing);
            boss_Effect_setPosition(&self->vanishing, (u128 &)self->origin);
        }
        boss_Attachment_stop(&self->chairEffect);
        boss_Attachment_stop(&self->unknown_220);
        boss_Attachment_stop(&self->muzzle);
        nextStep(self);
        self->stepDelay = 0.4f;
        return;
    case 2:
        Entity_kill(self);
        return;
    }
}

}

/* ---- The missile --------------------------------------------------------------------------------------------------------- */

/* Explodes at everything within 3 units, except for the boss. */
void boss_MissileSpecter::interact()
{
    Octaword name;
    FoundShapes found;
    FoundObjects_constructInSphere(&found, (u128 &)origin, 3.0f, entities_find(writeName(&name, "Specter")), 4);
    if (*(bool *)found.pad) {
        boss_Attachment_start(&hitSound);
        Exploade_create(writeName(&name, "MissileExp"), "spc_missile", (u128 &)origin, vector(0.0f, 1.0f, 0.0f, 0.0f), boss);
        Entity_kill(this);
    }
}

const char *boss_MissileSpecter::getStateName(s32 state)
{
    if (state <= 0)
        return boss_MissileSpecter_stateNames[state];
    return 0;
}

static inline void removeFromScene(SceneryModel *const &model)
{
    Octaword name;
    void *scenes = getSceneManager();
    Scene_deleteModel(SceneManager_find(scenes, writeName(&name, "default")), model);
}

void boss_MissileSpecter::onKill()
{
    boss_bossBase_releaseModels(this);
    removeFromScene(innerMark);
    removeFromScene(outerMark);
    innerMark = 0;
    outerMark = 0;
}

inline boss_MissileSpecter::~boss_MissileSpecter() throw()
{
    Entity_kill(this);
}

void boss_MissileSpecter::doUpdate()
{
    switch (bossState) {
    case 0:
        break;
    case 1:
        return;
    case MISSILE_RISES:
        boss_MissileSpecter_stateRise(this);
        break;
    case MISSILE_FALLS:
        boss_MissileSpecter_stateFall(this);
        break;
    }
}

/* The square root. matching device: it begins after the vector is ready, with two empty instructions before it. */
static inline f32 rootAfter(f32 x, Vec ready)
{
    f32 r;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x), "j"(ready));
    return r;
}

/* Turned so that its axis Y looks along direction: the shortest rotation, as a quaternion. */
WorldMatrix boss_MissileSpecter::getWorldMatrix()
{
    WorldMatrix place, temporary, rotation;
    f32 one = 1.0f;
    u128 position = (u128 &)origin;
    Matrix_construct(&temporary);
    place = *(WorldMatrix *)Matrix_makeTranslation((PlaceMatrix *)&temporary, (Vec)position);
    u128 axis = vector(0.0f, one, 0.0f, 0.0f);
    u128 towards = (u128 &)direction;
    f32 cosine = Vector_dot(axis, towards) + one;
    Vec a = (Vec)axis, b = (Vec)towards;
    Vec product = __builtin_mips5900_vopmula(a, b);
    f32 doubled = cosine + cosine;
    /* matching device: wait for the number and the vector together. */
    asm("" : "+j"(b) : "f"(doubled));
    Vec normal = __builtin_mips5900_vopmsub(product, b, a);
    f32 root = rootAfter(doubled, normal);
    u128 quaternion = simd_withW(bits(times(normal, one / root)), root * 0.5f);
    Matrix_construct(&rotation);
    temporary = *Matrix_fromQuaternion(&rotation, (Vec)quaternion);
    return multiplyMatrices(place, temporary);
}

/* Moves the missile on along its curve; true at its end. */
static inline __attribute__((always_inline)) u8 followCurve(boss_MissileSpecter *self, f32 share)
{
    boss_Curve *curve = &self->curve;
    Curve_move(curve, self->speed * share);
    u128 *place = &(u128 &)self->origin;
    s32 known = self->curve.flags & 1;
    /* matching device: keep the byte conversion of the bit. */
    asm("" : "+r"(known));
    u128 point = ((u8)known ? self->curve.point : Curve_calculatePoint(curve));
    s32 tangentKnown = self->curve.flags & 2;
    *place = point;
    u128 *direction = &(u128 &)self->direction;
    u128 tangent = (tangentKnown ? self->curve.tangent : Curve_calculateTangent(curve));
    Vec towards = normalize((Vec)tangent);
    *direction = bitsOf(towards);
    self->speed += self->acceleration * self->frameTime;
    return self->curve.t >= 1.0f;
}

/* matching device: made anew at each use, so that the pairs of zeros can be shared. */
static inline __attribute__((always_inline)) u128 vertical(f32 y)
{
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    return (u128)m2c_ee_ppacw(zw, xy);
}

extern "C" {

/* Up: riseFirstSpeed at the beginning, riseAccelerator more in each second. */
void boss_MissileSpecter_stateRise(boss_MissileSpecter *self)
{
    switch (self->activeStep()) {
    case 0: {
        boss_bossBase_advance(self, BOSS_STEP);
        f32 first = self->riseFirstSpeed;
        f32 gravity = self->riseGravity;
        f32 accelerator = self->riseAccelerator;
        self->unknown_130 = vertical(first);
        self->unknown_140 = vertical(accelerator - gravity);
        (u128 &)self->direction = vertical(1.0f);
        self->speed = first;
        self->acceleration = accelerator;
        self->unknown_230 = 0.0f;
        break;
    }
    case 1:
        if (followCurve(self, 0.1f))
            boss_bossBase_setState(self, MISSILE_FALLS, true);
        break;
    case 2:
        break;
    }
}

/* Down to its target in a high arc, and explodes there. The marks on the floor show the place. */
void boss_MissileSpecter_stateFall(boss_MissileSpecter *self)
{
    switch (self->activeStep()) {
    case 0: {
        (*(IndexedVector *)&self->target)[1] = 0.0f;
        boss_bossBase_advance(self, BOSS_STEP);
        f32 change = self->downAccelerator - self->downGravity;
        self->unknown_130 = vertical(0.0f);
        self->unknown_140 = vertical(change);
        (u128 &)self->direction = vertical(-1.0f);
        self->innerMark->visible = true;
        self->outerMark->visible = true;
        self->markSize = 4.0f;
        self->markAngle = 0.0f;
        self->unknown_168 = 1.0f;
        Vec up = (Vec)vertical(600.0f);
        u128 start = (u128 &)self->origin;
        Vec end = (Vec)self->target;
        Vec top = add(times(add((Vec)start, end), 0.5f), up);
        Vec launch = add((Vec)start, times((Vec)(u128 &)self->direction, 20.0f));
        Curve_setFourPoints(&self->curve, start, launch, top, end, 0);
        break;
    }
    case 1:
        self->markSize -= self->frameTime;
        self->markAngle += 2.0f * self->frameTime;
        if (self->markSize <= 2.0f)
            self->markSize = 2.0f;
        if (followCurve(self, 0.1f)) {
            boss_Attachment_start(&self->hitSound);
            /* matching device: the direction upwards is packed from t6 and t7 across the call for the name. */
            register s32 one asm("t6") = 0x3F800000;
            register s32 zero asm("t7") = 0;
            s128 xy = m2c_ee_ppacw_bits(one, zero);
            s128 zw = m2c_ee_ppacw_bits(zero, zero);
            u128 up = (u128)m2c_ee_ppacw(zw, xy);
            /* matching device: the name has the second place on the stack. */
            Octaword name[2];
            Exploade_create(writeName(&name[1], "MissileExp"), "spc_missile", (u128 &)self->origin, up, self->boss);
            Entity_kill(self);
        }
        break;
    case 2:
        break;
    }
}

}
