/*
 * Goliac2, the fight against the large robot on the pillar: it climbs with the flying turtle in its hand. The manager, the demo at the
 * beginning, the robot with its keys, lasers, missiles and shots, and the turtle. The header says what the classes are;
 * docs/game/bosses.md describes the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/goliac2.h"
#include "game/bosses/goliac2_local.h"

extern "C" {
extern boss_MotionEntry boss_Goliac2_motions[6], boss_Goliac2_pillarMotions[4], boss_StartDemo_turtleMotions[1];
extern const char *boss_Goliac2_effectNames[28], *boss_StartDemo_cameraMotions[3];
extern const char *const boss_WeakPointGoli2_palettes[2];
extern const char *const boss_StreamManagerGA2_stateNames[1], *const boss_FlyingTatol_stateNames[3];
extern const char *const boss_CameraCtrl_stateNames[1], *const boss_Goliac2_stateNames[10], *const boss_StartDemo_stateNames[1];
extern const char *const boss_WeakPointGoli2_stateNames[1], *const boss_MissileGoli2_stateNames[1];
extern const char *const boss_LaserGoli2_stateNames[3];

/* From the space of the stage, in which the pillar rests, to the world, in which the turtle rests, and back. */
extern StageMatrix boss_Goliac2_stageToWorld, boss_Goliac2_worldToStage;

/* boss_Goliac2_runTimeline changes these during the fight. */
extern u128 boss_Goliac2_bulletAimOffset; /* added to the place that the bullets fly to */
extern f32 boss_Goliac2_bulletMinCosine; /* they turn only while the cosine of the angle to the player is above this */
extern s32 D_0072DDA4;                  /* 1 from second 108 on; nobody reads it */
extern s32 boss_Goliac2_missilesLeftOut; /* how many fields of the grid get no missile: 3, in the last state 4 */

extern bool BulletEntity_Goliac2_hasPlayedShot; /* the first shot of a frame plays the sound, the others are silent */
extern bool boss_Goliac2_hasSpokenGrip, boss_Goliac2_hasSpokenRight;
extern f32 boss_Goliac2_textureScroll;  /* -1 to 1 */
extern f32 boss_Goliac2_lastMotionTime; /* seconds */
}

/* ---- Manager and motions ------------------------------------------------------------------------------------------------ */

BulletEntity_Goliac2 *BulletEntity_Goliac2_create(const Octaword &name, const char *kind, u128 point, u128 towards, Entity *source)
{
    return new BulletEntity_Goliac2(name, kind, point, towards, source);
}

boss_ManagerGoliac2 *boss_ManagerGoliac2_create(const Octaword &name)
{
    return new boss_ManagerGoliac2(name);
}

/* Fills the tables of motions at the start of the program and makes the two matrices. In the original the compiler makes this from the
 * tables. */
extern "C" void boss_Goliac2_staticInit(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        boss_MotionEntry *robot = boss_Goliac2_motions;
        boss_MotionEntry *pillar = boss_Goliac2_pillarMotions;
        boss_MotionEntry *turtle = boss_StartDemo_turtleMotions;

        SET_MOTION(robot[0], "Rize", "bos_ga1_nobori1_m", true);
        SET_MOTION(robot[1], "Catch", "bos_ga1_nobori2_m", false);
        SET_MOTION(robot[2], "RightDown", "bos_ga1_nobori3_m", false);
        SET_MOTION_THEN(robot[3], "LeftDown", "bos_ga1_nobori4_m", "Rize2");
        SET_MOTION(robot[4], "Rize2", "bos_ga1_nobori5_m", true);
        SET_MOTION(robot[5], "Demo", "bos_ga1_nobori1_m", true);

        SET_MOTION(pillar[0], "Rize", "sp1_b_hasira_move1_m", true);
        SET_MOTION(pillar[1], "Rize2", "sp1_b_hasira_move2_m", false);
        SET_MOTION(pillar[2], "Rize3", "sp1_b_hasira_move3_m", true);
        SET_MOTION(pillar[3], "Demo", "sp1_b_hasira_move3_m", true);

        SET_MOTION(turtle[0], "Demo", "dem_sp1_a_tatol1_m", false);

        Matrix_construct(&boss_Goliac2_stageToWorld);
        Matrix_construct(&boss_Goliac2_worldToStage);
        /* matching device: keep the last call a normal call, not a jump. */
        asm("");
    }
}

extern "C" void boss_Goliac2_globalInit()
{
    boss_Goliac2_staticInit(1, 0xFFFF);
}

/* When the player starts this stage again, the fight begins without the demo. */
inline boss_ManagerGoliac2::boss_ManagerGoliac2(const Octaword &name) : boss_Manager(name)
{
    boss_createCamerasGoliac2();
    boss_switchCamera("CtrlCam", 0.0f);
    if (gameMode_isTimeAttack()) {
        boss = new boss_Goliac2(GOLIAC2_IDLE);
        new boss_FlyingTatol;
        SceneCamera_setLens(D_0064943C, 60.0f, 0.1f, 16000.0f);
    } else {
        new boss_StartDemo;
    }
    boss_debugMenu_setEffects(boss_Goliac2_effectNames, 28);
    boss_setEnemiesAllowed(0);
}

/* ---- The shots of the cannons: constructor ------------------------------------------------------------------------------ */

/* WorldMatrix once more. matching device: only an array, copied as one piece. */
struct PlainMatrix {
    u128 row[4];
};

/* Vectors of a bullet as 128-bit numbers. */
static inline s128 withFourth(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* Whether half of a name is empty. */
static inline s32 isHalfEmpty(s128 half)
{
    u64 different = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(half, 0));
    s32 same;
    /* matching device: test all four words with one comparison. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(different));
    return same;
}

/* The same with a branch. */
static inline s64 isFirstHalfEmpty(s128 half)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(half, 0));
    u64 different;
    /* matching device: keep the inversion apart, so that a store can stand beside the branch. */
    asm("nor %0,$0,%1" : "=r"(different) : "r"(bits));
    s64 same = 0;
    if (different == 0) {
        same = 1;
        bits = 0; /* matching device: the second half is tested after the first one. */
    }
    return same;
}

/* matching device: Octaword as bytes, so that copying it does not wait for the vectors of the caller. */
struct ByteName {
    char text[32];
    m2c_ee_v4si &lo() { return *(m2c_ee_v4si *)&text[0]; }
    m2c_ee_v4si &hi() { return *(m2c_ee_v4si *)&text[16]; }
    const m2c_ee_v4si &lo() const { return *(const m2c_ee_v4si *)&text[0]; }
    const m2c_ee_v4si &hi() const { return *(const m2c_ee_v4si *)&text[16]; }
    bool isEmpty() const { return isFirstHalfEmpty((s128)lo()) && isHalfEmpty((s128)hi()); }
    void clear()
    {
        lo() = (m2c_ee_v4si)(s128)0;
        hi() = (m2c_ee_v4si)(s128)0;
    }
} __attribute__((aligned(16)));

static inline bool hasNoModel(const BulletParams *params)
{
    const ByteName &model = (const ByteName &)params->model;
    return isHalfEmpty((s128)model.lo()) && isHalfEmpty((s128)model.hi());
}

/* matching device: EffectReference that can be copied as one word. */
struct EffectPlace {
    union {
        EffectReference reference;
        s32 word;
    };
} __attribute__((aligned(16)));

extern "C" {
s32 ExdbBulletParam_getTypeName();                    /* the type of w_bullet.exdb */
BulletParams *ExdbBulletParam_findRow(s32 table, ByteName *kind); /* the row with this name */
void writeByteName(ByteName *out, const char *text) asm("Octaword_fromText");
s32 sound_playAt(const ByteName *sound, s128 position, s32, s32, u8, s32, u8, f32 volume); /* plays a sound */
/* fills a matrix from a direction and a position */
void Matrix_fromYAxis(void *out, u128 direction, u128 position);
void EffectPlacement_setMatrix(void *effect, const void *matrix); /* moves a running effect there */
PlainMatrix *multiplyInto(PlainMatrix *out, const PlainMatrix *left, const PlainMatrix *right) asm("Matrix_multiply");
void writeDirectionMatrix(PlainMatrix *out, u128 direction) asm("boss_makeLookMatrix");
PlainMatrix *writeScaling(PlainMatrix *out, u128 factors) asm("matrix_setScaling");
SceneryModel *putIntoScene(void *scene, const ByteName *object, const PlainMatrix *matrix, s32 mode) asm("Scene_createModel");
void *findScene(void *scenes, ByteName *name) asm("SceneManager_find");
void *startEffect(EffectReference *out, ByteName *name, u128 position, u128 scale, u128 direction) asm("effects_playAlong");
u128 quaternionOf(Vec axis, f32 w) asm("simd_withW");
}

/* The shortest turn from one direction to another, as a quaternion. */
static inline u128 turnTo(Vec from, Vec to)
{
    f32 cosine = firstOf(dotProduct(from, to));
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(from, to), to, from);
    f32 s = __builtin_sqrtf((cosine + 1.0f) * 2.0f);
    return quaternionOf(__builtin_mips5900_vmulf(15, axis, 1.0f / s, axis), s * 0.5f);
}

/* Starts an effect of the table, if it has a name. matching device: all names and places are those of the constructor. */
static inline __attribute__((always_inline)) void startEffectAt(EffectPlace &out, EffectPlace &temporary, ByteName &name, ByteName &argument,
                                                              const ByteName &effect, u128 position, u128 direction)
{
    name = effect;
    argument.clear();
    if (name.isEmpty()) {
        out.reference.generation = out.reference.number = -1;
    } else {
        argument = name;
        u128 size = simd_Vector_make(1.0f, 1.0f, 1.0f, 0.0f);
        startEffect(&temporary.reference, &argument, position, size, direction);
        out.word = temporary.word;
    }
}

/* matching device: writes the matrix into two given places. */
static inline void setTranslation(PlainMatrix &m, PlainMatrix &temporary, u128 position)
{
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    s128 zero = 0;
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)vuUnitW)), zero);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[0] = temporary.row[0] = x;
    m.row[1] = temporary.row[1] = y;
    m.row[2] = temporary.row[2] = z;
    *(Vec *)&m.row[3] = *(Vec *)&temporary.row[3] = w;
}

static inline void setRotationAboutY(PlainMatrix &m, PlainMatrix &temporary, f32 radians)
{
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = simd_Vector_make(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = temporary.row[0] = x;
    m.row[1] = temporary.row[1] = y;
    m.row[2] = temporary.row[2] = z;
    m.row[3] = temporary.row[3] = w;
}

/* point and towards are in the world. kind is the row of w_bullet.exdb that says how the bullet looks and flies. */
inline BulletEntity_Goliac2::BulletEntity_Goliac2(const Octaword &entityName, const char *kind, u128 point, u128 towards, Entity *owner)
    : Entity("Bullet", 0x130, entityName, ENTITY_SHOT)
{
    ByteName argument;
    PlainMatrix result, turned, placed, inWorld, translation, facing, spin, scale, temporary;
    ByteName text;
    EffectPlace first, second;
    s32 silent;

    link.shot = 0;
    link.params = 0;
    link.event = 0;
    link.target = 0;
    link.listener = 0;
    source = owner;
    u64 number = nextSerial();
    serial = number;
    trail.generation = trail.number = -1;

    s32 table = configPool_findTable("w_bullet.exdb", ExdbBulletParam_getTypeName());
    writeByteName(&argument, kind);
    params = ExdbBulletParam_findRow(table, &argument);
    ownParams = 0;
    Vec stagePoint = transform(boss_Goliac2_worldToStage, (Vec)point);
    Vec stageDirection = transform(boss_Goliac2_worldToStage, (Vec)towards);
    s128 p = (s128)stagePoint;
    s128 v = (s128)stageDirection;
    Vec random = (Vec)randomDirectionInSpace();
    (s128 &)previous = (s128 &)location = p;
    Vec beside = __builtin_mips5900_vmulf(15, random, 15.0f, random);
    aimOffset = (simd::Vector)withFourth((s128)beside, 0.0f);
    Vec face = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    face = __builtin_mips5900_vaddbc(11, face, face, 2, face);
    face = __builtin_mips5900_vaddbc(15, face, face, 4, face);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, face, 1));
    face = __builtin_mips5900_vmulf(15, (Vec)v, inverse, face);
    f32 speed = params->speed;
    angle = 0.0f;
    timeLeft = params->lifetime;
    direction = face;
    velocity = __builtin_mips5900_vmulf(15, face, speed, face);
    Vec forward = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
    orientation = (simd::Vector)turnTo(forward, face);
    (s128 &)position = p;

    argument.clear();
    if (hasNoModel(params)) {
        model = 0;
    } else {
        /* the same matrix as in preDraw */
        u128 here = (u128)location;
        Matrix_construct(&facing);
        setTranslation(translation, facing, here);
        Matrix_construct(&inWorld);
        multiplyInto(&inWorld, (const PlainMatrix *)&boss_Goliac2_stageToWorld, &translation);
        writeDirectionMatrix(&facing, (u128)direction);
        Matrix_construct(&placed);
        multiplyInto(&placed, &inWorld, &facing);
        f32 radians = angle;
        Matrix_construct(&scale);
        setRotationAboutY(spin, scale, radians);
        Matrix_construct(&turned);
        multiplyInto(&turned, &placed, &spin);
        f32 factor = params->scale;
        Matrix_construct(&temporary);
        scale = *writeScaling(&temporary, simd_Vector_make(factor, factor, factor, 0.0f));
        Matrix_construct(&result);
        multiplyInto(&result, &turned, &scale);
        void *scenes = getSceneManager();
        writeByteName(&text, "default");
        model = putIntoScene(findScene(scenes, &text), (const ByteName *)&params->model, &result, 0);
    }

    /* matching device: hand over the place of the first effect in s0. */
    register u128 place asm("s0") = (u128 &)location;
    u128 heading = (u128 &)direction;
    startEffectAt(first, second, text, argument, (const ByteName &)params->startEffect, place, heading);
    if (!BulletEntity_Goliac2_hasPlayedShot) {
        s128 here = (s128)location;
        text = (const ByteName &)params->startSound;
        argument.clear();
        if (text.isEmpty()) {
            /* matching device: prepare the 0 before the place for the result. */
            register s32 none asm("a1") = 0;
            SoundHandle_construct(&silent, none);
        } else {
            sound_playAt(&text, here, 64, 64, 0, 0, 0, 1.0f);
        }
        BulletEntity_Goliac2_hasPlayedShot = true;
    }
    EffectReference *handle = &trail;
    startEffectAt(second, first, text, argument, (const ByteName &)params->trailEffect, (u128)location, (u128 &)direction);
    *handle = second.reference;
    if (EffectHandle_isAlive(handle)) {
        Matrix_construct(&temporary);
        Matrix_fromYAxis(&temporary, (u128)direction, (u128)location);
        EffectPlacement_setMatrix(EffectHandle_placement(handle), &temporary);
    }
    hitTest = 0;
    hitWall = false;
    active = true;
}


/* The number of a sound: 0 if none plays. */
extern "C" void SoundHandle_construct(s32 *self, s32 number)
{
    *self = number;
}

/* Writes a matrix that makes something larger, by a factor for each axis. */
WorldMatrix *matrix_setScaling(WorldMatrix *out, u128 factors)
{
    Vec v = (Vec)factors;
    Vec *row = (Vec *)out;
    row[2] = __builtin_mips5900_vsub(11, v, v, v);
    row[0] = __builtin_mips5900_vsub(14, v, v, v);
    row[1] = __builtin_mips5900_vsub(13, v, v, v);
    row[3] = vuUnitW;
    return out;
}


/* ---- The turtle and the demo: constructors ------------------------------------------------------------------------------ */

inline boss_FlyingTatol::boss_FlyingTatol()
    : boss_bossBase(nameOf(Octaword_fromText("FlyingTatol")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    boss_FlyingTatol_initEffects(this);
    scenery = boss_bossBase_createScenery(this, "default", "vhc_fts");
    floor = boss_bossBase_createScenery(this, "default", "vhc_fts_cube");
    unknown_79 = true;
    entersShapes = true;
    (u128 &)origin = vector(0.0f, 0.0f, 0.0f, 0.0f);
    hero = boss_bossBase_createScenery(this, "default", boss_getHeroVehicle());
    boss_Effect_setMatrix(&burner[0], boss_getPointMatrix(scenery, "mark_legL1"));
    boss_Effect_setMatrix(&burner[1], boss_getPointMatrix(scenery, "mark_legR1"));
    boss_Effect_setMatrix(&burner[2], boss_getPointMatrix(scenery, "mark_legL2"));
    boss_Effect_setMatrix(&burner[3], boss_getPointMatrix(scenery, "mark_legR2"));
}

/* matching device: the owner gives the place for the name, and the position is worked out before it. */
inline boss_CameraCtrl::boss_CameraCtrl(Octaword &name, u128 position)
    : boss_bossBase(nameOf(writeName(&name, "CameraCtrl")), position, ENTITY_BOSS)
{
    motion = new boss_Motion("sp1_b_ttl_cam_1");
    rootTrack = boss_Motion_findTrack(motion, "jnt_root");
    eyeTrack = boss_Motion_findTrack(motion, "CAM_sp1_b_1");
    targetTrack = boss_Motion_findTrack(motion, "AIM_sp1_b_1");
    sway = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    loopEnd = loopStart = NEVER;
    hasBegun = false;
}

inline boss_StreamManagerGA2::boss_StreamManagerGA2(boss_Goliac2 *owner, Octaword &name, u128 position)
    : boss_bossBase(nameOf(writeName(&name, "StreamManagerGA2")), position, ENTITY_BOSS),
      lastTime(0.0f), time(0.0f)
{
    isWaiting = false;
    isPlaying = false;
    time = owner->clock->motion->time;
}

struct FingerNames {
    const char *model[3];
};

static inline void hideBrokenKey(boss_WeakPointGoli2 *key)
{
    key->damage = 50.0f;
    key->scenery->visible = 0;
}

/* startState: the state in which the fight goes on after a lost life, 0 for the beginning. The keys that are already broken then do
 * not show. */
inline boss_Goliac2::boss_Goliac2(s32 startState)
    : boss_bossBase(nameOf(Octaword_fromText("Goliac2")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), laserTimes(this),
      missileTimes(this), returnShotTimes(this)
{
    Octaword speechName, name;
    bool on = true;     /* matching device: in a register of its own from here on */
    enemyInterval = 3.0f;
    enemyLimit = 2;
    clock = new boss_CameraCtrl(name, simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f));
    model = new boss_Puppet(this, writeName(&name, "bos_ga1_model"), boss_Goliac2_motions, 6);
    boss_Puppet_play(model, "Rize");
    Puppet_addShapes(model, writeName(&name, "bos_ga1_model"));
    Puppet_addCollision(model, writeName(&name, "bos_ga1_model"));
    pillar = new boss_Puppet(this, writeName(&name, "sp1_b_hasira"), boss_Goliac2_pillarMotions, 4);
    pillar->fadeSeconds() = 0.0f;
    boss_Puppet_play(pillar, "Rize");
    ((boss_Puppet *)model)->unknown_176() = false;
    pillar->unknown_176() = false;
    boss_Goliac2_initEffects(this);
    leftKey = new boss_WeakPointGoli2(this, "mark_zenmaiL");
    rightKey = new boss_WeakPointGoli2(this, "mark_zenmaiR");
    backKey = new boss_WeakPointGoli2(this, "mark_hip_zenmai");
    entersShapes = on;
    unknown_79 = on;
    armMotion = new boss_Motion("atk_cube1");
    armMotionStart = 0.0f;
    for (s32 i = 0; i < 6; i++)
        lasers[i] = 0;
    boss_pushPlayerTo(vector(0.0f, 14.0f, 0.0f, 0.0f));
    dropsAllMissiles = 0;
    boss_Attachment_start(&turtleSound);
    boss_StreamManagerGA2 *newSpeech = new boss_StreamManagerGA2(this, speechName, simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f));
    speech = newSpeech;
    FingerNames fingerNames = {{"bos_ga1_finger1", "bos_ga1_finger2", "bos_ga1_finger2"}};
    /* matching device: naming a field that is never written keeps newSpeech in use beyond the store above. */
    asm("" : "=m"(newSpeech->unknown_138));
    for (s32 i = 0; i < 3; i++) {
        SceneryModel *finger = boss_bossBase_createScenery(this, "default", fingerNames.model[i]);
        /* matching device: fingerModels[i], with the address worked out in each round. */
        *(void **)((u8 *)this + 0x164 + i * 4) = finger;
        flash[i].skeleton = finger;
    }
    if (startState)
        boss_bossBase_setState(this, startState, true);
    else
        boss_bossBase_setState(this, GOLIAC2_START, true);
    lastTime = 0.0f;
    enemyTime = 0.0f;
    if (startState >= GOLIAC2_RIGHT_END)
        hideBrokenKey(rightKey);
    if (startState >= GOLIAC2_LEFT_END)
        hideBrokenKey(leftKey);
    if (startState >= GOLIAC2_BACK_END)
        hideBrokenKey(backKey);
}

inline boss_StartDemo::boss_StartDemo()
    : boss_bossBase(nameOf(Octaword_fromText("StartDemo")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    robot = 0;
    pillar = 0;
    hero = 0;
    camera = 0;
    boss_StartDemo_initEffects(this);
    camera = new boss_Util_MotionCamera(boss_StartDemo_cameraMotions, 3, "sp1_a_demo1CAM");
    boss_switchCamera("CtrlCam", 0.0f);
    model = new boss_Puppet(this, Octaword_fromText("vhc_fts"), boss_StartDemo_turtleMotions, 1);
    Puppet_addShapes(model, Octaword_fromText("vhc_fts"));
    Puppet_addCollision(model, Octaword_fromText("vhc_fts"));
    boss_Puppet_play(model, "Demo");
    unknown_79 = true;
    entersShapes = true;
    floor = boss_bossBase_createScenery(this, "default", "vhc_fts_cube");
    hero = boss_bossBase_createScenery(this, "default", boss_getHeroVehicle());
}

/* ---- The shots of the cannons ------------------------------------------------------------------------------------------- */

/* Rotation about Y. matching device: the first row by the function, too. */
static inline WorldMatrix rotationY(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = simd_Vector_make(cosine, 0.0f, -sine, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(sine, 0.0f, cosine, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

static inline WorldMatrix scalingBy(f32 factor)
{
    WorldMatrix m;
    Matrix_construct(&m);
    return WorldMatrix(*matrix_setScaling(&m, simd_Vector_make(factor, factor, factor, 0.0f)));
}

/* The model stands in the world, turned to its direction and spinning around it. */
void BulletEntity_Goliac2::preDraw()
{
    position = location;
    if (model) {
        WorldMatrix matrix = (WorldMatrix &)boss_Goliac2_stageToWorld * rowMatrix((Vec)(u128)location) * boss_makeLookMatrix(direction)
            * rotationY(angle) * scalingBy(params->scale);
        Model_setMatrix(model, matrix);
    }
    BulletEntity_Goliac2_hasPlayedShot = false;
}

/* Whether two halves of a name are the same. matching device: the 64-bit result is read by its low word in t7. */
static inline s32 sameHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 packed = m2c_ee_ppach(0, (s128)mask);
    s64 differs;
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(packed));
    register s64 wide asm("t7") = differs == 0;
    register s32 flag asm("t7");
    return flag;
}

/* Octaword that begins empty. matching device: the first word can be named on its own. */
struct ShotName {
    union {
        s128 lo;
        s32 firstWord;
    };
    s128 hi;
    ShotName() : lo(0), hi(0) {}
    bool operator==(const ShotName &other) const { return sameHalf(lo, other.lo) && sameHalf(hi, other.hi); }
};

/* EffectReference with constructors. */
struct ShotEffect {
    s16 number, generation;
    ShotEffect() {}
    ShotEffect(s32 i) : number(i), generation(i) {}
    inline ShotEffect(ShotName name, u128 position, u128 scale, u128 direction);
};

extern "C" void startShotEffect(ShotEffect *out, ShotName *name, u128 position, Vec scale, u128 direction) asm("effects_playAlong");
extern "C" s32 playShotSound(const ShotName *sound, u128 position, s32, s32, s32, s32, s32, f32 volume) asm("sound_playAt");

static inline ShotEffect createEffect(ShotName name, u128 position, u128 scale, u128 direction)
{
    ShotEffect effect;
    startShotEffect(&effect, &name, position, (Vec)scale, direction);
    return effect;
}

/* Starts an effect of the table, if it has a name. */
static inline ShotEffect playEffect(ShotName name, u128 position, u128 direction)
{
    if (name == ShotName())
        return ShotEffect(-1);
    ShotEffect effect = createEffect(name, position, simd_Vector_make(1.0f, 1.0f, 1.0f, 0.0f), direction);
    return ShotEffect(effect);
}

struct SilentSound {
    s32 id;
    SilentSound(s32 i) { SoundHandle_construct(&id, i); }
};

/* Plays a sound of the table, if it has a name. */
static inline void playSound(ShotName name, u128 position)
{
    if (name == ShotName()) {
        SilentSound silent(0);
    } else {
        playShotSound(&name, position, 64, 64, 0, 0, 0, 1.0f);
    }
}

static inline u128 withFourthWord(u128 v, f32 w)
{
    u128 t;
    /* matching device: set the fourth number and keep the others. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((Doublewords)__builtin_mips5900_prot3w((Words)t), (Doublewords)v);
}

/* matrix * v. matching device: as transform, with other operands that are not used. */
static inline Vec moved(const StageMatrix &m, Vec v)
{
    Vec sum = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, (Vec)m.row[0]);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)m.row[1], v, 2, (Vec)m.row[1]);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)m.row[2], v, 4, (Vec)m.row[2]);
    return __builtin_mips5900_vmaddbc(15, sum, (Vec)m.row[3], v, 8, (Vec)m.row[3]);
}

static inline Vec opposite(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, vuUnitW, vuUnitW, vuUnitW);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline PlainMatrix plainPlace(u128 position)
{
    PlainMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.row[3] = (u128)w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return PlainMatrix(m);
}

static inline PlainMatrix operator*(const PlainMatrix &left, const PlainMatrix &right)
{
    PlainMatrix product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &left, &right);
    return product;
}

/* boss_makeLookMatrix, rotationY and scalingBy once more. matching device: all matrices of the product have one type. */
extern "C" PlainMatrix plainDirection(simd::Vector direction) asm("boss_makeLookMatrix");

static inline PlainMatrix plainRotationY(f32 radians)
{
    PlainMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = simd_Vector_make(cosine, 0.0f, -sine, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(sine, 0.0f, cosine, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return PlainMatrix(m);
}

static inline PlainMatrix plainScaling(f32 factor)
{
    PlainMatrix m;
    Matrix_construct(&m);
    return PlainMatrix(*writeScaling(&m, simd_Vector_make(factor, factor, factor, 0.0f)));
}

/* What it hits says 1 for a hit or 3 to throw the bullet back; that one flies back for 0.2 seconds and hits nothing. */
void BulletEntity_Goliac2::interact()
{
    if (!active)
        return;
    u128 center = ((PlainMatrix &)boss_Goliac2_stageToWorld * plainPlace((u128)location) * plainDirection(direction)
                   * plainRotationY(angle) * plainScaling(params->scale)).row[3];
    bool hasHit = false, isReflected = false;
    {
        FoundShapes found;
        FoundObjects_constructInSphere(&found, center, params->hitRadius, source, 4);
        for (s32 i = 0; i < found.count; i++) {
            Vec along = moved(boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)velocity, 0.0f));
            Entity *target = found.entries[i].object;
            s32 shape = found.entries[i].shape;
            f32 power = params->power;
            u128 kind = params->hitKind;
            Vec towards = normalize(along);
            HitWords hit;
            hit.direction = (u128)towards;
            hit.position = center;
            hit.power = power;
            hit.kind = kind;
            hit.serial = serial;
            s32 result = target->onHit(this, shape, (const Hit *)&hit);
            /* matching device: the answer is compared with 1 by its bits. */
            if ((result ^ 1) == 0) {
                hasHit = true;
                link.target = found.entries[i].object;
            }
            if (result == 3)
                isReflected = true;
        }
    }
    if (hasHit && !params->goesOn) {
        Entity_kill(this);
        u128 back = bits(opposite(moved(boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)direction, 0.0f))));
        u128 place = bits(moved(boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)location, 1.0f)));
        playEffect((const ShotName &)params->hitEffect, place, back);
        playSound((const ShotName &)params->hitSound, (u128)location);
        link.event = 2;
        cameras_shake(1.5f, 1.5f, 1.5f, 1.2f);
    } else if (isReflected) {
        Vec back = times(velocity, -1.0f);
        velocity = back;
        Vec towards = times(direction, -1.0f);
        direction = towards;
        active = false;
        timeLeft = 0.2f;
        velocity = times(towards, __builtin_sqrtf(firstOf(lengthSquared(back))));
    } else if (hitWall) {
        u128 place = bits(moved(boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)location, 1.0f)));
        cameras_shake(0.5f, 0.5f, 0.5f, 0.2f);
        Entity_kill(this);
        u128 normal = (u128)wallNormal;
        playEffect((const ShotName &)params->wallEffect, place, normal);
        /* matching device: the normal stays in use beyond the effect, so that the place is handed over first. */
        asm("" : : "r"(normal));
        playSound((const ShotName &)params->wallSound, place);
        link.event = 3;
    }
}

/* WorldMatrix once more. matching device: with rows of the vector unit, copied row by row. */
struct VectorMatrix {
    Vec row[4];
    VectorMatrix() {}
    VectorMatrix(const VectorMatrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
};

/* matrix * v, as moved above. */
static inline Vec moved(const VectorMatrix &m, Vec v)
{
    Vec sum = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, m.row[0]);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], v, 2, m.row[1]);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], v, 4, m.row[2]);
    return __builtin_mips5900_vmaddbc(15, sum, m.row[3], v, 8, m.row[3]);
}

struct WallHit;

extern "C" {
void startEffectOfSize(ShotEffect *out, ShotName *name, u128 position, u128 scale, u128 direction) asm("effects_playAlong");
void findWall(WallHit *out, Vec from, Vec to, Entity *finder, f32 radius, s32, s32) asm("LineHit_constructAnyRadius"); /* the first wall along a thick line */
VectorMatrix *writeTurnMatrix(VectorMatrix *out, Vec quaternion) asm("Matrix_fromQuaternion");
f32 boss_getCosine(u128 a, u128 b);      /* the cosine of the angle between two directions */
s32 *EffectHandle_following(EffectReference *effect);    /* a number at 0xC8 of the running effect */
void EffectHandle_stop(EffectReference *effect, s32 mode); /* ends it */
}

/* A row of the matrix by its name. */
#define STAGE_TO_WORLD(number) (((VectorMatrix &)boss_Goliac2_stageToWorld).row[number])

/* Where a thick line meets the stage. */
struct WallHit {
    u128 point, normal;
    u8 pad20[0x2C - 0x20];
    bool found;             /* 0x2C */
};

/* A turn as a quaternion of length 1 and as a matrix. */
static inline Vec normalizeAll(Vec v)
{
    Vec square = __builtin_mips5900_vmul(15, v, v, v);
    /* matching device: add the four squares in the accumulator. */
    asm("vmulax.xyzw ACC,vf0,%0x\n\tvmadday.xyzw ACC,vf0,%0y\n\t"
        "vmaddaz.xyzw ACC,vf0,%0z\n\tvmaddw.xyzw %0,vf0,%0w" : "+j"(square));
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, square, 8));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline u128 turnFromTo(Vec from, Vec to)
{
    f32 s = __builtin_sqrtf((firstOf(dotProduct(from, to)) + 1.0f) * 2.0f);
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(from, to), to, from);
    return simd_withW(bits(times(axis, 1.0f / s)), s * 0.5f);
}

static inline VectorMatrix matrixOfTurn(u128 quaternion)
{
    VectorMatrix m;
    Matrix_construct(&m);
    return *writeTurnMatrix(&m, (Vec)quaternion);
}

inline ShotEffect::ShotEffect(ShotName name, u128 position, u128 scale, u128 direction)
{
    startEffectOfSize(this, &name, position, scale, direction);
}

/* playEffect with a size. */
static inline ShotEffect playEffectOfSize(ShotName name, u128 position, u128 direction, f32 size = 1.0f)
{
    if (name == ShotName())
        return ShotEffect(-1);
    ShotEffect effect(name, position, simd_Vector_make(size, size, size, 0.0f), direction);
    return ShotEffect(effect);
}

extern "C" const f32 D_006BB9D8;       /* the 1.0 among the constants of BulletEntity_Goliac2::update */

static inline bool isInSight(u128 a, u128 b) { return boss_getCosine(a, b) > boss_Goliac2_bulletMinCosine; }

/* Moves on, and while the player is more than 600 units away and in front of it, turns to a place near him: 15 above him, beside him by
 * aimOffset, and moved by boss_Goliac2_bulletAimOffset. It turns there at once, not step by step, and keeps its speed. */
void BulletEntity_Goliac2::update()
{
    f32 seconds = game_pictureTime;
    timeLeft -= seconds;
    if (timeLeft <= 0.0f) {
        u128 place = bits(moved((VectorMatrix &)boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)location, 1.0f)));
        u128 towards = bits(moved((VectorMatrix &)boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)direction, 0.0f)));
        Entity_kill(this);
        playEffectOfSize((const ShotName &)params->endEffect, place, towards);
        link.event = 1;
        return;
    }

    WallHit wall;
    findWall(&wall, moved((VectorMatrix &)boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)previous, 1.0f)),
             moved((VectorMatrix &)boss_Goliac2_stageToWorld, (Vec)withFourthWord((u128)location, 1.0f)), source, params->wallRadius, 3, 0);
    if (wall.found) {
        hitWall = true;
        (u128 &)location = wall.point;
        (u128 &)wallNormal = wall.normal;
        return;
    }

    angle += params->angleSpeed * seconds;
    Vec step = times(velocity, seconds);
    Vec before = location;
    previous = before;
    location = add(before, step);

    Vec target, offset, aim, up, beside, shift, place, facing;
    /* matching device: the direction stays in vf3, which leaves vf8 for the aim. */
    register Vec heading asm("vf3");
    target = (Vec)boss_getPlayerPosition();
    up = (Vec)wordVector(0.0f, 15.0f, 0.0f, 0.0f);
    target = __builtin_mips5900_vadd(15, target, up, vuUnitW);
    beside = aimOffset;
    target = __builtin_mips5900_vadd(15, target, beside, vuUnitW);
    shift = *(Vec *)&boss_Goliac2_bulletAimOffset;
    target = __builtin_mips5900_vadd(15, target, shift, vuUnitW);
    /* matching device: both products with the matrix are written out, which keeps the point and the direction apart. */
    Vec point = (Vec)withFourthWord((u128)location, 1.0f);
    {
        Vec sum = __builtin_mips5900_vmulbc(15, STAGE_TO_WORLD(0), point, 1, vuUnitW);
        sum = __builtin_mips5900_vmaddbc(15, sum, STAGE_TO_WORLD(1), point, 2, vuUnitW);
        sum = __builtin_mips5900_vmaddbc(15, sum, STAGE_TO_WORLD(2), point, 4, vuUnitW);
        place = __builtin_mips5900_vmaddbc(15, sum, STAGE_TO_WORLD(3), point, 8, vuUnitW);
    }
    offset = __builtin_mips5900_vsub(15, target, place, vuUnitW);
    /* matching device: the target is still in use here, so that the offset gets a register of its own. */
    asm("" : "+j"(offset) : "j"(target));
    aim = __builtin_mips5900_vmul(15, offset, offset, vuUnitW);
    aim = __builtin_mips5900_vaddbc(11, aim, aim, 2, aim);
    aim = __builtin_mips5900_vaddbc(15, aim, aim, 4, vuUnitW);
    /* matching device: and so is the place. */
    asm("" : "+j"(aim) : "j"(place));
    aim = __builtin_mips5900_vmulf(15, offset, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, aim, 1)), vuUnitW);
    u128 aimBits = bits(aim);
    heading = (Vec)withFourthWord((u128)direction, 0.0f);
    {
        Vec sum = __builtin_mips5900_vmulbc(15, STAGE_TO_WORLD(0), heading, 1, vuUnitW);
        sum = __builtin_mips5900_vmaddbc(15, sum, STAGE_TO_WORLD(1), heading, 2, vuUnitW);
        sum = __builtin_mips5900_vmaddbc(15, sum, STAGE_TO_WORLD(2), heading, 4, vuUnitW);
        facing = __builtin_mips5900_vmaddbc(15, sum, STAGE_TO_WORLD(3), heading, 8, vuUnitW);
    }
    u128 towards = bits(facing);
    Vec square = __builtin_mips5900_vmul(15, offset, offset, vuUnitW);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, vuUnitW);
    if (__builtin_sqrtf(firstOf(square)) > 600.0f && isInSight(aimBits, towards)) {
        u128 turn = turnFromTo((Vec)towards, aim);
        /* a smaller fourth number makes the turn a little (2 percent) larger */
        turn = withFourthWord(turn, fourthOf(turn) * 0.98f);
        VectorMatrix matrix = matrixOfTurn(bits(normalizeAll((Vec)turn)));
        Vec turned = moved((VectorMatrix &)boss_Goliac2_worldToStage, moved(matrix, (Vec)towards));
        f32 speed = __builtin_sqrtf(firstOf(lengthSquared(velocity)));
        direction = turned;
        velocity = times(turned, speed);
    }

    /* The trail: a new effect in each frame, if the table has one. */
    /* matching device: the row of the table stays in t4 for both halves of the name, and the address of the size is ready before the
       place is read, but the copy of the name waits for it. */
    register BulletParams *row asm("t4") = params;
    register const f32 *size asm("t6") = &D_006BB9D8;
    u128 here = (u128 &)location;
    s32 *firstWord = (s32 *)&row->trailEffect;
    asm("" : "+r"(size));
    asm("" : "+r"(size));
    asm("" : "+r"(size), "+m"(*firstWord));
    f32 one = *size;
    u128 upward = wordVector(0.0f, one, 0.0f, 0.0f);
    playEffectOfSize((const ShotName &)row->trailEffect, here, upward, one);

    if (EffectHandle_isAlive(&trail)) {
        ((IndexedVector &)location)[3] = 1.0f;
        VectorMatrix matrix;
        Matrix_construct(&matrix);
        Matrix_fromYAxis(&matrix, (u128)direction, (u128)location);
        EffectPlacement_setMatrix(EffectHandle_placement(&trail), &matrix);
    }
}

void BulletEntity_Goliac2::onKill()
{
    EffectReference *handle = &trail;
    Octaword name;
    void *scenes = getSceneManager();
    writeName(&name, "default");
    Scene_deleteModel(SceneManager_find(scenes, name), model);
    model = 0;
    if (EffectHandle_isAlive(handle)) {
        *EffectHandle_following(handle) = 0;
        EffectHandle_stop(handle, 1);
    }
    if (ownParams)
        delete ownParams;
    ownParams = 0;
}


/* ---- The speech --------------------------------------------------------------------------------------------------------- */

const char *boss_StreamManagerGA2::getStateName(s32 number)
{
    if (number < 1)
        return boss_StreamManagerGA2_stateNames[number];
    return 0;
}

struct SpeechTime {
    f32 time;               /* seconds of the fight */
    const char *sayaka, *satoru;
};

/* Starts the speech at five fixed times, spoken by the one that the player is. A loop of the clock that passes a time again repeats it. */
void boss_StreamManagerGA2::doUpdate()
{
    SpeechTime times[5] = {
        {4.0f, "goliac_a_c_voice01", "goliac_a_c_voice01"},
        {24.0f, "goliac_a_g_voice03", "goliac_a_b_voice03"},
        {37.0f, "goliac_a_g_voice02", "goliac_a_b_voice02"},
        {53.0f, "goliac_a_g_voice06", "goliac_a_b_voice06"},
        {90.0f, "goliac_a_g_voice07", "goliac_a_b_voice07"},
    };
    f32 now = time;
    for (u32 i = 0; i < 5; ++i) {
        if (lastTime < times[i].time && times[i].time <= now)
            boss_Stream_play(&speech, boss_getHero() ? times[i].sayaka : times[i].satoru);
    }
    lastTime = now;
    isWaiting = false;
}

static const ShortName playerName = {"player"};

/* preDraw runs also while the game is paused: then the speech waits. It also waits during one state of the player (0x2B). */
void boss_StreamManagerGA2::doPreDraw()
{
    PlayerPart *player = (PlayerPart *)getPlayer()->query((u128 &)playerName);
    if (isWaiting == true || player->action() == 0x2B) {
        isPlaying = false;
        boss_Stream_pause(&speech);
    } else if (!isPlaying) {
        boss_Stream_resume(&speech);
        isPlaying = true;
    }
    isWaiting = true;
}

/* ---- The turtle --------------------------------------------------------------------------------------------------------- */

extern "C" void boss_FlyingTatol_initEffects(boss_FlyingTatol *self)
{
    for (s32 i = 0; i < 4; i++) {
        boss_Effect_init(&self->burner[i], self, "fx_sp1_Tburner1_m", 0, 0x80);
        boss_Attachment_start(&self->burner[i]);
    }
    boss_Attachment_setNode(&self->burner[0], "mark_legL1");
    boss_Attachment_setNode(&self->burner[1], "mark_legR1");
    boss_Attachment_setNode(&self->burner[2], "mark_legL2");
    boss_Attachment_setNode(&self->burner[3], "mark_legR2");
}

const char *boss_FlyingTatol::getStateName(s32 number)
{
    if (number < 3)
        return boss_FlyingTatol_stateNames[number];
    return 0;
}

inline boss_FlyingTatol::~boss_FlyingTatol() throw()
{
    boss_bossBase_removeScenery(this, hero);
}

void boss_FlyingTatol::doUpdate()
{
    placeModel(hero, rowMatrix((Vec)vector(0.0f, 1.0f, 48.0f, 0.0f)));
}

void boss_FlyingTatol::doPreDraw()
{
    Model_setMatrix(floor, getWorldMatrix());
    ModelCollision_submit(Model_getCollision(floor), this);
}

/* ---- The clock and the camera ------------------------------------------------------------------------------------------- */

const char *boss_CameraCtrl::getStateName(s32 number)
{
    if (number < 1)
        return boss_CameraCtrl_stateNames[number];
    return 0;
}

inline boss_CameraCtrl::~boss_CameraCtrl() throw()
{
    delete motion;
}

static inline bool startsWith(const char *text, const char *beginning) { return strstr(text, beginning) == text; }

/* Moves the scenery past the turtle, sets the camera and moves the clock on. The camera follows the player with a delay. */
void boss_CameraCtrl::doUpdate()
{
    StageMatrix world = boss_Motion_getMatrix(motion, rootTrack);
    u128 place = boss_Motion_getPosition(motion, rootTrack);
    StageMatrix turn = boss_Motion_getRotation(motion, rootTrack);
    Vec x = normalize(transform(turn, (Vec)vector(1.0f, 0.0f, 0.0f, 0.0f)));
    Vec y = normalize(transform(turn, (Vec)vector(0.0f, 1.0f, 0.0f, 0.0f)));
    Vec z = normalize(transform(turn, (Vec)vector(0.0f, 0.0f, 1.0f, 0.0f)));
    turn.row[0] = (u128)x;
    turn.row[1] = (u128)y;
    turn.row[2] = (u128)z;
    turn.row[3] = vector(0.0f, 0.0f, 0.0f, 1.0f);
    world = placeMatrix(place) * turn;
    boss_Goliac2_worldToStage = world;
    world = inverse(world);
    boss_Goliac2_stageToWorld = world;

    void *scene = SceneManager_getFirst(getSceneManager());
    for (s32 i = 0; i < Scene_getModelCount(scene); i++) {
        char *object = Scene_getModelAt(scene, i);
        if (startsWith(object, "pl_") || startsWith(object, "bos_ga1_finger") || startsWith(object, "zak_"))
            continue;
        placeModelAt((SceneryModel *)Scene_getModelAt(scene, i), world);
    }

    u128 eye = boss_Motion_getPosition(motion, eyeTrack);
    IndexedVector lens;
    lens.q = boss_Motion_getScale(motion, eyeTrack);
    Vec from = transform(boss_Goliac2_stageToWorld, (Vec)eye);
    u128 target = boss_Motion_getPosition(motion, targetTrack);
    Vec to = transform(boss_Goliac2_stageToWorld, (Vec)target);
    IndexedVector player;
    player.q = boss_getPlayerPosition();
    player[1] = player[1] - 14.0f;      /* the height of the turtle's back */
    u128 now = player.q;
    sway = add(sway, times(times(subtract(now, sway), frameTime), 4.0f));
    if (!hasBegun) {
        hasBegun = true;
        sway = vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    boss_ControlCamera_setEye(bits(add(from, (Vec)sway)));
    boss_ControlCamera_setTarget((u128)to);
    /* The third number of the track is the angle of the view, in degrees. It becomes radians, less a full turn, which changes nothing
     * for the picture. */
    f32 half = lens[2] * 0.00872664526f;
    f32 angle = half + half - 6.28318548f;
    cameras_getCurrent()->angle = angle;
    boss_Motion_advance(motion);
    if (motion->time >= loopEnd)
        motion->time = loopStart;
}

/* ---- Constructor of the keys -------------------------------------------------------------------------------------------- */

inline boss_WeakPointGoli2::boss_WeakPointGoli2(boss_Goliac2 *robot, const char *point)
    : boss_bossBase(nameOf(Octaword_fromText("WeakPointGoli2")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), spinner(this)
{
    owner = robot;
    node = point;
    unknown_128 = 0.0f;
    scenery = boss_bossBase_createScenery(this, "default", "bos_ga1_arm_zenmai");
    damage = 0.0f;
    Pulse_start(&spinner);
    boss_PaletteFade_init(&lights, scenery, "bos_ga2_zenmai2_o", boss_WeakPointGoli2_palettes, 2);
    boss_PaletteFade_setMode(&lights, 0);
    boss_Effect_init(&struck, this, "fx_sp1_zenmaiHit1_m", 4, 8);
    boss_Effect_init(&broken, this, "fx_sp1_zenmaiHit2_m", 4, 8);
    boss_Effect_init(&broken2, this, "fx_sp1_zenmaiHit3_m", 4, 8);
    boss_Effect_init(&ring, this, "fx_com_weak_hit", 0, 0x80);

    boss_Effect &effect = ring;
    ring.usesOffset = true;
    WorldMatrix twice, m;
    Matrix_construct(&m);
    twice = *matrix_setScaling(&m, simd_Vector_make(2.0f, 2.0f, 2.0f, 0.0f));
    if (!ring.offset) {
        WorldMatrix *offset = new WorldMatrix;
        Matrix_construct(offset);
        ring.offset = offset;
    }
    *(WorldMatrix *)effect.offset = twice;
    boss_Sound_init(&struckSound, this, "gol_a_weak_hit", 0);
    boss_Sound_init(&brokenSound, this, "gol_a_weak_hit", 0);
}

/* ---- The robot ---------------------------------------------------------------------------------------------------------- */

/* The place of an effect: this far from the point of the model. offset is effect.offset. matching device: by both ways, and the rows
 * one after the other. */
static inline void setOffset(const WorldMatrix *&offset, boss_Effect &effect, const RowMatrix &matrix)
{
    if (!offset) {
        WorldMatrix *place = new WorldMatrix;
        Matrix_construct(place);
        offset = place;
    }
    u128 *to = (u128 *)effect.offset;
    const u128 *from = (const u128 *)&matrix;
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

/* vector once more. matching device: the first pair is made in t7 and then copied. */
static inline u128 vectorFromCopy(f32 x, f32 y, f32 z, f32 w)
{
    register Words first asm("t7");
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(first) : "r"(y), "r"(x));
    xy = first;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* vector once more. matching device: the pairs as words. */
static inline Words vectorOfWords(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = pair(y, x);
    Words zw = pair(w, z);
    return __builtin_mips5900_ppacw(zw, xy);
}

extern "C" void boss_Goliac2_initEffects(boss_Goliac2 *self)
{
    boss_Effect &hit1 = self->fingerHit1, &hit2 = self->fingerHit2, &hit3 = self->fingerHit3;
    boss_Effect_init(&self->grab, self, "fx_sp1_tsukami1_m", 0, 0x10);
    {
        s32 place = 6, flags = 0x21;
        /* matching device: both numbers in registers before the call. */
        asm("" : "+r"(place), "+r"(flags));
        boss_Effect_init(&hit1, self, "fx_sp1_tsukami2_m", place, flags);
    }
    boss_Effect_init(&hit2, self, "fx_sp1_tsukami2_m", 6, 0x21);
    boss_Effect_init(&hit3, self, "fx_sp1_tsukami2_m", 6, 0x21);
    boss_Attachment_setNode(&hit1, "jnt_fingerR1");
    boss_Attachment_setNode(&hit2, "jnt_fingerR2");
    boss_Attachment_setNode(&hit3, "jnt_fingerR3");
    u128 ahead = vectorFromCopy(0.0f, 0.0f, 1.0f, 0.0f);
    boss_Effect_setDirection(&hit1, ahead);
    boss_Effect_setDirection(&hit2, ahead);
    boss_Effect_setDirection(&hit3, ahead);
    self->fingerHit1.usesOffset = true;
    setOffset(self->fingerHit1.offset, hit1, rowMatrixOfWords(vectorOfWords(0.0f, 10.0f, -100.0f, 0.0f)));
    self->fingerHit2.usesOffset = true;
    setOffset(self->fingerHit2.offset, hit2, rowMatrixOfWords(vectorOfWords(0.0f, 100.0f, 0.0f, 0.0f)));
    self->fingerHit3.usesOffset = true;
    setOffset(self->fingerHit3.offset, hit3, rowMatrixOfWords(vectorOfWords(0.0f, 100.0f, 0.0f, 0.0f)));
    boss_Effect_init(&self->fingerSmoke1, self, "fx_sp1_tsukami3_m", 6, 1);
    boss_Effect_init(&self->fingerSmoke2, self, "fx_sp1_tsukami3_m", 6, 1);
    boss_Effect_init(&self->fingerSmoke3, self, "fx_sp1_tsukami3_m", 6, 1);
    boss_Attachment_setNode(&self->fingerSmoke1, "jnt_fingerR1");
    boss_Attachment_setNode(&self->fingerSmoke2, "jnt_fingerR2");
    boss_Attachment_setNode(&self->fingerSmoke3, "jnt_fingerR3");
    boss_Effect_init(&self->rightBurner, self, "fx_sp1_Gburner1_m", 8, 8);
    boss_Effect_init(&self->leftBurner, self, "fx_sp1_Gburner1_m", 8, 8);
    boss_Attachment_setNode(&self->rightBurner, "mark_vernierR");
    boss_Attachment_setNode(&self->leftBurner, "mark_vernierL");
    boss_Effect_init(&self->enemyWarp, self, "fx_zak_ComWarp1_m", 0, 0x10);
    boss_Effect_init(&self->enemyWarp2, self, "fx_zak_ComWarp2_m", 0, 0x10);

    boss_Sound_init(&self->climbSound, self, "gol_a_grab", 0);
    boss_Sound_init(&self->catchSound, self, "gol_a_catch", 0);
    boss_Sound_init(&self->fingerDamageSound, self, "gol_a_finger_damage", 0);
    boss_Sound_init(&self->fingerBreakSound, self, "gol_a_finger_break", 0);
    boss_Sound_init(&self->hatchOpenSound, self, "gol_a_arm_hatch_op", 0);
    boss_Sound_init(&self->laserSound, self, "gol_a_arm_laser_LP", 0);
    boss_Sound_init(&self->laserEndSound, self, "gol_a_arm_laser_END", 0);
    boss_Sound_init(&self->hatchCloseSound, self, "gol_a_arm_hatch_cl", 0);
    boss_Sound_init(&self->rightArmBreakSound, self, "gol_a_arm_R_break", 0);
    boss_Sound_init(&self->leftArmBreakSound, self, "gol_a_arm_L_break", 0);
    boss_Sound_init(&self->jetStartSound, self, "gol_a_jet_start", 0);
    boss_Sound_init(&self->jetStopSound, self, "gol_a_jet_stop", 0);
    boss_Sound_init(&self->turtleSound, self, "gol_a_turtle_LP", 0);
    boss_Sound_init(&self->turtle01_1, self, "gol_a_turtle_01_1", 0);
    boss_Sound_init(&self->turtle01_2, self, "gol_a_turtle_01_2", 0);
    boss_Sound_init(&self->turtle01_3, self, "gol_a_turtle_01_3", 0);
    boss_Sound_init(&self->turtle01_4, self, "gol_a_turtle_01_4", 0);
    boss_Sound_init(&self->turtle01_5, self, "gol_a_turtle_01_5", 0);
    boss_Sound_init(&self->turtle02_1, self, "gol_a_turtle_02_1", 0);
    boss_Sound_init(&self->turtle02_2, self, "gol_a_turtle_02_2", 0);
    boss_Sound_init(&self->turtle03_1, self, "gol_a_turtle_03_1", 0);
    boss_Sound_init(&self->turtle03_2, self, "gol_a_turtle_03_2", 0);
    boss_Sound_init(&self->turtle03_3, self, "gol_a_turtle_03_3", 0);
    boss_Sound_init(&self->turtle03_4, self, "gol_a_turtle_03_4", 0);
    boss_Sound_init(&self->turtle03_5, self, "gol_a_turtle_03_5", 0);
    boss_Sound_init(&self->turtle04, self, "gol_a_turtle_04", 0);
    boss_Sound_init(&self->turtle05, self, "gol_a_turtle_05", 0);
    boss_Sound_init(&self->turtle06, self, "gol_a_turtle_06", 0);
    boss_Sound_init(&self->turtle07_1, self, "gol_a_turtle_07_1", 0);
    boss_Sound_init(&self->turtle07_2, self, "gol_a_turtle_07_2", 0);
    boss_Sound_init(&self->turtle07_3, self, "gol_a_turtle_07_3", 0);
    boss_Sound_init(&self->turtle07_4, self, "gol_a_turtle_07_4", 0);
    /* equally loud everywhere */
    self->turtleSound.atOwner = false;
    self->turtle01_1.atOwner = false;
    self->turtle01_2.atOwner = false;
    self->turtle01_3.atOwner = false;
    self->turtle01_4.atOwner = false;
    self->turtle01_5.atOwner = false;
    self->turtle02_1.atOwner = false;
    self->turtle02_2.atOwner = false;
    self->turtle03_1.atOwner = false;
    self->turtle03_2.atOwner = false;
    self->turtle03_3.atOwner = false;
    self->turtle03_4.atOwner = false;
    self->turtle03_5.atOwner = false;
    self->turtle04.atOwner = false;
    self->turtle05.atOwner = false;
    self->turtle06.atOwner = false;
    self->turtle07_1.atOwner = false;
    self->turtle07_2.atOwner = false;
    self->turtle07_3.atOwner = false;
    self->turtle07_4.atOwner = false;
    boss_Sound_init(&self->voiceUwa, self, "gol_vo_uwa", 0);
    boss_Sound_init(&self->voiceKusoo, self, "gol_vo_kusoo", 0);
    boss_Sound_init(&self->voiceMituketa, self, "gol_vo_mituketa", 0);
    boss_Sound_init(&self->voiceYabai, self, "gol_vo_yabai", 0);
    boss_Sound_init(&self->voiceYamero, self, "gol_vo_yamero", 0);
    boss_Sound_init(&self->voiceDouda, self, "gol_vo_douda", 0);
    boss_Sound_init(&self->voiceUwaaa, self, "gol_vo_uwaaa", 0);
    boss_Sound_init(&self->enemyWarpSound, self, "COM2_SYS_Warp_in2", 0);
}

const char *boss_Goliac2::getStateName(s32 number)
{
    if (number < 10)
        return boss_Goliac2_stateNames[number];
    return 0;
}

inline boss_Goliac2Fingers::boss_Goliac2Fingers()
{
    for (s32 i = 0; i < 3; i++) {
        damage[i] = 0.0f;
        angle[i] = 0.0f;
        isOpen[i] = false;
    }
}

static const ShortName targetPoint = {"target0"};

/* "target0", the point that the slingshot and the genie aim at: the first finger that is still closed. When all are open it is far
 * below the stage. */
bool boss_Goliac2::getMatrix(u128 point, Matrix *out)
{
    if (!equalHalf(point, (u128 &)targetPoint))
        return false;
    for (s32 i = 0; i < 3; i++) {
        if (!fingers.isOpen[i]) {
            *(RowMatrix *)out = rowMatrix((Vec)vector((f32)(i * 30 - 30), 20.0f, 15.0f, 0.0f));
            return true;
        }
    }
    *(RowMatrix *)out = rowMatrix((Vec)vector(0.0f, -10000.0f, 0.0f, 0.0f));
    return true;
}

/* The state is kept under the name StageSkip: after a lost life the fight goes on there. */
inline boss_Goliac2::~boss_Goliac2() throw()
{
    delete pillar;
    void *numbers = getAreaValues();
    Variables_setNumber(numbers, Octaword_fromText("StageSkip"), bossState);
}

/* ---- One frame of the robot --------------------------------------------------------------------------------------------- */

/* A part of the model that moves its joints; its matrices can be changed after the motion. */
static inline void *jointsOf(PuppetModel *model) { return *(void **)((u8 *)boss_Puppet_getModel(model) + 0xFC); }

static inline WorldMatrix &jointMatrix(boss_Goliac2 *self, Octaword &name, const char *joint)
{
    /* matching device: jointsOf(self->model), written out. */
    void *joints = *(void **)((u8 *)boss_Puppet_getModel(self->model) + 0xFC);
    writeName(&name, joint);
    s32 index = Animator_lookUpNode(joints, name, 0);
    return Animator_getLocalMtxArray(joints)[index];
}

/* matching device: writes the rotation into a given place, by way of a second one. */
static inline void setRows(WorldMatrix &out, WorldMatrix &temporary, u128 x, u128 y, u128 z, u128 w)
{
    temporary.row[0].q = x;
    temporary.row[1].q = y;
    temporary.row[2].q = z;
    temporary.row[3].q = w;
    out = temporary;
}

static inline void setRotationAboutX(WorldMatrix &out, WorldMatrix &temporary, f32 radians)
{
    Matrix_construct(&temporary);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, cosine, sine, 0.0f);
    u128 z = simd_Vector_make(0.0f, -sine, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    setRows(out, temporary, x, y, z, w);
}

static inline void setRotationAboutZ(WorldMatrix &out, WorldMatrix &temporary, f32 radians)
{
    Matrix_construct(&temporary);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(cosine, sine, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-sine, cosine, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    setRows(out, temporary, x, y, z, w);
}

/* matching device: four matrices and two names that all steps of doUpdate use again. */
struct UpdateWork {
    WorldMatrix a, b;
    Octaword key, name;
    WorldMatrix c, d;
};

/* Opens a finger by its angle, on top of the motion. */
static inline void openFinger(boss_Goliac2 *self, UpdateWork &work, const char *joint, s32 finger)
{
    work.c = jointMatrix(self, work.key, joint);
    setRotationAboutZ(work.b, work.a, self->fingers.angle[finger]);
    Matrix_construct(&work.d);
    Matrix_multiply(&work.d, &work.c, &work.b);
    jointMatrix(self, work.key, joint) = work.d;
}

/* The finger that can be seen is an object of the scene and goes where the joint is. */
static inline void placeFinger(boss_Goliac2 *self, WorldMatrix &matrix, const char *joint, s32 finger)
{
    writeJointMatrix(&matrix, boss_Puppet_getModel(self->model), joint);
    Model_setMatrix(self->fingerModels[finger], matrix);
}

static inline void scrollTexture(boss_Goliac2 *self, Octaword &name, const char *texture)
{
    u128 distance = vectorMixed(0.0f, boss_Goliac2_textureScroll, 0.0f, 0.0f);
    void *skeleton = boss_Puppet_getModel(self->model);
    Model_setTextureOffset(skeleton, writeName(&name, texture), 0, distance);
}

/* Runs the state, bends the arms and fingers, starts the attacks and lets enemies in. */
void boss_Goliac2::doUpdate()
{
    UpdateWork work;
    if (pillar)
        boss_Puppet_update(pillar);
    boss_Goliac2_moveArms(this);
    switch (bossState) {
    case GOLIAC2_IDLE:
        break;
    case GOLIAC2_START:
        boss_Goliac2_stateStart(this);
        break;
    case GOLIAC2_GRIP:
        boss_Goliac2_stateGrip(this);
        break;
    case GOLIAC2_RELEASE:
        boss_Goliac2_stateRelease(this);
        break;
    case GOLIAC2_RIGHT:
        boss_Goliac2_stateRight(this);
        break;
    case GOLIAC2_RIGHT_END:
        boss_Goliac2_stateRightEnd(this);
        break;
    case GOLIAC2_LEFT:
        boss_Goliac2_stateLeft(this);
        break;
    case GOLIAC2_LEFT_END:
        boss_Goliac2_stateLeftEnd(this);
        break;
    case GOLIAC2_BACK:
        boss_Goliac2_stateBack(this);
        break;
    case GOLIAC2_BACK_END:
        boss_Goliac2_stateBackEnd(this);
        break;
    }

    PuppetModel *robotModel = model;
    ((boss_Puppet *)robotModel)->unknown_A1() = false;
    pillar->unknown_A1() = false;
    writeWorldMatrix(&work.a, this);
    robotModel->matrix = work.a;
    PuppetModel *pillarModel = pillar;
    writeWorldMatrix(&work.a, this);
    pillarModel->matrix = work.a;
    speech->time = clock->motion->time;

    for (s32 i = 0; i < 3; ++i) {
        if (fingers.isOpen[i]) {
            f32 angle = fingers.angle[i] + frameTime * 6.0f;
            f32 limit = 0.5f;
            /* matching device: the smaller of the two, in the register of the limit. */
            asm("min.s %0,%1,%0" : "+f"(limit) : "f"(angle));
            fingers.angle[i] = limit;
        }
        boss_ColorFlash_update(&flash[i]);
    }

    work.b = jointMatrix(this, work.name, "jnt_fingerR1");
    setRotationAboutX(work.c, work.d, fingers.angle[0]);
    Matrix_construct(&work.a);
    Matrix_multiply(&work.a, &work.b, &work.c);
    jointMatrix(this, work.key, "jnt_fingerR1") = work.a;
    openFinger(this, work, "jnt_fingerR2", 1);
    openFinger(this, work, "jnt_fingerR3", 2);

    placeFinger(this, work.d, "jnt_fingerR1", 0);
    placeFinger(this, work.d, "jnt_fingerR2", 1);
    placeFinger(this, work.d, "jnt_fingerR3", 2);
    boss_Goliac2_runAttacks(this);
    boss_Goliac2_runTimeline(this);
    boss_Goliac2_playGrabSounds(this);

    boss_Goliac2_textureScroll -= frameTime * 0.5f;
    scrollTexture(this, work.name, "sortOff__sp1");
    scrollTexture(this, work.name, "sortOff__sp2");
    scrollTexture(this, work.name, "sortOff__sp3");
    scrollTexture(this, work.name, "sortOff__sp4");
    if (boss_Goliac2_textureScroll >= 1.0f)
        boss_Goliac2_textureScroll -= 1.0f;
    if (boss_Goliac2_textureScroll <= -1.0f)
        boss_Goliac2_textureScroll += 1.0f;

    if (boss_areEnemiesAllowed()) {
        enemyTime += frameTime;
        if (enemyInterval < enemyTime && enemy_getCount() < enemyLimit) {
            void *points = stagePlaceholders;
            StagePoint *point = PlaceholderTable_find(points, writeName(&work.name, "zako0_point"));
            boss_Effect_setPosition(&enemyWarp, point->position);
            boss_Effect_setPosition(&enemyWarp2, point->position);
            boss_Attachment_start(&enemyWarp);
            boss_Attachment_start(&enemyWarp2);
            boss_Attachment_start(&enemyWarpSound);
            boss_throwEnemy("zako0", enemyLimit, "zak_gnd_aku2", "", 10.0f);
            enemyTime = 0.0f;
            warpTime = 2.0f;
        }
    }
    if (warpTime <= 0.0f) {
        warpTime = 0.0f;
        boss_Attachment_stop(&enemyWarp);
        boss_Attachment_stop(&enemyWarp2);
        boss_Attachment_stop(&enemyWarpSound);
    }
    warpTime -= frameTime;
}

/* The arms play another motion from now on. */
static inline void playArmMotion(boss_Goliac2 *self, const char *name, f32 now)
{
    delete self->armMotion;
    boss_Motion *motion = new boss_Motion(name);
    self->armMotion = motion;
    self->armMotionStart = now;
}

/* What happens at fixed times of the clock: motions of the robot, sounds, and how the bullets aim. From second 118 on they fly to a
 * place 120 units beside the player along Z. The times without a case (1, 2, 4, 6, 8 and 14) do nothing. When the fight begins in a later
 * state, the clock jumps, and all times before it come in one frame, so that the motions are right. A loop of the clock repeats the
 * times that lie in it. */
extern "C" void boss_Goliac2_runTimeline(boss_Goliac2 *self)
{
    f32 now = self->clock->motion->time;
    f32 times[15] = {0.0f, 200 * FRAME, 400 * FRAME, 600 * FRAME, 760 * FRAME, 820 * FRAME, 1419 * FRAME, 1500 * FRAME, 2369 * FRAME,
                     2450 * FRAME, 2979 * FRAME, 3180 * FRAME, 3239 * FRAME, 3550 * FRAME, 4170 * FRAME};

    for (u32 i = 0; i < 15; i++) {
        if (self->lastTime <= times[i] && times[i] < now) {
            switch (i) {
            case 0:
                boss_Goliac2_bulletAimOffset = vector(0.0f, 0.0f, 0.0f, 0.0f);
                boss_Goliac2_bulletMinCosine = 0.5f;
                D_0072DDA4 = 0;
                break;
            case 3:
                boss_Puppet_play(self->model, "Catch");
                if (strcmp(boss_Puppet_getCurrentMotion(self->pillar), "Rize2")) {
                    self->pillar->fadeSeconds() = 0.0f;
                    boss_Puppet_play(self->pillar, "Rize2");
                }
                break;
            case 5:
                boss_Attachment_startAfter(&self->turtle02_1, 0.0f);
                boss_Attachment_startAfter(&self->turtle02_2, 2.0f);
                playArmMotion(self, "atk_cube2", now);
                break;
            case 7:
                boss_Puppet_play(self->model, "RightDown");
                boss_Attachment_start(&self->rightArmBreakSound);
                boss_Attachment_startAfter(&self->turtle03_1, 0.0f);
                boss_Attachment_startAfter(&self->turtle03_2, 3.0f);
                boss_Attachment_startAfter(&self->turtle03_3, 5.0f);
                boss_Attachment_startAfter(&self->turtle03_4, 7.0f);
                boss_Attachment_startAfter(&self->turtle03_5, 13.0f);
                playArmMotion(self, "atk_cube3", now);
                break;
            case 9:
                boss_Puppet_play(self->model, "LeftDown");
                boss_Attachment_start(&self->leftArmBreakSound);
                boss_Attachment_startAfter(&self->turtle04, 0.0f);
                playArmMotion(self, "atk_cube4", now);
                boss_Goliac2_bulletAimOffset = vector(0.0f, 0.0f, 0.0f, 0.0f);
                boss_Attachment_start(&self->jetStartSound);
                break;
            case 10:
                boss_Puppet_play(self->model, "Rize2");
                self->pillar->fadeSeconds() = 0.0f;
                boss_Puppet_play(self->pillar, "Rize3");
                break;
            case 11:
                boss_Attachment_start(&self->turtle05);
                break;
            case 12:
                D_0072DDA4 = 1;
                break;
            case 13:
                boss_Attachment_startAfter(&self->turtle07_1, 0.0f);
                boss_Attachment_startAfter(&self->turtle07_2, 3.0f);
                boss_Attachment_startAfter(&self->turtle07_3, 13.0f);
                boss_Attachment_startAfter(&self->turtle07_4, 15.0f);
                playArmMotion(self, "atk_cube5", now);
                boss_Goliac2_bulletAimOffset = vector(0.0f, 0.0f, 120.0f, 0.0f);
                boss_Goliac2_bulletMinCosine = 0.0f;
                break;
            }
        }
    }
    self->lastTime = now;
}

/* The sound of the hands on the pillar, at the times of the motions of the robot when one takes hold. A step back in time or a jump
 * means another motion: then it only remembers the time. */
extern "C" void boss_Goliac2_playGrabSounds(boss_Goliac2 *self)
{
    const char *motion = boss_Puppet_getCurrentMotion(self->model);
    f32 now = boss_Puppet_getTime(self->model, 0);
    f32 passed = now - boss_Goliac2_lastMotionTime;
    f32 times[6] = {2.8f, 6.1f, 2.8f, 2.8f, 6.1f, 11.2f};

    if (passed < 0.0f || passed > 2.0f * self->frameTime) {
        boss_Goliac2_lastMotionTime = now;
        return;
    }
    for (u32 i = 0; i < 6; ++i) {
        if (boss_Goliac2_lastMotionTime <= times[i] && times[i] < now) {
            switch (i) {
            case 0:
            case 1:
                if (!strcmp("Rize", motion))
                    boss_Attachment_start(&self->climbSound);
                break;
            case 2:
                if (!strcmp("Catch", motion))
                    boss_Attachment_start(&self->climbSound);
                break;
            case 3:
            case 4:
                if (!strcmp("Rize2", motion))
                    boss_Attachment_start(&self->climbSound);
                break;
            case 5:
                if (!strcmp("RightDown", motion))
                    boss_Attachment_start(&self->climbSound);
                break;
            default:
                continue;
            }
        }
    }
    boss_Goliac2_lastMotionTime = now;
}

/* The times with an even number begin the attack, the odd ones end it. */
extern "C" void boss_AttackTimes_update(boss_AttackTimes *self, f32 now)
{
    self->begins = false;
    self->ends = false;
    f32 time = boss_getGeneralFloat(self->row, self->index);
    if (time != 0.0f && time < now) {
        s32 number = self->index;
        if ((bool)(number & 1))
            self->ends = true;
        else
            self->begins = true;
        self->index = number + 1;
    }
}

/* matching device: shiftedBy(self, i)->cannonTimes[0] is self->cannonTimes[i], with the parts of the address added in the order of the game. */
static inline boss_Goliac2 *shiftedBy(boss_Goliac2 *self, s32 cannon)
{
    return (boss_Goliac2 *)((u8 *)self + cannon * sizeof(boss_CannonTimes));
}

extern "C" void boss_Goliac2_runAttacks(boss_Goliac2 *self)
{
    f32 now = self->clock->motion->time;
    boss_MissileTimes *missiles = &self->missileTimes;
    boss_ReturnShotTimes *returnShots = &self->returnShotTimes;
    boss_AttackTimes_update(&self->laserTimes, now);
    boss_AttackTimes_update(missiles, now);
    boss_AttackTimes_update(returnShots, now);
    for (s32 i = 0; i < 6; i++) {
        boss_Goliac2 *shifted = shiftedBy(self, i);
        shifted->cannonTimes[0].row = i + 2;
        ((boss_AttackTimes *)&shifted->cannonTimes[0])->update(now);
    }

    if (self->laserTimes.begins)
        boss_Goliac2_startLasers(self);
    if (self->laserTimes.ends)
        boss_Goliac2_stopLasers(self);

    if (self->missileTimes.begins) {
        self->missileTimes.time = 0.0f;
        self->missileTimes.runs = true;
        self->missileTimes.isDue = false;
    }
    if (self->missileTimes.ends)
        self->missileTimes.runs = false;
    boss_MissileTimes_count(missiles);
    if (self->missileTimes.isDue)
        boss_Goliac2_dropMissiles(self);

    if (self->returnShotTimes.begins) {
        self->returnShotTimes.time = 0.0f;
        self->returnShotTimes.runs = true;
        self->returnShotTimes.isDue = false;
    }
    if (self->returnShotTimes.ends)
        self->returnShotTimes.runs = false;
    boss_ReturnShotTimes_count(returnShots);
    if (self->returnShotTimes.isDue)
        boss_Goliac2_shootReturnShot(self);

    for (s32 i = 0; i < 6; i++) {
        boss_Goliac2 *shifted = shiftedBy(self, i);
        if (shifted->cannonTimes[0].begins)
            shifted->cannonTimes[0].runs = true;
        if (shifted->cannonTimes[0].ends)
            shifted->cannonTimes[0].runs = false;
        boss_CannonTimes_count(&shifted->cannonTimes[0]);
        if (shifted->cannonTimes[0].isDue)
            boss_Goliac2_shoot(self, i);
    }
}

static inline void copyAtOnce(StageMatrix &out, const StageMatrix &in)
{
    u128 x = in.row[0], y = in.row[1], z = in.row[2], w = in.row[3];
    /* matching device: read all four rows before the first is written. */
    asm("" : "+r"(x), "+r"(y), "+r"(z), "+r"(w));
    out.row[0] = x;
    out.row[1] = y;
    out.row[2] = z;
    out.row[3] = w;
}

struct ArmNames {
    const char *name[12];
};

/* Copies the tracks of armMotion to the joints of the arms and barrels, on top of the motion of the robot. A motion that is over before
 * its time comes stops the game: probably left from a test. */
extern "C" void boss_Goliac2_moveArms(boss_Goliac2 *self)
{
    ArmNames tracks = {{"atk_barrelR", "atk_barrelL", "atk_barrel_upR", "atk_barrel_upL", "atk_arm_amrR", "atk_armwpnL1",
                        "atk_armwpnL2", "atk_armwpnL3", "atk_arm_amrL", "atk_armwpnR1", "atk_armwpnR2", "atk_armwpnR3"}};
    ArmNames joints = {{"jnt_barrelR", "jnt_barrelL", "jnt_barrel_upR", "jnt_barrel_upL", "jnt_arm_amrR", "jnt_armwpnL1",
                        "jnt_armwpnL2", "jnt_armwpnL3", "jnt_arm_amrL", "jnt_armwpnR1", "jnt_armwpnR2", "jnt_armwpnR3"}};
    StageMatrix matrix;
    Matrix_construct(&matrix);
    for (u32 i = 0; i < 12; i++) {
        StageMatrix now = boss_Motion_getMatrix(self->armMotion, boss_Motion_findTrack(self->armMotion, tracks.name[i]));
        copyAtOnce(matrix, now);
        Octaword unused;    /* matching device: leaves room before the name */
        const char *joint = joints.name[i];
        void *skeleton = jointsOf(self->model);
        s32 index = Animator_lookUpNode(skeleton, Octaword_fromText(joint), 0);
        ((StageMatrix *)Animator_getLocalMtxArray(skeleton))[index] = now;
    }
    boss_Motion *motion = self->armMotion;
    motion->time = self->clock->motion->time - self->armMotionStart;
    if (motion->ended) {
        for (;;) {
        }
    }
}

void boss_Goliac2::doPreDraw()
{
    for (s32 i = 0; i < 3; i++)
        boss_ColorFlash_apply(&flash[i]);
}

void boss_Goliac2::interact()
{
    boss_HitList_deliver(&hitList);
}

/* The robot stands in the space of the stage. */
WorldMatrix boss_Goliac2::getWorldMatrix()
{
    return (WorldMatrix &)boss_Goliac2_stageToWorld;
}

/* matching device: compares by the object that owns the name. */
static inline bool isNamed(Entity *source, const Octaword &name)
{
    return equalHalf(source->name.lo, name.lo) && equalHalf(source->name.hi, name.hi);
}

static inline bool sameName(const Octaword &a, const Octaword &b)
{
    return equalHalf(a.lo, b.lo) && equalHalf(a.hi, b.hi);
}

/* The same for the three fingers: an old blow has no effect, a new one is kept and seen. */
#define TAKE_FINGER_HIT(number, hitEffect, smokeEffect)                                     \
    boss_HitHistory *history = &hits[number];                                               \
    if (boss_HitHistory_isNew(history, hit)) {                                                      \
        finger = number;                                                                    \
        s32 now = hits[number].next;                                                        \
        s32 slot = history->next;                                                           \
        hits[number].next = now == 7 ? 0 : now + 1;                                         \
        (HitWords &)history->hit[slot] = *(const HitWords *)hit;                            \
        boss_Attachment_start(&hitEffect);                                                          \
        boss_Attachment_start(&smokeEffect);                                                        \
        boss_Attachment_start(&fingerDamageSound);                                                  \
        boss_ColorFlash_start(&flash[number], colorFlash_getDamageKeys(), 1.0f, 1.0f);                         \
    } else {                                                                                \
        return 0;                                                                           \
    }

/* Only the fingers can be hit, and only in the first two states. A finger that has taken 35 opens. The explosion of a missile
 * ("MissileExp") does no damage. */
s32 boss_Goliac2::onHit(Entity *source, s32 shape, const Hit *hit)
{
    if (!isAlive(this))
        return 0;
    if (bossState == GOLIAC2_START || bossState == GOLIAC2_GRIP) {
        if (isNamed(source, Octaword_fromText("MissileExp")))
            return 1;
        if (hit->power == 0.0f)
            return 1;

        s32 finger = 0;
        Octaword name = *SensorSet_getName(Model_getShapes(boss_Puppet_getModel(model)), shape);
        if (sameName(name, Octaword_fromText("sensor_fingerR1"))) {
            TAKE_FINGER_HIT(0, fingerHit1, fingerSmoke1)
        } else if (sameName(name, Octaword_fromText("sensor_fingerR2"))) {
            TAKE_FINGER_HIT(1, fingerHit2, fingerSmoke2)
        } else if (sameName(name, Octaword_fromText("sensor_fingerR3"))) {
            TAKE_FINGER_HIT(2, fingerHit3, fingerSmoke3)
        } else {
            return 0;
        }

        /* matching device: fingers.damage[finger], with the object added to the scaled number. */
        f32 &damage = ((boss_Goliac2 *)(finger * 4 + (s32)this))->fingers.damage[0];
        damage += hit->power;
        if (damage >= 35.0f && !fingers.isOpen[finger]) {
            fingers.isOpen[finger] = true;
            boss_Attachment_start(&fingerBreakSound);
        }
    }
    return 1;
}

/* ---- The states of the robot -------------------------------------------------------------------------------------------- */

/* The fight has phases 0 to 7. Row 0 of b_GenelalFloatTbl.exdb has the frames of the camera motion at which they begin. */
static inline f32 phaseStart(s32 phase) { return boss_getGeneralFloat(0, phase) * FRAME; }

/* The camera motion goes back to the start of this phase at its end, until endLoop. */
static inline void loopPhase(boss_Goliac2 *self, s32 phase)
{
    f32 start = phaseStart(phase);
    f32 next = boss_getGeneralFloat(0, phase + 1);
    boss_CameraCtrl *clock = self->clock;
    clock->loopStart = start;
    clock->loopEnd = (next - 1.0f) * FRAME;
}

static inline void endLoop(boss_Goliac2 *self)
{
    boss_CameraCtrl *clock = self->clock;
    clock->loopStart = NEVER;
    clock->loopEnd = NEVER;
}

/* The fight began with this state, not with the one before it. */
static inline bool isFirstState(boss_Goliac2 *self) { return self->bossState - 1 != self->previousState; }

/* Shows a motion at its end. */
#define END_MOTION(puppet) boss_Puppet_setTime(puppet, 0, Puppet_getMotionLength(puppet, 0, 0))

/* A hit as boss_HitList_addCapsule takes it. */
struct NewHit {
    u128 direction, position;
    f32 power;
    u128 kind;
    s64 serial;

    NewHit(u128 towards, u128 place, f32 strength, u128 name)
        : direction(towards), position(place), power(strength), kind(name), serial(nextSerial()) {}
    /* matching device: the same without a place, with the fields one after the other. */
    NewHit(u128 towards, f32 strength, u128 name, s64 number)
    {
        direction = towards;
        position = 0;
        power = strength;
        kind = name;
        serial = number;
    }
};

extern "C" void addLineHit(boss_HitList *self, u128 from, u128 to, Entity *source, f32 radius, NewHit hit) asm("boss_HitList_addCapsule");

/* The robot climbs. After 24 seconds the hand takes hold of the turtle: for a tenth of a second this hurts the player with 20 if he stands
 * at the edge where the fingers are (within 15 units of the line z = 25). At the start of phase 0 the next state follows. */
extern "C" void boss_Goliac2_stateStart(boss_Goliac2 *self)
{
    f32 gripTime = phaseStart(0);
    switch (self->activeStep()) {
    case 0: {
        boss_Goliac2Fingers *fingers = &self->fingers;
        self->clock->motion->time = 0.0f;
        for (s32 i = 0; i < 3; i++) {
            fingers->damage[i] = 0.0f;
            fingers->angle[i] = 0.0f;
            fingers->isOpen[i] = false;
        }
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_startAfter(&self->turtle01_1, 5.0f);
        boss_Attachment_startAfter(&self->turtle01_2, 13.0f);
        boss_Attachment_startAfter(&self->turtle01_3, 17.6f);
        boss_Attachment_startAfter(&self->turtle01_4, 19.6f);
        boss_Attachment_startAfter(&self->turtle01_5, 21.6f);
        boss_Goliac2_missilesLeftOut = 3;
        break;
    }
    case 1:
        if (boss_bossBase_getTime(self, BOSS_STATE) >= 24.0f) {
            boss_bossBase_advance(self, BOSS_STEP);
            loopPhase(self, 0);
            boss_Effect_setPosition(&self->grab, vector(0.0f, 14.0f, 20.0f, 0.0f));
            boss_Attachment_start(&self->grab);
            boss_Attachment_start(&self->catchSound);
        }
        break;
    case 2:
        if (gripTime <= self->clock->motion->time)
            boss_bossBase_setState(self, GOLIAC2_GRIP, true);
        break;
    }

    if (boss_bossBase_getTime(self, BOSS_STATE) >= 24.0f && boss_bossBase_getTime(self, BOSS_STATE) <= 24.1f) {
        static const ShortName bash = {"bash"};
        u128 kind = (u128 &)bash;
        u128 direction = vector(0.0f, 0.0f, -1.0f, 0.0f);
        u128 position = boss_getPlayerPosition();
        NewHit hit(direction, position, 20.0f, kind);
        f32 depth = 25.0f;
        u128 to = vector(100.0f, 30.0f, depth, 0.0f);
        u128 from = vector(-100.0f, 30.0f, depth, 0.0f);
        addLineHit(&self->hitList, from, to, self, 15.0f, hit);
    }
}

/* Three pairs, each for Sayaka and for Satoru: voice04 in the state GRIP, voice05 in the state RIGHT, voice09 after the last key. */
struct HintNames {
    const char *speech[6];
};

/* Phase 0 repeats until all three fingers are open. If none is damaged after 3 seconds, a voice says what to do. */
extern "C" void boss_Goliac2_stateGrip(boss_Goliac2 *self)
{
    f32 start = phaseStart(0);
    f32 end = phaseStart(1);
    switch (self->activeStep()) {
    case 0:
        loopPhase(self, 0);
        if (isFirstState(self)) {
            boss_Puppet_play(self->model, "Catch");
            boss_Puppet_update(self->model);
            END_MOTION(self->model);
            boss_Puppet_play(self->pillar, "Rize2");
            END_MOTION(self->pillar);
            self->clock->motion->time = start;
        }
        boss_Goliac2_hasSpokenGrip = false;
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Goliac2_missilesLeftOut = 3;
        break;
    case 1:
        if (boss_bossBase_getTime(self, BOSS_STEP) >= 3.0f && !boss_Goliac2_hasSpokenGrip && self->fingers.damage[0] == 0.0f &&
            self->fingers.damage[1] == 0.0f && self->fingers.damage[2] == 0.0f) {
            HintNames hints = {{"goliac_a_g_voice04", "goliac_a_b_voice04", "goliac_a_g_voice05", "goliac_a_b_voice05",
                                "goliac_a_g_voice09", "goliac_a_b_voice09"}};
            boss_Stream *speech = &self->speech->speech;
            boss_Stream_play(speech, boss_getHero() ? hints.speech[0] : hints.speech[1]);
            boss_Goliac2_hasSpokenGrip = true;
        }
        if (isFirstState(self))
            END_MOTION(self->model);
        if (self->fingers.isOpen[0] && self->fingers.isOpen[1] && self->fingers.isOpen[2])
            endLoop(self);
        if (end <= self->clock->motion->time)
            boss_bossBase_setState(self, GOLIAC2_RELEASE, true);
        break;
    case 2:
        break;
    }
}

/* Phase 1: the hand opens. In the last ten seconds enemies come in. */
extern "C" void boss_Goliac2_stateRelease(boss_Goliac2 *self)
{
    f32 start = phaseStart(1);
    f32 end = phaseStart(2);
    switch (self->activeStep()) {
    case 0:
        if (isFirstState(self)) {
            self->clock->motion->time = start;
            boss_Puppet_play(self->model, "Catch");
            boss_Goliac2Fingers *fingers = &self->fingers;
            endLoop(self);
            for (s32 i = 0; i < 3; i++) {
                fingers->damage[i] = 0.0f;
                fingers->angle[i] = 0.5f;
                fingers->isOpen[i] = true;
            }
            boss_Puppet_play(self->pillar, "Rize2");
            END_MOTION(self->pillar);
        }
        boss_Attachment_startAfter(&self->hatchOpenSound, 6.5f);
        boss_Attachment_startAfter(&self->hatchCloseSound, 15.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        if (isFirstState(self))
            END_MOTION(self->model);
        if (end - 10.0f <= self->clock->motion->time)
            boss_setEnemiesAllowed(1);
        if (end <= self->clock->motion->time) {
            loopPhase(self, 2);
            boss_bossBase_setState(self, GOLIAC2_RIGHT, true);
        }
        break;
    case 2:
        break;
    }
}

/* Phase 2 repeats until the key of the right arm is broken, seen by the camera WeakR. If it is not damaged after 3 seconds, a voice says
 * what to do. Enemies come in all the time. */
extern "C" void boss_Goliac2_stateRight(boss_Goliac2 *self)
{
    f32 start = phaseStart(2);
    f32 end = phaseStart(3);
    switch (self->activeStep()) {
    case 0:
        if (isFirstState(self)) {
            self->clock->motion->time = start;
            boss_Puppet_play(self->model, "Catch");
            boss_Puppet_play(self->pillar, "Rize2");
            END_MOTION(self->pillar);
        }
        loopPhase(self, 2);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Goliac2_hasSpokenRight = false;
        boss_switchCamera("WeakR", 2.0f);
        boss_setEnemiesAllowed(1);
        break;
    case 1:
        if (boss_bossBase_getTime(self, BOSS_STEP) >= 3.0f) {
            if (!boss_Goliac2_hasSpokenRight && !self->rightKey->isDamaged()) {
                HintNames hints = {{"goliac_a_g_voice04", "goliac_a_b_voice04", "goliac_a_g_voice05", "goliac_a_b_voice05",
                                    "goliac_a_g_voice09", "goliac_a_b_voice09"}};
                boss_Stream *speech = &self->speech->speech;
                boss_Stream_play(speech, boss_getHero() ? hints.speech[2] : hints.speech[3]);
                boss_Goliac2_hasSpokenRight = true;
            }
        }
        if (isFirstState(self))
            END_MOTION(self->model);
        if (self->rightKey->isBroken()) {
            endLoop(self);
            boss_bossBase_advance(self, BOSS_STEP);
            boss_Attachment_start(&self->voiceYamero);
        }
        break;
    case 2:
        if (end <= self->clock->motion->time) {
            boss_bossBase_setState(self, GOLIAC2_RIGHT_END, true);
            boss_switchCamera("CtrlCam", 2.0f);
            boss_setEnemiesAllowed(0);
        }
        break;
    }
}

/* Phase 3: the right arm is broken. Enemies come in during the last five seconds. */
extern "C" void boss_Goliac2_stateRightEnd(boss_Goliac2 *self)
{
    f32 start = phaseStart(3);
    f32 end = phaseStart(4);
    switch (self->activeStep()) {
    case 0:
        if (isFirstState(self)) {
            boss_CameraCtrl *clock = self->clock;
            clock->motion->time = start;
            clock->loopStart = NEVER;
            clock->loopEnd = NEVER;
        }
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_startAfter(&self->hatchOpenSound, 18.0f);
        boss_Attachment_startAfter(&self->hatchCloseSound, 26.0f);
        break;
    case 1:
        if (end - 5.0f <= self->clock->motion->time)
            boss_setEnemiesAllowed(1);
        if (end <= self->clock->motion->time) {
            loopPhase(self, 4);
            boss_bossBase_setState(self, GOLIAC2_LEFT, true);
        }
        break;
    case 2:
        break;
    }
}

/* Phase 4 repeats until the key of the left arm is broken, seen by the camera WeakL. Enemies come in all the time. */
extern "C" void boss_Goliac2_stateLeft(boss_Goliac2 *self)
{
    f32 start = phaseStart(4);
    f32 end = phaseStart(5);
    switch (self->activeStep()) {
    case 0:
        if (isFirstState(self)) {
            self->clock->motion->time = start;
            boss_Puppet_play(self->model, "RightDown");
            boss_Puppet_play(self->pillar, "Rize2");
            END_MOTION(self->pillar);
        }
        loopPhase(self, 4);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_switchCamera("WeakL", 2.0f);
        boss_setEnemiesAllowed(1);
        break;
    case 1:
        if (isFirstState(self))
            END_MOTION(self->model);
        if (self->leftKey->isBroken()) {
            endLoop(self);
            boss_bossBase_advance(self, BOSS_STEP);
            boss_Attachment_start(&self->voiceYabai);
        }
        break;
    case 2:
        if (end <= self->clock->motion->time) {
            boss_bossBase_setState(self, GOLIAC2_LEFT_END, true);
            boss_Attachment_start(&self->rightBurner);
            boss_Attachment_start(&self->leftBurner);
            boss_switchCamera("CtrlCam", 2.0f);
        }
        break;
    }
}

static inline void keepBurning(boss_Effect *burner)
{
    if (!EffectHandle_isAlive((EffectReference *)&burner->handle))
        boss_Attachment_start(burner);
}

/* Phase 5: the left arm is broken, and the robot flies with its burners. Enemies come in during the first six seconds. */
extern "C" void boss_Goliac2_stateLeftEnd(boss_Goliac2 *self)
{
    f32 start = phaseStart(5);
    f32 end = phaseStart(6);
    switch (self->activeStep()) {
    case 0:
        if (isFirstState(self)) {
            self->clock->motion->time = start;
            boss_Attachment_start(&self->rightBurner);
            boss_Attachment_start(&self->leftBurner);
            boss_Puppet_play(self->pillar, "Rize2");
            END_MOTION(self->pillar);
        }
        boss_bossBase_advance(self, BOSS_STEP);
        endLoop(self);
        boss_setEnemiesAllowed(1);
        break;
    case 1:
        if (start + 6.0f <= self->clock->motion->time)
            boss_setEnemiesAllowed(0);
        if (end <= self->clock->motion->time) {
            loopPhase(self, 6);
            boss_bossBase_setState(self, GOLIAC2_BACK, true);
            self->fingers.isOpen[0] = false;
            self->fingers.isOpen[1] = false;
            self->fingers.isOpen[2] = false;
        }
        break;
    case 2:
        break;
    }
    keepBurning(&self->rightBurner);
    keepBurning(&self->leftBurner);
}

static inline u128 below(Vec place)
{
    Vec drop = (Vec)wordVector(0.0f, 200.0f, 0.0f, 0.0f);
    return (u128)__builtin_mips5900_vsub(15, place, drop, place);
}

/* vector once more. matching device: the second pair is ready before the last step. */
static inline u128 vectorLate(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("" : "+r"(zw));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Phase 6 repeats until the key in the back is broken; then a voice speaks. The flames of the two burners hurt with 20 along 200 units
 * below them. The fingers count as closed again, so the first row of the grid gets no missiles (boss_Goliac2_dropMissiles). */
extern "C" void boss_Goliac2_stateBack(boss_Goliac2 *self)
{
    f32 start = phaseStart(6);
    f32 end = phaseStart(7);
    switch (self->activeStep()) {
    case 0:
        if (isFirstState(self)) {
            self->clock->motion->time = start;
            loopPhase(self, 6);
            boss_Attachment_start(&self->rightBurner);
            boss_Attachment_start(&self->leftBurner);
        }
        boss_bossBase_advance(self, BOSS_STEP);
        self->fingers.isOpen[0] = false;
        self->fingers.isOpen[1] = false;
        self->fingers.isOpen[2] = false;
        boss_Goliac2_missilesLeftOut = 4;
        break;
    case 1:
        if (self->backKey->isBroken()) {
            HintNames hints = {{"goliac_a_g_voice04", "goliac_a_b_voice04", "goliac_a_g_voice05", "goliac_a_b_voice05",
                                "goliac_a_g_voice09", "goliac_a_b_voice09"}};
            self->clock->loopEnd = self->clock->loopStart = NEVER;
            boss_StreamManagerGA2 *speaker = self->speech;
            boss_Stream_play(&speaker->speech, boss_getHero() ? hints.speech[4] : hints.speech[5]);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 2:
        if (self->clock->motion->time >= end)
            boss_bossBase_setState(self, GOLIAC2_BACK_END, true);
        break;
    }
    WorldMatrix right = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_vernierR");
    WorldMatrix left = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_vernierL");
    {
        static const ShortName flame = {"flame"};
        u128 from = right.row[3].q;
        u128 to = below((Vec)from);
        addLineHit(&self->hitList, from, to, self, 20.0f,
                   NewHit(vectorLate(0.0f, 1.0f, 0.0f, 0.0f), 20.0f, (u128 &)flame, nextSerial()));
    }
    {
        static const ShortName flame = {"flame"};
        u128 from = left.row[3].q;
        u128 to = below((Vec)from);
        addLineHit(&self->hitList, from, to, self, 20.0f,
                   NewHit(vectorLate(0.0f, 1.0f, 0.0f, 0.0f), 20.0f, (u128 &)flame, nextSerial()));
    }
}

/* Phase 7, the end. At the time in row 9 the game goes on to the stage specter1_b, one second later. */
extern "C" void boss_Goliac2_stateBackEnd(boss_Goliac2 *self)
{
    f32 start = phaseStart(7);
    switch (self->activeStep()) {
    case 0: {
        if (isFirstState(self)) {
            boss_Attachment_start(&self->rightBurner);
            boss_Attachment_start(&self->leftBurner);
        }
        boss_CameraCtrl *clock = self->clock;
        clock->motion->time = start;
        clock->loopStart = NEVER;
        clock->loopEnd = NEVER;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 1: {
        f32 now = self->clock->motion->time;
        if (boss_getGeneralFloat(9, 0) <= now) {
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = 1.0f;
        }
        break;
    }
    case 2:
        stageCommand_changeArea(Octaword_fromText("specter1_b"), Octaword_fromText("player_default"));
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
}

/* ---- The attacks -------------------------------------------------------------------------------------------------------- */

/* vector once more. matching device: the second pair first, and the first one stays in t5. */
static inline Vec vectorInT5(f32 x, f32 y, f32 z, f32 w)
{
    register Words xy asm("t5");
    Words zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* BulletEntity_Goliac2_create. matching device: the point has another type. */
extern "C" void shootBullet(const Octaword &name, const char *kind, Words point, u128 towards, Entity *source)
    asm("BulletEntity_Goliac2_create");

struct MuzzleNames {
    const char *node[6];
};

/* cannon: 0 to 5, two at each barrel and the two upper ones. The upper ones shoot another kind of bullet, and yet another one from second
 * 130 on. */
extern "C" void boss_Goliac2_shoot(boss_Goliac2 *self, s32 cannon)
{
    MuzzleNames muzzles = {{"mark_barrelR1", "mark_barrelR2", "mark_barrelL1", "mark_barrelL2", "mark_barrel_upR", "mark_barrel_upL"}};
    const char *kind;
    if (cannon < 4)
        kind = "goli2_caonnon0";
    else if (self->clock->motion->time < 130.0f)
        kind = "goli2_caonnon1";
    else
        kind = "goli2_caonnon2";
    StageMatrix muzzle = pointMatrix(boss_Puppet_getModel(self->model), muzzles.node[cannon]);
    Vec ahead = vectorInT5(0.0f, 0.0f, -1.0f, 0.0f);
    Vec origin = vectorInT5(0.0f, 0.0f, 0.0f, 1.0f);
    Words towards = (Words)transform(muzzle, ahead);
    Words place = (Words)transform(muzzle, origin);
    Octaword name = Octaword_fromText(kind);
    shootBullet(name, kind, place, (u128)towards, self);
}

extern "C" void boss_Goliac2_startLasers(boss_Goliac2 *self)
{
    const char *nodes[6] = {"mark_armwpnR1", "mark_armwpnR2", "mark_armwpnR3", "mark_armwpnL1", "mark_armwpnL2", "mark_armwpnL3"};
    for (u32 i = 0; i < 6; i++) {
        /* matching device: self->lasers[i], with the parts of the address added in the order of the game. */
        boss_Goliac2 *shifted = (boss_Goliac2 *)(i * 4 + (u32)self);
        if (!shifted->lasers[0])
            shifted->lasers[0] = new boss_LaserGoli2(boss_Puppet_getModel(self->model), nodes[i]);
    }
    boss_Attachment_start(&self->laserSound);
}

extern "C" void boss_Goliac2_stopLasers(boss_Goliac2 *self)
{
    /* matching device: shifted->lasers[0] is self->lasers[i]. */
    boss_Goliac2 *shifted = self;
    for (u32 i = 0; i < 6; i++) {
        if (shifted->lasers[0]) {
            boss_bossBase_setState(shifted->lasers[0], LASER_GOLI2_STOP, true);
            shifted->lasers[0] = 0;
        }
        shifted = (boss_Goliac2 *)((u8 *)shifted + 4);
    }
    boss_Attachment_start(&self->laserEndSound);
}

static inline void shootReturnShot(boss_Goliac2 *self, u128 position, f32 side)
{
    f32 zero = 0.0f;
    const char *text = "Test";
    /* matching device: the zero is ready together with the name. */
    asm("" : "+r"(text) : "r"(zero));
    u128 direction = wordVector(side, zero, zero, zero);
    Octaword name = Octaword_fromText(text);
    ReturnBullet_create(name, "spc_shot", position, direction, self, getPlayer());
}

/* A shot that the player can send back. It comes out of the hole of the arm whose key can be broken in this state, sideways, and has the
 * player as its target. */
extern "C" void boss_Goliac2_shootReturnShot(boss_Goliac2 *self)
{
    switch (self->bossState) {
    case GOLIAC2_RIGHT: {
        u128 position = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_armR_hole").row[3].q;
        shootReturnShot(self, position, 1.0f);
        break;
    }
    case GOLIAC2_LEFT: {
        u128 position = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_armL_hole").row[3].q;
        shootReturnShot(self, position, -1.0f);
        break;
    }
    }
}

struct MissileGrid {
    s32 field[9];
};

/* Missiles on a grid of three by three fields, 20 apart and each up to 5 beside its place, 0.2 seconds one after the other. Three (later
 * four) times a field is drawn that stays empty. In the first row only the fields at open fingers count. */
extern "C" void boss_Goliac2_dropMissiles(boss_Goliac2 *self)
{
    MissileGrid grid = {{1, 1, 1, 1, 1, 1, 1, 1, 1}};
    s32 leftOut = boss_Goliac2_missilesLeftOut;
    s32 count = 0;
    if (!self->dropsAllMissiles) {
        grid.field[0] = self->fingers.isOpen[0];
        grid.field[1] = self->fingers.isOpen[1];
        grid.field[2] = self->fingers.isOpen[2];
        for (s32 i = 0; i < leftOut; i++)
            grid.field[boss_pickWeighted(grid.field, 9)] = 0;
    }
    for (s32 i = 0; i < 9; i++) {
        if (grid.field[i]) {
            f32 x = (i % 3 - 1) * 20.0f;
            f32 z = (i / 3 - 1) * -20.0f;
            new boss_MissileGoli2(placeInField((Vec)vector(x, 0.0f, z, 0.0f)),
                                  bits(normalize((Vec)vector(0.0f, -1.0f, -1.0f, 0.0f))), count++ * 0.2f);
        }
    }
}

/* ---- The demo ----------------------------------------------------------------------------------------------------------- */

const char *boss_StartDemo::getStateName(s32 number)
{
    if (number < 1)
        return boss_StartDemo_stateNames[number];
    return 0;
}

extern "C" void boss_StartDemo_initEffects(boss_StartDemo *self)
{
    for (s32 i = 0; i < 4; i++) {
        boss_Effect *burner = &self->burner[i];
        boss_Effect_init(burner, self, "fx_sp1_Tburner1_m", 8, 8);
        boss_Attachment_start(burner);
    }
    boss_Attachment_setNode(&self->burner[0], "mark_legL1");
    boss_Attachment_setNode(&self->burner[1], "mark_legR1");
    boss_Attachment_setNode(&self->burner[2], "mark_legL2");
    boss_Attachment_setNode(&self->burner[3], "mark_legR2");
    boss_Sound_init(&self->engine, self, "gol_a_turtle_LP", 0);
    boss_Attachment_start(&self->engine);
    for (s32 i = 0; i < 3; i++)
        boss_Sound_init(&self->climbSound[i], self, "gol_a_grab", 0);
}

inline boss_StartDemo::~boss_StartDemo() throw()
{
    Entity_kill(this);
}

void boss_StartDemo::onKill()
{
    boss_bossBase_releaseModels(this);
    delete robot;
    robot = 0;
    delete pillar;
    pillar = 0;
    boss_bossBase_removeScenery(this, hero);
    hero = 0;
    for (s32 i = 0; i < 4; i++)
        boss_Attachment_stop(&burner[i]);
    if (camera) {
        boss_Util_MotionCamera_remove(camera);
        camera = 0;
    }
    boss_Attachment_stop(&engine);
}

/* Ends the demo and begins the fight in this state. */
static inline void startFight(boss_StartDemo *self, s32 state)
{
    SceneCamera_setLens(D_0064943C, 60.0f, 0.1f, 16000.0f);
    if (self->camera)
        boss_Util_MotionCamera_remove(self->camera);
    boss_switchCamera("CtrlCam", 0.0f);
    boss_DemoEvent_end(&self->event);
    Entity_kill(self);
    new boss_Goliac2(state);
    screenFade_fromBlack(0.2f);
    new boss_FlyingTatol;
    Entity_kill(self);
}

static inline void setUnitMatrix(PlaceMatrix &m)
{
    Words turned = __builtin_mips5900_prot3w((Words)vuUnitW);
    /* matching device: zero stays in t6, the last row in t7 for the three copies. */
    register Doublewords zero asm("t6") = (Doublewords)(s128)0;
    register Doublewords w asm("t7") = __builtin_mips5900_pcpyud(zero, (Doublewords)turned);
    Doublewords y = __builtin_mips5900_pcpyud(w, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    /* matching device: the first row is ready before the rows are written. */
    asm("" : "+r"(x));
    u128 rowY = (u128)y;
    u128 rowW = (u128)w;
    u128 rowZ = (u128)z;
    u128 rowX = (u128)x;
    m.y = rowY;
    m.w = rowW;
    m.x = rowX;
    m.z = rowZ;
}

struct DemoSpeech {
    const char *name[2];
};

/* The turtle flies in with the player. With the third motion of the camera the robot takes its place. After a lost life the demo is left
 * out and the fight goes on in the state that ~boss_Goliac2 has kept; a button ends the demo, too. */
void boss_StartDemo::doUpdate()
{
    Octaword name;
    DemoSpeech speeches;
    PlaceMatrix copy, place, seat;

    if (boss_bossBase_getTime(this, BOSS_STEP) == 0.0f) {
        void *numbers = getAreaValues();
        s32 state = Variables_getNumber(numbers, writeName(&name, "StageSkip"));
        if (state) {
            startFight(this, state);
            return;
        }
        static const DemoSpeech files = {{"D_S010_SATORU", "D_S010_SATORU"}};
        speeches = files;
        Matrix_construct(&place);
        f32 sine = fastSin(0.0f);
        f32 cosine = fastCos(0.0f);
        u128 x = m2c_ee_vec4_bits(cosine, 0.0f, -sine, 0.0f);
        u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
        u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
        u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
        place.x = x;
        place.y = y;
        place.z = z;
        place.w = w;
        copy = place;
        boss_DemoEvent_setPlace(&event, &copy);
        stageCommand_beginModelEvent(&event);
        boss_Stream_play(&speech, speeches.name[boss_getHero()]);
        return;
    }
    if (bossState) {
        startFight(this, bossState);
        return;
    }
    if (robot)
        boss_Puppet_update(robot);
    if (pillar)
        boss_Puppet_update(pillar);
    Matrix_construct(&place);
    if (hero) {
        writePointMatrix(&copy, boss_Puppet_getModel(model), "mark_player2");
        place = copy;
    } else {
        Matrix_construct(&seat);
        setUnitMatrix(seat);
        copy = seat;
        place = copy;
    }
    if (boss_bossBase_getTime(this, BOSS_STEP) <= 0.5f)
        boss_placePlayer((const WorldMatrix *)&place, 0);
    boss_Util_MotionCamera *cameras = camera;
    if (cameras->advanced && !strcmp(cameras->motions[cameras->index], "dem_sp1a_cam1_c3_m")) {
        PuppetModel *turtle = model;
        ((boss_Puppet *)turtle)->paused() = true;
        Puppet_show(turtle, 0);
        boss_bossBase_removeScenery(this, hero);
        hero = 0;
        boss_Attachment_stop(&engine);
        for (s32 i = 0; i < 4; ++i) {
            boss_Attachment_setPlace(&burner[i], 0);
            boss_Attachment_stop(&burner[i]);
        }
        /* matching device: the name of the motion stays in s1 for both models. */
        register const char *motion asm("s1") = "Demo";
        robot = new boss_Puppet(this, writeName(&name, "bos_ga1_model"), boss_Goliac2_motions, 6);
        boss_Puppet_play(robot, motion);
        boss_Puppet *newPillar = new boss_Puppet(this, writeName(&name, "sp1_b_hasira"), boss_Goliac2_pillarMotions, 4);
        pillar = newPillar;
        newPillar->fadeSeconds() = 0.0f;
        boss_Puppet_play(newPillar, motion);
        f32 length = Puppet_getMotionLength(pillar, 0, 0);
        boss_Puppet_setTime(pillar, 0, length);
        boss_Puppet_update(pillar);
        boss_Puppet_update(pillar);
        boss_Attachment_startAfter(&climbSound[0], 2.8f);
        boss_Attachment_startAfter(&climbSound[1], 6.1f);
        boss_Attachment_startAfter(&climbSound[2], 9.2f);
    }
    if (camera->ended) {
        startFight(this, GOLIAC2_IDLE);
        return;
    }
    if (boss_isSkipPressed() && boss_bossBase_getTime(this, BOSS_STATE) > 0.2f) {
        startFight(this, GOLIAC2_IDLE);
        return;
    }
    if (hero) {
        writePointMatrix(&seat, boss_Puppet_getModel(model), "mark_player");
        placeModelOn(hero, &seat);
    }
}

/* How high above the feet of the player the shadow lies. */
#ifdef VERSION_SCPS_15096
#define SHADOW_HEIGHT 0.5f
#else
#define SHADOW_HEIGHT 0.8f
#endif

/* A shadow below the player on the back of the turtle (probably). */
void boss_StartDemo::doPreDraw()
{
    Vec place = (Vec)boss_getPlayerPosition();
    place = __builtin_mips5900_vadd(15, place, (Vec)wordVector(0.0f, SHADOW_HEIGHT, 0.0f, 0.0f), place);
    MixedRowMatrix matrix = mixedRowMatrix((u128)place);
    shadow_addAt(&matrix, 8.0f, 1.0f);
}

/* ---- Constructors of missile and laser ---------------------------------------------------------------------------------- */

/* The missile appears above position after delay seconds. direction is not used. */
inline boss_MissileGoli2::boss_MissileGoli2(u128 position, u128 direction, f32 delay)
    : boss_bossBase(nameOf(Octaword_fromText("Missile")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), serial(nextSerial())
{
    (u128 &)origin = position;
    unknown_190 = 9800.0f;
    unknown_194 = 250.0f;
    unknown_198 = 100.0f;
    unknown_19C = 980.0f;
    unknown_1A0 = -200.0f;
    boss_Effect_init(&jet, this, "fx_sp1_missJet_m", 1, 1);
    boss_Attachment_setStopsWithIt(&jet, 1);
    boss_Sound_init(&shotSound, this, "gol_a_missile_shot", 0);
    boss_Sound_init(&flySound, this, "gol_a_missile_fly", 0);
    boss_Sound_init(&hitSound, this, "gol_a_missile_hit", 0);
    boss_bossBase_setState(this, MISSILE_GOLI2_FALL, true);
    scenery = boss_bossBase_createScenery(this, "default", "missile");
#ifndef VERSION_SCPS_15096
    scenery->visible = 0;
#endif
    innerMark = boss_bossBase_createScenery(this, "default", "fx_sp1_shoujun1_m");
    outerMark = boss_bossBase_createScenery(this, "default", "fx_sp1_shoujun2_m");
    stepDelay = delay;
    target = vector(0.0f, 14.3f, 2000.0f, 0.0f);
    markSize = 1.0f;
    markAngle = 0.0f;
}

/* point is the one of the six points of the arms that it comes from. */
inline boss_LaserGoli2::boss_LaserGoli2(void *skeletonOfRobot, const char *point)
    : boss_bossBase(nameOf(Octaword_fromText("LaserGoli2")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    skeleton = skeletonOfRobot;
    node = point;
    (u128 &)origin = vector(0.0f, 20.0f, 0.0f, 0.0f);
    look = 0;
    scenery = boss_bossBase_createScenery(this, "default", "fx_sp1_laser11_m");
    length = 20.0f;
    width = 1.0f;
    boss_LaserGoli2_initEffects(this, look);
    boss_bossBase_setState(this, LASER_GOLI2_FIRE, true);
}

/* ---- The keys ----------------------------------------------------------------------------------------------------------- */

/* The matrix that makes something larger, by a factor for each direction. */
static inline WorldMatrix scaling(u128 factors)
{
    WorldMatrix m;
    Matrix_construct(&m);
    return WorldMatrix(*matrix_setScaling(&m, factors));
}

/* The same in all directions. */
static inline WorldMatrix scaling(f32 factor)
{
    WorldMatrix m;
    Matrix_construct(&m);
    return WorldMatrix(*matrix_setScaling(&m, simd_Vector_make(factor, factor, factor, 0.0f)));
}

/* "target0", the point that the slingshot and the genie aim at: beside the key, and far below the stage when it is broken. */
bool boss_WeakPointGoli2::getMatrix(u128 point, Matrix *out)
{
    static const ShortName keyPoint = {"target0"};
    if (equalHalf(point, (u128 &)keyPoint)) {
        *(WorldMatrix *)out = boss_getPointMatrix(boss_Puppet_getModel(owner->model), node) * mixedRows(vectorMixed(20.0f, 0.0f, 0.0f, 0.0f));
        if (isBroken())
            setRows(*(WorldMatrix *)out, mixedRows(vectorMixed(0.0f, -1000.0f, 0.0f, 0.0f)));
        return true;
    }
    return false;
}

const char *boss_WeakPointGoli2::getStateName(s32 number)
{
    if (number < 1)
        return boss_WeakPointGoli2_stateNames[number];
    return 0;
}

void boss_WeakPointGoli2::doUpdate()
{
    boss_PaletteFade_update(&lights);
    Pulse_update(&spinner);
    boss_PaletteFade_setPosition(&lights, spinner.pulse);
}

/* self->getWorldMatrix(). matching device: as the matrix that unitMatrix returns, so that both use the same place. */
static inline PlaceMatrix worldRowsOf(boss_bossBase *self)
{
    typedef PlaceMatrix (*Function)(boss_bossBase *);
    return (*(Function **)self)[0x2C / 4](self);
}

/* It can be hit in a box of 30 in each direction. */
void boss_WeakPointGoli2::doPreDraw()
{
    u128 size = vector(30.0f, 30.0f, 30.0f, 0.0f);
    PlaceMatrix unit = unitMatrix();
    collision_addBox(4, worldRowsOf(this).w, &unit, size, this, 0);
}

/* The hits add up; at most two in a second show an effect. */
s32 boss_WeakPointGoli2::onHit(Entity *source, s32, const Hit *hit)
{
    /* matching device: the result stays in v0. */
    register s32 result asm("v0") = 0;
    if (isAlive(this) && source != owner) {
        Pulse_onHit(&spinner);
        boss_Attachment_start(&struckSound);
        result = 0;
        if (!(damage >= 50.0f)) {
            if (boss_bossBase_getTime(this, BOSS_STEP) >= 0.5f) {
                playWeakPointHit((u128 &)origin, (u128 &)hit->direction, 3.0f, 3.0f);
                boss_Attachment_start(&struck);
                boss_bossBase_resetTime(this, BOSS_STEP);
            }
            result = 1;
            damage += hit->power;
            if (!(damage < 50.0f)) {
                boss_Attachment_start(&broken);
                boss_Attachment_start(&broken2);
                boss_Attachment_start(&brokenSound);
                result = 1;
                scenery->visible = 0;
            }
        }
    }
    return result;
}

WorldMatrix boss_WeakPointGoli2::getWorldMatrix()
{
    WorldMatrix matrix = boss_getPointMatrix(boss_Puppet_getModel(owner->model), node) * rotationAboutX(spinner.angle)
        * scaling(spinner.scale);
    (u128 &)origin = matrix.row[3].q;
    return matrix;
}

/* ---- The time between two shots ----------------------------------------------------------------------------------------- */

extern "C" void boss_MissileTimes_count(boss_MissileTimes *self)
{
    self->isDue = false;
    if (self->runs) {
        self->time += game_pictureTime;
        if (self->time >= 2.5f) {
            self->time = 0.0f;
            self->isDue = true;
        }
    }
}

extern "C" void boss_ReturnShotTimes_count(boss_ReturnShotTimes *self)
{
    self->isDue = false;
    if (self->runs) {
        self->time += game_pictureTime;
        if (self->time >= 5.0f) {
            self->time = 0.0f;
            self->isDue = true;
        }
    }
}

extern "C" void boss_CannonTimes_count(boss_CannonTimes *self)
{
    self->isDue = false;
    if (self->runs) {
        self->time += game_pictureTime;
        if (self->time >= 0.7f) {
            self->time = 0.0f;
            self->isDue = true;
        }
    }
}

/* ---- The missiles ------------------------------------------------------------------------------------------------------- */

const char *boss_MissileGoli2::getStateName(s32 number)
{
    if (number < 1)
        return boss_MissileGoli2_stateNames[number];
    return 0;
}

/* Takes an object out of the present scene. */
static inline void removeFromScene(SceneryModel *const &model, Octaword &name)
{
    void *scenes = getSceneManager();
    writeName(&name, "default");
    Scene_deleteModel(SceneManager_find(scenes, name), model);
}

void boss_MissileGoli2::onKill()
{
    boss_bossBase_releaseModels(this);
    Octaword name;
    removeFromScene(innerMark, name);
    removeFromScene(outerMark, name);
    innerMark = 0;
    outerMark = 0;
}

void boss_MissileGoli2::doUpdate()
{
    switch (bossState) {
    case MISSILE_GOLI2_IDLE:
        break;
    case MISSILE_GOLI2_FALL:
        boss_MissileGoli2_stateFall(this);
        break;
    }
}

static inline WorldMatrix rotationAboutY(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(cosine, 0.0f, -sine, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(sine, 0.0f, cosine, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

/* Puts the two rings of the aim on the back of the turtle. */
void boss_MissileGoli2::doPreDraw()
{
    Model_setMatrix(outerMark, plainTranslation(target) * rotationAboutY(markAngle) * scaling(vectorMixed(markSize, 1.0f, markSize, 0.0f)));
    Model_setMatrix(innerMark, plainTranslation(target) * rotationAboutY(-markAngle) * scaling(vectorMixed(2.0f, 2.0f, 2.0f, 0.0f)));
}

/* Twice its size, with its Y axis along direction. */
WorldMatrix boss_MissileGoli2::getWorldMatrix()
{
    return placeRows((u128 &)origin) * rotationOf(turnBetween((Vec)vector(0.0f, 1.0f, 0.0f, 0.0f), direction))
        * scaling(2.0f);
}

static inline f32 largerOf(f32 a, f32 b) { return a >? b; }

/* It falls for about one second, faster and faster, while the outer ring shrinks to half its size. 10 above the back of the turtle
 * (height 14.3) it explodes there. */
extern "C" void boss_MissileGoli2_stateFall(boss_MissileGoli2 *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_Attachment_start(&self->flySound);
        self->origin = add((Vec)vectorUpperFirst(0.0f, 200.0f, 0.0f, 0.0f), self->origin);
#ifndef VERSION_SCPS_15096
        self->scenery->visible = 1;
#endif
        boss_Attachment_start(&self->jet);
        self->acceleration = self->speed = -120.0f;
        boss_bossBase_advance(self, BOSS_STEP);
        self->target = withHeight((u128 &)self->origin, 14.3f);
        break;
    case 1:
        self->speed += self->acceleration * self->frameTime;
        ((IndexedVector &)self->origin)[1] = ((IndexedVector &)self->origin)[1] + self->speed * self->frameTime;
        self->markSize = largerOf(0.5f, self->markSize - self->frameTime * 0.5f);
        if (((IndexedVector &)self->origin)[1] <= 24.3f) {
            Entity_kill(self);
            u128 up = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
            u128 position = bits(subtract((Vec)(u128 &)self->origin, (Vec)vectorUpperFirst(0.0f, 10.0f, 0.0f, 0.0f)));
            Octaword unused;    /* matching device: leaves room before the name */
            Exploade_create(Octaword_fromText("MissileExp"), "goli_missile", position, up, self);
            cameras_shake(0.5f, 5.0f, 0.5f, 0.0f);
            boss_Attachment_start(&self->hitSound);
        }
        break;
    case 2:
        break;
    }
}

/* It explodes as soon as it touches the player. */
void boss_MissileGoli2::interact()
{
    WorldMatrix matrix;
    FoundShapes found;
    f32 radius = 5.0f;
    writeWorldMatrix(&matrix, this);
    Vec place = (Vec)matrix.row[3].q;
    u128 from = bits(add(place, (Vec)vector(0.0f, radius, 0.0f, 0.0f)));
    writeWorldMatrix(&matrix, this);
    writeShapesOnThickLine(&found, from, matrix.row[3].q, radius, 0, 4);
    if ((bool &)found.pad[0]) {
        for (s32 i = 0; i < found.count; ++i) {
            if (isPlayer(found.entries[i].object)) {
                Entity_kill(this);
                Octaword name = Octaword_fromText("MissileExp");
                u128 position = bits(subtract((Vec)(u128 &)origin, (Vec)vector(0.0f, 10.0f, 0.0f, 0.0f)));
                Exploade_create(name, "goli_missile", position, simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), this);
                cameras_shake(0.5f, 5.0f, 0.5f, 0.0f);
                boss_Attachment_start(&hitSound);
            }
        }
    }
}

/* ---- The lasers --------------------------------------------------------------------------------------------------------- */

extern "C" void boss_LaserGoli2_initEffects(boss_LaserGoli2 *self, s32 look)
{
    if (look == 0) {
        boss_Effect_init(&self->tip, self, "fx_sp1_laser12_m", 0, 0x70);
        boss_Effect_init(&self->muzzle, self, "fx_sp1_laser13_m", 0, 0x70);
        boss_Effect_init(&self->muzzle2, self, "fx_sp1_laser14_m", 0, 0x70);
        boss_Effect_init(&self->struck, self, "fx_sp1_laser15_m", 0, 0x70);
    } else {
        boss_Effect_init(&self->tip, self, "fx_sp1_laser22_m", 0, 0x70);
        boss_Effect_init(&self->muzzle, self, "fx_sp1_laser33_m", 0, 0x70);
        boss_Effect_init(&self->muzzle2, self, "fx_sp1_laser44_m", 0, 0x70);
        boss_Effect_init(&self->struck, self, "fx_sp1_laser55_m", 0, 0x70);
    }
    boss_Attachment_setStopsWithIt(&self->tip, 1);
    boss_Attachment_setStopsWithIt(&self->muzzle, 1);
    boss_Attachment_setStopsWithIt(&self->muzzle2, 1);
    boss_Attachment_setStopsWithIt(&self->struck, 1);
}

const char *boss_LaserGoli2::getStateName(s32 number)
{
    if (number < 3)
        return boss_LaserGoli2_stateNames[number];
    return 0;
}

void boss_LaserGoli2::onKill()
{
    boss_bossBase_releaseModels(this);
}

/* The model of the ray is 10 units long. */
WorldMatrix boss_LaserGoli2::getWorldMatrix()
{
    return (WorldMatrix &)boss_Goliac2_stageToWorld * rowMatrix((Vec)(u128 &)origin) * boss_makeLookMatrix(direction)
        * scaling(vectorMixed(width, width, length * 0.1f, 0.0f));
}

/* Longer than 50 units it hurts the player with 10. The hit is a new one in each frame. */
void boss_LaserGoli2::interact()
{
    if (length <= 50.0f)
        return;
    Vec end = add(origin, times(direction, length));
    Vec from = transform(boss_Goliac2_stageToWorld, origin);
    Vec to = transform(boss_Goliac2_stageToWorld, end);
    FoundShapes found;
    writeShapesOnThickLine(&found, (u128)from, (u128)to, 5.0f, this, 4);
    boss_LaserGoli2 *self = this;
    for (s32 i = 0; i < found.count; ++i) {
        Entity *target = found.entries[i].object;
        if (isPlayer(target)) {
            s32 shape = found.entries[i].shape;
#ifdef VERSION_SCPS_15096
            NewHit hit((u128)0, 10.0f, 0, nextSerial());
#else
            Vec zero = __builtin_mips5900_vsub(15, vuUnitW, vuUnitW, vuUnitW);
            NewHit hit(bits(subtract(zero, self->direction)), 10.0f, 0, nextSerial());
#endif
            /* matching device: the answer is compared with 1 by its bits. */
            if ((target->onHit(self, shape, (const Hit *)&hit) ^ 1) == 0) {
                boss_Attachment_start(&self->struck);
                boss_Effect_setPosition(&self->struck, (u128 &)target->position);
                boss_Effect_setDirection(&self->struck, vectorUpperFirst(0.0f, 1.0f, 0.0f, 0.0f));
            }
        }
    }
}

/* out = v times a matrix with these rows. matching device: a macro, so that the rows stay in their registers. */
#define TRANSFORM_BY(out, x, y, z, w, v)                                    \
    {                                                                       \
        Vec from = v;                                                       \
        Vec sum = __builtin_mips5900_vmulbc(15, x, from, 1, from);          \
        sum = __builtin_mips5900_vmaddbc(15, sum, y, from, 2, from);        \
        sum = __builtin_mips5900_vmaddbc(15, sum, z, from, 4, from);        \
        out = __builtin_mips5900_vmaddbc(15, sum, w, from, 8, from);        \
    }

/* Follows its point of the arm. */
void boss_LaserGoli2::doUpdate()
{
    switch (bossState) {
    case LASER_GOLI2_IDLE:
        break;
    case LASER_GOLI2_FIRE:
        boss_LaserGoli2_stateFire(this);
        break;
    case LASER_GOLI2_STOP:
        boss_LaserGoli2_stateStop(this);
        break;
    }
    StageMatrix point = pointMatrix(skeleton, node);
    /* matching device: the rows of the two matrices stay in these registers. */
    register Vec y asm("vf8") = (Vec)point.row[1];
    register Vec z asm("vf5") = (Vec)point.row[2];
    register Vec w asm("vf2") = (Vec)point.row[3];
    /* Two pairs that make the vectors (0, 0, 0, 1) and (0, 1, 0, 0): the point itself and its Y axis. */
    register Words zeros asm("t5");
    Words one;
    asm("ppacw %0,%1,%2" : "=r"(zeros) : "r"(0.0f), "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(one) : "r"(1.0f), "r"(0.0f));
    Vec place, towards;
    TRANSFORM_BY(place, (Vec)point.row[0], y, z, w, (Vec)__builtin_mips5900_ppacw(one, zeros));
    TRANSFORM_BY(towards, (Vec)point.row[0], y, z, w, (Vec)__builtin_mips5900_ppacw(zeros, one));

    register Vec stageX asm("vf6") = *(Vec *)&boss_Goliac2_worldToStage.row[0];
    Vec stageW;
    asm("lqc2 %0,%1" : "=j"(stageW) : "m"(boss_Goliac2_worldToStage.row[3]), "j"(towards));
    TRANSFORM_BY(origin, stageX, (Vec)boss_Goliac2_worldToStage.row[1], (Vec)boss_Goliac2_worldToStage.row[2], stageW, place);
    direction = transform(boss_Goliac2_worldToStage, towards);
}

/* From the space of the stage to the world. matching device: the matrix by its name. */
static inline u128 toWorld(Vec v)
{
    Vec sum = __builtin_mips5900_vmulbc(15, (Vec)boss_Goliac2_stageToWorld.row[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)boss_Goliac2_stageToWorld.row[1], v, 2, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)boss_Goliac2_stageToWorld.row[2], v, 4, v);
    return (u128)__builtin_mips5900_vmaddbc(15, sum, (Vec)boss_Goliac2_stageToWorld.row[3], v, 8, v);
}

/* Puts the effects at both ends. */
void boss_LaserGoli2::doPreDraw()
{
    f32 distance = length;
    Vec from = origin;
    Vec towards = direction;
    Vec end = add(from, times(towards, distance));
    u128 start = toWorld(from);
    boss_Effect_setPosition(&tip, toWorld(end));
    boss_Effect_setPosition(&muzzle, start);
    boss_Effect_setPosition(&muzzle2, start);
    boss_Effect_setUniformScale(&tip, width);
    boss_Effect_setUniformScale(&muzzle, width);
    boss_Effect_setUniformScale(&muzzle2, width);
    asm("");    /* matching device: the last call stays a call, not a jump */
}

/* After one second it grows by 500 units per second. */
extern "C" void boss_LaserGoli2_stateFire(boss_LaserGoli2 *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_Attachment_stop(&self->tip);
        boss_Attachment_stop(&self->muzzle);
        boss_Attachment_stop(&self->muzzle2);
        self->width = 2.0f;
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->tip);
        boss_Attachment_start(&self->muzzle);
        boss_Attachment_startAfter(&self->muzzle2, 1.0f);
        self->stepDelay = 1.0f;
        break;
    case 1:
        self->length += self->frameTime * 500.0f;
        break;
    case 2:
        break;
    }
}

/* It loses its width within two seconds; one that is still short ends at once. */
extern "C" void boss_LaserGoli2_stateStop(boss_LaserGoli2 *self)
{
    switch (self->activeStep()) {
    case 0:
        if (self->length <= 100.0f) {
            boss_Effect_kill(&self->tip);
            boss_Effect_kill(&self->muzzle);
            boss_Effect_kill(&self->muzzle2);
        } else {
            self->width -= self->frameTime;
            if (!(self->width <= 0.0f))
                break;
        }
        Entity_kill(self);
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        break;
    case 2:
        break;
    }
}
