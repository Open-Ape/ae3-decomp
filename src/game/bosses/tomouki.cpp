/*
 * Tomouki in his robot (stage boss6): the robot with its states, its missile and its beam. The header says what the classes are;
 * docs/game/bosses.md describes the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/tomouki.h"
#include "game/bosses/goliac_local.h"

/* The part "player" of the player. */
struct PlayerPart {
    virtual s32 getState();
};

enum { PLAYER_RIDING = 0x29 };      /* the player is in a vehicle */

/* The iterator of the vector of objects. */
struct SceneryIterator {
    SceneryModel **place;

    explicit SceneryIterator(SceneryModel **const &p) : place(p) {}
    SceneryModel **const &base() const { return place; }
    SceneryIterator &operator++() { ++place; return *this; }
};

extern "C" {
extern boss_MotionEntry boss_TomoukiTestRobo_motions[21];
extern const char *boss_TomoukiTestRobo_partNames[9];
extern const char *boss_TomoukiTestRobo_partNodes[9];
extern const char *const boss_TomoukiTestRobo_keyPalettes[2];
extern const char *const boss_TomoukiTestRobo_stateNames[9];
extern const char *const boss_MissileTomouki_stateNames[1];
extern const char *const boss_Beam_stateNames[2];
extern s32 boss_TomoukiTestRobo_pauseFrames;
extern s64 D_006A2F28;                  /* counts the blows: Hit::serial */

s32 Exdbb_TomoukiParam_getTypeName();                    /* the type of b_TomoukiParam.exdb */
boss_TomoukiParam *Exdbb_TomoukiParam_getRow(s32 table, s32 row);
void *findDamageReceiver(const Octaword &boss); /* how the kinds of hits work on a boss */
f32 boss_getGeneralFloatByName(const char *row, s32 column); /* a number of b_GenelalFloatTbl.exdb */
void stageCommand_clearStage(s32 withResults);     /* the stage is won: goes on with clearStage, or with clearStageDirect for 0 */
s32 boss_Cutin_create(const char *picture, u8 releasesPlayer, f32 delay); /* a picture slides over the screen, the game stops */
void screenGhost_start(f32 seconds, f32 strength); /* an effect on the whole picture */
void boss_resetPlayCamera(f32 seconds);        /* back to the camera behind the player */

Entity *getPlayer();
void Entity_kill(Entity *entity);
void boss_DebugMenus_release(boss_DebugMenus *menus); /* frees them */
void FoundObjects_constructInCapsule(FoundShapes *out, u128 from, u128 to, f32 radius, Entity *finder, s32 mask); /* the shapes near a line */

/* the scenes and their objects */
void *getSceneManager();                  /* the scenes that are loaded */
void *SceneManager_find(void *scenes, const Octaword &name);
SceneryModel *Scene_createModel(void *scene, const Octaword &object, const struct UnitMatrix &matrix, s32 mode); /* puts an object into it */
void Scene_deleteModel(void *scene, SceneryModel *model); /* takes it out */

/* the vector of the parts */
void *malloc(u32);
void free(void *);
void *memmove(void *, const void *, u32);
void *malloc_alloc_oom_malloc(u32 size);          /* asks for memory again when malloc has failed */
void std_vector_SceneryModel_insertAux(boss_TomoukiParts *self, SceneryIterator place, SceneryModel *const &model);
SceneryModel **std_vector_SceneryModel_copyBackward(SceneryModel **first, SceneryModel **last, SceneryModel **end);
void std_vector_SceneryModel_deallocate(SceneryModel **array, s32 count);
void std_vector_SceneryModel_pushBack(boss_TomoukiParts *self, SceneryModel *const &model);

/* energy and hits */
void boss_Energy_init(boss_Energy *self, const char *name, s32 exact, f32 full);
void boss_Energy_addToDebugMenu(boss_Energy *self, Entity *owner, boss_DebugMenus *menus); /* shows it in the debug menu */
void boss_PlayerEnergy_watch(boss_PlayerEnergy *self, boss_PlayerListener *listener); /* tells the listener */
void boss_HitReaction_report(boss_HitReaction *self, boss_HitListener *listener); /* tells the listener what the hits did */
void boss_HitReaction_hit(boss_HitReaction *self, f32 power); /* counts a hit */
void boss_HitReaction_setFlinches(boss_HitReaction *self, s32 flinches);
void boss_HitReaction_setAddsUp(boss_HitReaction *self, s32 addsUp);
void boss_ColorFlash_apply(boss_ColorFlash *self); /* gives the model its color */
Hit boss_makeHit(const char *attack, u128 direction, u128 position, s64 serial); /* the hit of an attack in boss_attack_damage.exdb */
void boss_HitList_clear(boss_HitList *self); /* empties it */
void boss_HitList_deliver(boss_HitList *self); /* delivers the hits */
void boss_DebugMenus_setTitle(boss_DebugMenus *menus, s32 page, const char *title);

/* effects and sounds */
s32 EffectHandle_isAlive(s32 *handle);         /* the effect still runs */
void boss_Attachment_setStopsWithIt(boss_Attachment *self, s32 stopsWithIt);
void boss_Effect_setUniformScale(boss_Effect *self, f32 scale);
void boss_Effect_setDirection(boss_Effect *self, u128 direction);
void boss_Effect_setMatrix(boss_Effect *self, const WorldMatrix *matrix); /* a matrix of its own behind the one of its point */
boss_Sound *boss_pickSound(s32 silence, boss_Sound *a, boss_Sound *b, boss_Sound *c, boss_Sound *d, boss_Sound *e); /* picks one at random; silence: how often none */

/* models and motions */
bool boss_Puppet_hasPlayed(PuppetModel *model, const char *motion); /* this motion is over; 0 for any */
void boss_Puppet_playPair(PuppetModel *model, const char *first, const char *second); /* two motions together, mixed by pairWeight */
void boss_Puppet_fadeTo(PuppetModel *model, const char *motion); /* from two motions over to one */
s32 Animator_lookUpNode(void *animator, const Octaword &joint, s32 first); /* the number of a joint */
WorldMatrix *Animator_getLocalMtxArray(void *animator); /* the matrices of the joints, each from the one above it (probably) */
WorldMatrix *Animator_getModelMtxArray(void *animator); /* the matrices of the joints from the model */

/* vectors and matrices */
f32 boss_getAngleBetween(u128 a, u128 b);      /* the angle about Y between two directions */
s32 boss_isLongerThan(u128 v, f32 limit);   /* v is longer than limit */
u128 boss_limitLength(u128 v, f32 limit);  /* v, not longer than about limit */
f32 Vector_dot(u128 a, u128 b);      /* the product of two vectors */
u128 multiplyMatrixVector(const WorldMatrix *m, u128 v); /* m * v */
u128 simd_withW(u128 v, f32 w);      /* v with another fourth number */
WorldMatrix *Matrix_fromQuaternion(WorldMatrix *out, Vec quaternion); /* the matrix of a rotation */
WorldMatrix *Matrix_makeView(WorldMatrix *out, u128 eye, u128 target, u128 up); /* the view from eye to target */
WorldMatrix *Matrix_invert(WorldMatrix *out, const WorldMatrix *m); /* the inverse matrix */

/* curves */
void Curve_setFourPoints(boss_Curve *self, u128 start, Vec second, Vec third, Vec end, s32 closed);
s32 Curve_move(boss_Curve *self, f32 length); /* moves on by a length */
u128 Curve_calculatePoint(boss_Curve *self);   /* works out the point */
u128 Curve_calculateTangent(boss_Curve *self);   /* and the tangent */
}

static inline s64 nextSerial() { return D_006A2F28++; }

/* The part of a model that moves its joints. */
static inline void *animatorOf(void *skeleton) { return *(void **)((u8 *)skeleton + 0xFC); }

static inline boss_Puppet *puppetOf(boss_bossBase *self) { return (boss_Puppet *)self->model; }

/* Takes an object out of the present scene. */
static inline void removeFromScene(SceneryModel *const &model)
{
    Octaword name;
    void *scenes = getSceneManager();
    Octaword_write(&name, "default");
    Scene_deleteModel(SceneManager_find(scenes, name), model);
}

/* Begins a state at its first step. */
static inline void begin(boss_bossBase *self, s32 state, bool resetStep = true)
{
    boss_bossBase_setState(self, state, resetStep);
}

/* ---- Manager and motions ------------------------------------------------------------------------------------------------ */

boss_ManagerTomouki *boss_ManagerTomouki_create(const Octaword &name)
{
    boss_ManagerTomouki *self = new boss_ManagerTomouki(name);
    self->boss = new boss_TomoukiTestRobo;
    return self;
}

/* Fills the table of motions at the start of the program. In the original the compiler makes this from the table. */
extern "C" void boss_Tomouki_staticInit(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        boss_MotionEntry *motions = boss_TomoukiTestRobo_motions;

        SET_MOTION(motions[0], "Taiki", "bos_tom_taiki1_m", true);
        SET_MOTION(motions[1], "Run", "bos_tom_run1_m", false);
        SET_MOTION(motions[2], "RunFR", "bos_tom_runFR_m", false);
        SET_MOTION(motions[3], "RunFL", "bos_tom_runFL_m", false);
        SET_MOTION(motions[4], "RunBR", "bos_tom_runBR_m", false);
        SET_MOTION(motions[5], "RunBL", "bos_tom_runBL_m", false);
        SET_MOTION_THEN(motions[6], "Beam", "bos_tom_beam1_m", "BeamLoop");
        SET_MOTION(motions[7], "BeamLoop", "bos_tom_beam2_m", true);
        SET_MOTION(motions[8], "BeamEnd", "bos_tom_beam3_m", false);
        SET_MOTION_THEN(motions[9], "Beam1", "bos_tom_beam1_m", "Beam1Loop");
        SET_MOTION(motions[10], "Beam1Loop", "bos_tom_beam15_2_m", true);
        SET_MOTION(motions[11], "Beam1End", "bos_tom_beam15_3_m", false);
        SET_MOTION_THEN(motions[12], "Beam2", "bos_tom_beam1_m", "Beam2Loop");
        SET_MOTION(motions[13], "Beam2Loop", "bos_tom_beam30_2_m", true);
        SET_MOTION(motions[14], "Beam2End", "bos_tom_beam30_3_m", false);
        SET_MOTION(motions[15], "Down", "bos_tom_yarareF11_m", false);
        SET_MOTION_THEN(motions[16], "Down0", "bos_tom_yarareF12_m", "Taiki");
        SET_MOTION(motions[17], "DamageB", "bos_tom_yarareB1_m", false);
        SET_MOTION(motions[18], "DamageL", "bos_tom_yarareL1_m", false);
        SET_MOTION(motions[19], "DamageR", "bos_tom_yarareR1_m", false);
        SET_MOTION(motions[20], "Explosion", "bos_tom_yarareF11_m", false);
    }
}

extern "C" void boss_Tomouki_globalInit()
{
    boss_Tomouki_staticInit(1, 0xFFFF);
}

/* ---- The robot -------------------------------------------------------------------------------------------------------- */

inline boss_TomoukiTestRobo::boss_TomoukiTestRobo()
    : boss_bossBase(nameOf(Octaword_fromText("TomoukiTestRobo")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), key(this),
      energy(this), flash(this), resistances(findDamageReceiver(Octaword_fromText("boss6"))), burstPhase(0), shotFrames(0),
      burstFrames(0), burstMissiles(0), beam(0)
{
    s32 table = configPool_findTable("b_TomoukiParam.exdb", Exdbb_TomoukiParam_getTypeName());
    boss_TomoukiParam *parameters = Exdbb_TomoukiParam_getRow(table, boss_isRematch());
    hpMax = parameters->hpMax;
    f32 *moveSetting = &moveSpeed;
    *moveSetting = parameters->MoveSpeed;
    f32 *turnSetting = &turnSpeed;
    *turnSetting = parameters->TurnSpeed;
    damageBlinking = parameters->damageBlinking;
    pushTime = 0.5f;
    pushSpeed = 10.0f;
    roller[0].place = vector(-20.0f, 0.0f, 0.0f, 0.0f);
    roller[1].place = vector(20.0f, 0.0f, 0.0f, 0.0f);
    roller[0].speed = 0.0f;
    roller[1].speed = 0.0f;
    (u128 &)origin = vector(0.0f, 0.0f, 300.0f, 0.0f);
    (u128 &)direction = vector(0.0f, 0.0f, -1.0f, 0.0f);

    model = new boss_Puppet(this, Octaword_fromText("bos_tom_body_m"), boss_TomoukiTestRobo_motions, 21);
    Puppet_addShapes(model, Octaword_fromText("col_tom_body_m"));
    Puppet_addCollision(model, Octaword_fromText("col_tom_body_m"));
    puppetOf(this)->castsShadow() = true;
    puppetOf(this)->shadowHeight() = 200.0f;
    puppetOf(this)->shadowSize() = 30.0f;
    flash.skeleton = boss_Puppet_getModel(model);
    keyModel = boss_bossBase_createScenery(this, "default", "parts_zenmai");
    Pulse_start(&key);
    boss_PaletteFade_init(&keyLights, keyModel, "meka_zenmai_o", boss_TomoukiTestRobo_keyPalettes, 2);
    unknown_79 = true;
    entersShapes = true;
    boss_TomoukiTestRobo_initEffects(this);
    goal = vector(0.0f, 0.0f, 0.0f, 0.0f);
    looksAtPlayer = true;
    unknown_1EA = true;
    headGoal = 0.0f;
    headAngle = 0.0f;
    addParts(parts, &energy, &push);
    boss_DebugMenus_setTitle(&debugMenus, 1, "移動系");
    boss_DebugMenus_addFloat(&debugMenus, 1.0f, -largestNumber(), largestNumber(), this, 1, "移動速度", moveSetting);
    boss_DebugMenus_addFloat(&debugMenus, 1.0f, -largestNumber(), largestNumber(), this, 1, "旋回速度", turnSetting);
    boss_Energy_addToDebugMenu(&energy, this, &debugMenus);
    boss_Energy_init(&energy, "tomoukiHP", 0, hpMax);
    shoots = false;
    firesMissile = false;
    armAngle = 0.0f;
    boss_bossBase_setState(this, TOMOUKI_RUN, true);
    runTime = 0.0f;
    unknown_7B = true;
    boss_Attachment_start(&voiceEntrance);
    boss_HitReaction_setFlinches(&reaction, 1);
    boss_HitReaction_setAddsUp(&reaction, 1);
}

/* The unit matrix. matching device: the order of the eight stores of both copies. */
struct UnitMatrix {
    Words x, y, z, w;
    struct Uninitialized {};

    UnitMatrix(Uninitialized) {}
    UnitMatrix()
    {
        UnitMatrix m = UnitMatrix(Uninitialized());
        Matrix_construct(&m);
        Doublewords zero = (Doublewords)(s128)0;
        Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
        Doublewords second = __builtin_mips5900_pcpyud(last, zero);
        Words first, third;
        m.y = (Words)second;
        first = __builtin_mips5900_prot3w((Words)second);
        x = first;
        m.x = first;
        y = m.y;
        third = __builtin_mips5900_prot3w(first);
        m.z = third;
        m.w = (Words)last;
        z = m.z;
        w = m.w;
    }
};

inline boss_TomoukiParts::boss_TomoukiParts()
{
    /* matching device: the place of the allocator of the vector. */
    u8 allocator[16] __attribute__((aligned(16)));
    first = 0;
    last = 0;
    limit = 0;
    for (s32 i = 0; i < 9; ++i) {
        void *scenes = getSceneManager();
        const Octaword &sceneName = Octaword_fromText("default");
        void *scene = SceneManager_find(scenes, sceneName);
        const Octaword &name = Octaword_fromText(boss_TomoukiTestRobo_partNames[i]);
        SceneryModel *model = Scene_createModel(scene, name, UnitMatrix(), 0);
        std_vector_SceneryModel_pushBack(this, model);
    }
}

/* A turn of one radian about X. matching device: m is the place where it is made. */
static inline void makeTurn(WorldMatrix &out, WorldMatrix &m)
{
    Matrix_construct(&m);
    f32 sine = fastSin(-1.0f);
    f32 cosine = fastCos(-1.0f);
    u128 x = vector(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, cosine, sine, 0.0f);
    u128 z = simd_Vector_make(0.0f, -sine, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    out.row[0] = m.row[0];
    out.row[1] = m.row[1];
    out.row[2] = m.row[2];
    out.row[3] = m.row[3];
}

static inline WorldMatrix *newMatrix()
{
    WorldMatrix *m = new WorldMatrix;
    Matrix_construct(m);
    return m;
}

static inline void writeOffset(boss_Effect &effect, const WorldMatrix &value)
{
    *(WorldMatrix *)effect.offset = value;
}

extern "C" void boss_TomoukiTestRobo_initEffects(boss_TomoukiTestRobo *self)
{
    WorldMatrix a, b;

    boss_Effect_init(&self->sparksL, self, "fx_bs6_rollerSpk1_m", 8, 8);
    boss_Effect_init(&self->sparksR, self, "fx_bs6_rollerSpk1_m", 8, 8);
    boss_Effect_init(&self->smokeL, self, "fx_bs6_rollerSmk1_m", 8, 8);
    boss_Effect_init(&self->smokeR, self, "fx_bs6_rollerSmk1_m", 8, 8);
    boss_Attachment_setNode(&self->sparksL, "mark_parts_tireL");
    self->sparksL.usesOffset = true;
    makeTurn(a, b);
    if (!self->sparksL.offset)
        self->sparksL.offset = newMatrix();
    writeOffset(self->sparksL, a);
    boss_Attachment_setNode(&self->sparksR, "mark_parts_tireR");
    self->sparksR.usesOffset = true;
    makeTurn(b, a);
    if (!self->sparksR.offset)
        self->sparksR.offset = newMatrix();
    writeOffset(self->sparksR, b);
    boss_Effect_init(&self->weakHit, self, "fx_com_weak_hit", 0, 0x80);
    self->weakHit.usesOffset = true;
    Matrix_construct(&a);
    Vec v = (Vec)simd_Vector_make(2.0f, 2.0f, 2.0f, 0.0f);
    ScaleMatrix &first = (ScaleMatrix &)a, &copy = (ScaleMatrix &)b;
    /* matching device: the order of the rows, and the test for the matrix before them. */
    register Vec z asm("vf3") = __builtin_mips5900_vsub(11, v, v, v);
    Vec x = __builtin_mips5900_vsub(14, v, v, v);
    register const WorldMatrix *present asm("t6") = self->weakHit.offset;
    asm("" : : "j"(z), "j"(x), "r"(present) : "memory");
    copy.row[3] = vuUnitW;
    first.row[3] = vuUnitW;
    copy.row[2] = z;
    asm("" : "+j"(v) : "m"(copy.row[3]), "m"(first.row[3]), "m"(copy.row[2]));
    v = __builtin_mips5900_vsub(13, v, v, v);
    first.row[1] = v;
    first.row[2] = z;
    first.row[0] = x;
    copy.row[0] = x;
    copy.row[1] = v;
    if (!present)
        self->weakHit.offset = newMatrix();
    writeOffset(self->weakHit, b);
    boss_Attachment_setNode(&self->smokeL, "mark_parts_tireL");
    boss_Attachment_setNode(&self->smokeR, "mark_parts_tireR");
    boss_Effect_init(&self->boosterL, self, "fx_bs6_booster1_m", 8, 8);
    boss_Attachment_setNode(&self->boosterL, "mark_boosterL");
    self->boosterL.usesOffset = true;
    boss_Effect_init(&self->boosterR, self, "fx_bs6_booster1_m", 8, 8);
    boss_Attachment_setNode(&self->boosterR, "mark_boosterR");
    self->boosterR.usesOffset = true;
    boss_Attachment_start(&self->boosterL);
    boss_Attachment_start(&self->boosterR);
    boss_Effect_init(&self->barrier, self, "fx_bs6_barrier1_m", 1, 1);
    boss_Effect_init(&self->smallExplosion, self, "fx_bs6_koExp1_m", 0, 0x10);
    boss_Effect_init(&self->fall, self, "fx_bs6_down1_m", 1, 1);
    boss_Sound_init(&self->voiceShot, self, "BOS9100", 1);
    boss_Sound_init(&self->voiceBurst, self, "BOS9101", 1);
    boss_Sound_init(&self->voiceBeam, self, "BOS9102", 1);
    boss_Sound_init(&self->voice9103, self, "BOS9103", 1);
    boss_Sound_init(&self->voice9105, self, "BOS9105", 1);
    boss_Sound_init(&self->voice9106, self, "BOS9106", 1);
    boss_Sound_init(&self->voiceHurt1, self, "BOS9110", 1);
    boss_Sound_init(&self->voiceHurt2, self, "BOS9111", 1);
    boss_Sound_init(&self->voiceHurt3, self, "BOS9114", 1);
    boss_Sound_init(&self->voiceHurt4, self, "BOS9115", 1);
    boss_Sound_init(&self->voice9120, self, "BOS9120", 1);
    boss_Sound_init(&self->voiceTaunt, self, "BOS9122", 1);
    boss_Sound_init(&self->voiceEntrance, self, "BOS9124", 1);
    boss_Sound_init(&self->voice9126, self, "BOS9126", 1);
    boss_Sound_init(&self->voiceVictory, self, "BOS9131", 1);
    boss_Sound_init(&self->voice9133, self, "BOS9133", 1);
    boss_Sound_init(&self->rifleSound, self, "BOS9200", 0);
    boss_Sound_init(&self->burstSound1, self, "BOS9201", 0);
    boss_Sound_init(&self->burstSound2, self, "BOS9202", 0);
    boss_Sound_init(&self->sound9203, self, "BOS9203", 0);
    boss_Sound_init(&self->beamSound, self, "BOS9204", 0);
    boss_Sound_init(&self->startSound1, self, "BOS9205", 0);
    boss_Sound_init(&self->startSound2, self, "BOS9206", 0);
    boss_Sound_init(&self->brakeSound, self, "BOS9207", 0);
    boss_Sound_init(&self->hurtSound, self, "BOS9208", 0);
    boss_Sound_init(&self->sound9209, self, "BOS9209", 0);
    boss_Sound_init(&self->fallSound, self, "BOS9210", 0);
    boss_Sound_init(&self->standUpSound, self, "BOS9211", 0);
    boss_Sound_init(&self->noDamageSound, self, "COM3_NonDamageL", 0);
    boss_Sound_init(&self->explosionSound1, self, "COM3_Explosion", 0);
    boss_Sound_init(&self->explosionSound2, self, "ZAKO_Explosion2", 0);
    /* these voices end the one before them; the others wait */
    self->voiceHurt1.replaces = true;
    self->voiceHurt2.replaces = true;
    self->shake.seconds = 0.2f;
    self->shake.unknown_48 = 0.1f;
    self->voiceBeam.replaces = true;
    self->voiceHurt3.replaces = true;
    self->voiceHurt4.replaces = true;
    self->voice9120.replaces = true;
    self->voiceTaunt.replaces = true;
    self->voiceEntrance.replaces = true;
    self->voice9126.replaces = true;
    self->voiceVictory.replaces = true;
    self->shake.height = 1.0f;
    self->shake.swings = 1.0f;
    self->shake.runsWithoutOwner = true;
}

const char *boss_TomoukiTestRobo::getStateName(s32 number)
{
    if (number < 9)
        return boss_TomoukiTestRobo_stateNames[number];
    return 0;
}

/* The points that others aim at: 30 above the floor. */
bool boss_TomoukiTestRobo::getMatrix(u128 point, Matrix *out)
{
    static const ShortName robotTargetPoint = {"robo_target0"};
    static const ShortName targetPoint = {"target0"};

    if (equalHalf(point, (u128 &)robotTargetPoint)) {
        *(RowMatrix *)out = rowMatrix((Vec)add((u128 &)origin, vector(0.0f, 30.0f, 0.0f, 0.0f)));
        return true;
    }
    if (equalHalf(point, (u128 &)targetPoint)) {
        *(RowMatrix *)out = rowMatrix((Vec)add((u128 &)origin, vector(0.0f, 30.0f, 0.0f, 0.0f)));
        return true;
    }
    return false;
}

inline boss_TomoukiTestRobo::~boss_TomoukiTestRobo() throw()
{
    removeFromScene(keyModel);
}

void boss_TomoukiTestRobo::onInterrupt()
{
    boss_Attachment_start(boss_pickSound(0, &voiceHurt1, &voiceHurt2, &voiceHurt3, &voiceHurt4, 0));
    boss_Attachment_start(&hurtSound);
}

void boss_TomoukiTestRobo::onPlayerBeaten()
{
    boss_Attachment_start(&voiceVictory);
}

/* The model flashes, more strongly from a power of 10 on. */
void boss_TomoukiTestRobo::onDamage(f32 power)
{
    if (bossState == TOMOUKI_EXPLOSION)
        return;
    if (power >= 10.0f)
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.65f, 1.0f);
    else
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.5f, 1.0f);
}

void boss_TomoukiTestRobo::onFlinch()
{
    boss_bossBase_setState(this, TOMOUKI_DAMAGE, true);
}

void boss_TomoukiTestRobo::onKnockDown()
{
    boss_bossBase_setState(this, TOMOUKI_DAMAGE, true);
}

/* matching device: abs.s, min.s and max.s in place, so that each limit is loaded just before its use. */
static inline f32 absolute(f32 a)
{
    asm("abs.s %0,%0" : "+f"(a));
    return a;
}

static inline f32 smaller(f32 a, f32 b)
{
    asm("min.s %0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}

static inline f32 largerInPlace(f32 a, f32 b)
{
    asm("max.s %0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}

struct MadeVector : IndexedVector {
    MadeVector() {}
};

/* A matrix that the function of the game constructs. */
struct MadeMatrix {
    u128 x, y, z, w;
    MadeMatrix() { Matrix_construct(this); }
};

static inline MadeMatrix operator*(const MadeMatrix &a, const MadeMatrix &b)
{
    MadeMatrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* m * v without the position. */
static inline Vec rotate(const MadeMatrix &m, Vec v)
{
    Vec t = v;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, v, 4, t);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* v with the length 1. matching device: the result goes into the register of the square. */
static inline Vec normalizeInPlace(Vec v)
{
    Vec square = __builtin_mips5900_vmul(15, v, v, v);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, square, 1));
    square = __builtin_mips5900_vmulf(15, v, inverse, square);
    return square;
}

static inline MadeMatrix turnAboutX(f32 radians)
{
    MadeMatrix m;
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, cosine, sine, 0.0f);
    u128 z = simd_Vector_make(0.0f, -sine, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return MadeMatrix(m);
}

static inline MadeMatrix turnAboutZ(f32 radians)
{
    MadeMatrix m;
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(cosine, sine, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-sine, cosine, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return MadeMatrix(m);
}

static inline MadeMatrix scaledBy(f32 x, f32 y, f32 z)
{
    MadeMatrix m;
    u128 v = simd_Vector_make(x, y, z, 0.0f);
    Vec a = (Vec)v, b = (Vec)v, c = (Vec)v;
    m.x = (u128)__builtin_mips5900_vsub(14, a, a, a);
    m.y = (u128)__builtin_mips5900_vsub(13, b, b, b);
    m.z = (u128)__builtin_mips5900_vsub(11, c, c, c);
    m.w = (u128)vuUnitW;
    return MadeMatrix(m);
}

/* Gives one of the flames a matrix behind the one of its point. matching device: the matrix is tested through the robot, but written
 * through the address of the effect. */
template <bool isLeft> static inline void setBooster(boss_TomoukiTestRobo *self, MadeMatrix matrix)
{
    boss_Effect &effect = isLeft ? self->boosterL : self->boosterR;
    if (isLeft) {
        if (!self->boosterL.offset)
            self->boosterL.offset = (WorldMatrix *)new MadeMatrix;
    } else {
        if (!self->boosterR.offset)
            self->boosterR.offset = (WorldMatrix *)new MadeMatrix;
    }
    *(MadeMatrix *)effect.offset = matrix;
}

/* matching device: getWorldMatrix with the other type of matrix. */
struct RoboView {
    virtual ~RoboView();
    virtual void unknown_08();
    virtual void unknown_0C();
    virtual void unknown_10();
    virtual void unknown_14();
    virtual void unknown_18();
    virtual void unknown_1C();
    virtual void unknown_20();
    virtual void unknown_24();
    virtual void unknown_28();
    virtual MadeMatrix getWorldMatrix();
};

static inline MadeMatrix worldOf(boss_bossBase *self) { return ((RoboView *)self)->getWorldMatrix(); }

/* matching device: boss_getPointMatrix and Animator_getLocalMtxArray with the other type of matrix. */
#define madeMatrixOfPoint ((MadeMatrix (*)(void *, const char *))boss_getPointMatrix)
#define jointMatrices ((MadeMatrix *(*)(void *))Animator_getLocalMtxArray)

static inline s32 findJoint(void *animator, Octaword &name, const char *text)
{
    writeName(&name, text);
    return Animator_lookUpNode(animator, name, 0);
}

/* matching device: number i of a vector; an own type for each use gives it its own place on the stack. */
struct LaneRead { u128 *vector; s32 lane; u8 pad[8]; };
struct LaneWrite { u128 *vector; s32 lane; u8 pad[8]; };

static inline f32 readLane(const LaneRead &l)
{
    u128 turned;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(turned) : "r"(l.lane * 4), "r"(*l.vector));
    return firstOf((Vec)turned);
}

static inline void writeLane(LaneWrite &l, u128 *vector, s32 lane, f32 number)
{
    l.vector = vector;
    l.lane = lane;
    *vector = simd_Vector_with(*vector, lane, number);
}

/* The color without its fourth number, which becomes 1. */
static inline u128 opaqueColor(u128 color)
{
    Words z;
    /* matching device: join the new number with the third one. */
    asm("ppacw %0,%1,%2" : "=r"(z) : "r"(1.0f), "r"(color));
    return (u128)__builtin_mips5900_pcpyld((Doublewords)__builtin_mips5900_prot3w(z), (Doublewords)color);
}

/*
 * Runs the state and moves the robot. With both rollers at the same speed it goes straight on; otherwise it follows the arc on
 * which each roller makes its own way, at least 1000 in radius. Then the head and the right arm turn to the player, the shots that
 * the state asked for leave, and the flames of the boosters get as long as the robot is fast. It stays within 700 of the middle.
 */
void boss_TomoukiTestRobo::doUpdate()
{
    switch (bossState) {
    case TOMOUKI_RUN:
        boss_TomoukiTestRobo_stateRun(this);
        break;
    case TOMOUKI_STOP:
        boss_TomoukiTestRobo_stateStop(this);
        break;
    case TOMOUKI_BEAM:
        boss_TomoukiTestRobo_stateBeam(this);
        break;
    case TOMOUKI_DAMAGE:
        boss_TomoukiTestRobo_stateDamage(this);
        break;
    case TOMOUKI_EXPLOSION:
        boss_TomoukiTestRobo_stateExplosion(this);
        break;
    case TOMOUKI_MISSILE:
        if (boss_bossBase_getTime(this, BOSS_STEP) == 0.0f) {
            roller[0].speed = 0.0f;
            firesMissile = true;
            roller[1].speed = 0.0f;
        }
        break;
    case TOMOUKI_IDLE:
    case TOMOUKI_BACK:
    case TOMOUKI_CONTROLLED:
        break;
    }
    f32 leftSpeed = roller[0].speed, rightSpeed = roller[1].speed;
    boss_HitReaction_report(&reaction, this);
    boss_PlayerEnergy_watch(&playerEnergy, this);
    if (energy.energy / energy.full < 0.25f && !Random_int(gameRandom, 0, 25)) {
        boss_Effect *effect = &smallExplosion;
        Vec point = add(add(origin, times((Vec)randomDirectionInSpace(), 5.0f)), times(direction, 10.0f));
        boss_Effect_setPosition(effect, bits(add(point, (Vec)vectorMixed(0.0f, 5.0f, 0.0f, 0.0f))));
        boss_Attachment_start(effect);
    }

    f32 curve;          /* 0.5: straight on; the mixture of the two motions RunFR and RunFL */
    u128 way;           /* units per second */
    if (leftSpeed == rightSpeed) {
        curve = 0.5f;
        way = bits(times(direction, roller[0].speed));
    } else {
        f32 a = roller[0].speed, b = roller[1].speed;
        f32 distance = __builtin_sqrtf(firstOf(lengthSquared(subtract((Vec)roller[0].place, (Vec)roller[1].place))));
        f32 radius = largerInPlace(1000.0f, smaller(-1000.0f, -(distance * (a + b)) / ((b - a) + (b - a))));
        curve = (a - b) * 0.01f + 0.5f;
        curve = largerInPlace(smaller(curve, 1.0f), 0.0f);
        MadeVector points[2];       /* where the rollers are after this frame */
        for (s32 i = 0; i < 2; ++i) {
            boss_TomoukiRoller &wheel = (&roller[0])[i];
            LaneRead side;
            side.vector = &wheel.place;
            side.lane = 0;
            f32 r = radius - readLane(side);
            f32 angle = wheel.speed * frameTime / r;
            Vec v = (Vec)vectorMixed(r - fastCos(angle) * r, 0.0f, fastSin(angle) * r, 0.0f);
            points[i].q = bits(add(v, (Vec)wheel.place));
        }
        Vec middle = times(add((Vec)points[0].q, (Vec)points[1].q), 0.5f);
        {
            MadeMatrix world = worldOf(this);
            (u128 &)direction = bits(rotate(world, normalizeInPlace(cross(subtract((Vec)points[1].q, (Vec)points[0].q), (Vec)vectorMixed(0.0f, 1.0f, 0.0f, 0.0f)))));
        }
        {
            MadeMatrix world = worldOf(this);
            way = bits(rotate(world, times(middle, 1.0f / frameTime)));
        }
    }
    velocity = way;
    (u128 &)origin = bits(add(origin, times(*(Vec *)&velocity, frameTime)));
    puppetOf(this)->pairWeight() = curve;

    void *animator = animatorOf(boss_Puppet_getModel(model));
    f32 angle = boss_getAngleBetween((u128 &)direction, boss_getDirectionToPlayer((u128 &)origin));
    isPlayerAside = true;
    if (angle > -1.2566371f && angle < 1.2566371f)
        isPlayerAside = false;
    if (angle > 1.8849556f)
        angle = 3.1415927f - angle;
    if (angle < -1.8849556f)
        angle = -3.1415927f - angle;
    /* matching device: as in smaller and largerInPlace. */
    asm("min.s %0,%0,%1" : "+f"(angle) : "f"(1.2566371f));
    asm("max.s %0,%0,%1" : "+f"(angle) : "f"(-1.2566371f));
    headGoal = angle;
    if (!looksAtPlayer) {
        headGoal = 0;
        isPlayerAside = true;
    }
    headAngle += (headGoal - headAngle) * frameTime * 4.0f;
    Octaword name;
    {
        s32 joint = findJoint(animator, name, "jnt_head");
        MadeMatrix *matrix = &jointMatrices(animator)[joint];
        *matrix = jointMatrices(animator)[joint] * turnAboutX(headAngle);
    }
    armAngle = absolute(headAngle) * 0.15f;
    {
        s32 joint = findJoint(animator, name, "jnt_armR2");
        MadeMatrix *matrix = &jointMatrices(animator)[joint];
        *matrix = jointMatrices(animator)[joint] * turnAboutZ(armAngle);
    }
    {
        s32 joint = findJoint(animator, name, "jnt_armR2");
        MadeMatrix *matrix = &jointMatrices(animator)[joint];
        *matrix = jointMatrices(animator)[joint] * turnAboutZ(armAngle);
    }

    boss_ColorFlash_update(&flash);
    bool flashes = flash.colors != 0;
    u128 color = flash.color;
    if (flashes) {
        Model_enableTint(boss_Puppet_getModel(model), flashes);
        Model_setTintShare(boss_Puppet_getModel(model), fourthOf(color));
        Model_setTintColor(boss_Puppet_getModel(model), opaqueColor(color));
    }

    if (shoots) {
        shoots = false;
        MadeMatrix muzzle = madeMatrixOfPoint(boss_Puppet_getModel(model), "mark_gun");
        u128 towards = multiplyMatrixVector((WorldMatrix *)&muzzle, simd_Vector_make(0.0f, -1.0f, 0.0f, 0.0f));
        u128 from = muzzle.w;
        Octaword bullet;
        writeName(&bullet, "test");
        Bullet_create(bullet, "tomouki_rifle", from, towards, this);
        boss_Attachment_start(&rifleSound);
    }
    if (firesMissile) {
        firesMissile = false;
        MadeMatrix muzzle = madeMatrixOfPoint(boss_Puppet_getModel(model), "mark_parts_shield");
        u128 from = muzzle.w;
        u128 towards = multiplyMatrixVector((WorldMatrix *)&muzzle, simd_Vector_make(0.0f, -1.0f, 0.0f, 0.0f));
        new boss_MissileTomouki(from, towards);
    }

    (u128 &)origin = bits(add(origin, (Vec)push.step));
    {
        LaneWrite height;
        writeLane(height, &(u128 &)origin, 1, 0.0f);
    }
    if (boss_isLongerThan((u128 &)origin, 700.0f))
        (u128 &)origin = boss_limitLength((u128 &)origin, 700.0f);
    boss_PaletteFade_update(&keyLights);
    Pulse_update(&key);
    f32 size = __builtin_sqrtf(firstOf(lengthSquared((Vec)velocity))) * 0.0041666664f;
    static MadeMatrix boosterScale;
    boosterScale = scaledBy(size, size, size);
    setBooster<true>(this, boosterScale);
    setBooster<false>(this, boosterScale);
}

static inline WorldMatrix rotationAboutZ(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(cosine, sine, 0.0f, 0.0f), y = simd_Vector_make(-sine, cosine, 0.0f, 0.0f),
         z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

static inline WorldMatrix &multiplyInto(WorldMatrix *out, WorldMatrix a, const WorldMatrix &b)
{
    Matrix_construct(out);
    Matrix_multiply(out, &a, &b);
    return *out;
}

/* Puts the nine parts and the key where the points of the model are. */
void boss_TomoukiTestRobo::doPreDraw()
{
    WorldMatrix turned;
    boss_ColorFlash_apply(&flash);
    void *skeleton = boss_Puppet_getModel(model);
    SceneryModel **&bodyPart = bodyParts.first;
    for (s32 i = 0; i < 9; i++) {
        SceneryModel **models = bodyPart;
        /* matching device: load the array before the number is made into an offset. */
        asm("" : "+r"(models), "+r"(i));
        SceneryModel *part = *(SceneryModel **)((u8 *)models + ((u32)i << 2));
        WorldMatrix matrix = boss_getPointMatrix(skeleton, boss_TomoukiTestRobo_partNodes[i]);
        Model_setMatrix(part, matrix);
    }
    Puppet_setDirection(model, (u128 &)direction);
    model->scale = vectorMixed(1.1f, 1.0f, 1.1f, 0.0f);
    WorldMatrix place = multiplyInto(&turned, boss_getPointMatrix(boss_Puppet_getModel(model), "mark_parts_zenmai"), rotationAboutZ(key.angle))
        * uniformScale(key.scale);
    Model_setMatrix(keyModel, place);
}

/* While the speeds of both rollers add up to more than 30, the robot runs over a player in a ball of radius 15 right before it (attack
 * BodyAttack). */
void boss_TomoukiTestRobo::interact()
{
    boss_TomoukiTestRobo *self = this;
    /* matching device: keep the address before the comparison. */
    asm("" : "+r"(self));
    if (__builtin_fabsf(roller[0].speed + roller[1].speed) > 30.0f) {
        FoundShapes found;
        f32 radius = 15.0f;
        Vec center = add(add(self->origin, times(self->direction, radius)), (Vec)vector(0.0f, 10.0f, 0.0f, 0.0f));
        FoundObjects_constructInSphere(&found, bits(center), radius, self, 4);
        for (s32 i = 0; i < found.count; ++i) {
            Entity *target = found.entries[i].object;
            if (isPlayer(target)) {
#ifdef VERSION_SCPS_15096
                s32 shape = found.entries[i].shape;
                Hit hit = boss_makeHit("BodyAttack", 0, 0, nextSerial());
#else
                Hit hit = boss_makeHit("BodyAttack", 0, 0, nextSerial());
                s32 shape = found.entries[i].shape;
                (u128 &)hit.direction = (u128 &)self->direction;
#endif
                target->onHit(self, shape, &hit);
            }
        }
    }
}

static inline Vec negated(Vec v)
{
    Vec zero;
    zero = __builtin_mips5900_vsub(15, vuUnitW, vuUnitW, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline void pushAway(boss_TomoukiTestRobo *self, u128 towards, f32 speed, f32 seconds)
{
    (u128 &)self->push.direction = bits(normalize((Vec)towards));
    self->push.step = 0;
    self->push.speed = speed;
    self->push.time = seconds;
}

/* The energy only goes down; false if it is lower already. */
static inline bool lowerEnergy(boss_TomoukiTestRobo *self, f32 value)
{
    if (self->energy.energy < value)
        return false;
    self->energy.energy = value;
    return true;
}

static const ShortName playerPart = {"player"};

/* Only a player in a vehicle can hurt the robot; other hits just make a sound. Each hit from a vehicle pushes
 * the robot away, even while it cannot lose energy. */
s32 boss_TomoukiTestRobo::onHit(Entity *source, s32, const Hit *hit)
{
    /* matching device: the result in t5, set again on each way. */
    register s32 result asm("t5") = 0;
    if (isAlive(this) && source->kind != ENTITY_BOSS) {
        boss_HitHistory *history = &hits;
        if (!boss_HitHistory_isNew(history, hit)) {
            result = 0;
            goto done;
        }
        addHit(history, hit);
        hits.next = hits.next == 7 ? 0 : hits.next + 1;
        PlayerPart *part = (PlayerPart *)getPlayer()->query((u128 &)playerPart);
        if (part && part->getState() != PLAYER_RIDING) {
            boss_Attachment_start(&noDamageSound);
            result = 2;
            goto done;
        }
        pushAway(this, withHeight((u128 &)hit->direction, 0.0f), hit->power * pushSpeed, pushTime);
        if (!canBeHit(this)) {
            result = 2;
            goto done;
        }
        f32 power = hit->power;
        boss_HitReaction_hit(&reaction, power);
        if (lowerEnergy(this, energy.before - power)) {
            if (energy.energy / energy.full < 0.0f) {
                boss_bossBase_setState(this, TOMOUKI_EXPLOSION, true);
                result = 1;
                goto done;
            }
            hitFrom = bits(negated(hit->direction));
            result = 1;
            goto done;
        }
        result = 1;
    }
done:
    return result;
}

/* Starts an effect if it does not run. */
static inline void startOnce(boss_Effect &effect)
{
    if (!EffectHandle_isAlive(&effect.handle))
        boss_Attachment_start(&effect);
}

static inline void startSparks(boss_TomoukiTestRobo *self, boss_Effect &sparks)
{
    if (!EffectHandle_isAlive(&sparks.handle)) {
        boss_Attachment_start(&sparks);
        boss_Attachment_start(&self->startSound1);
        boss_Attachment_startAfter(&self->startSound2, 0.5f);
    }
}

/* silence: 0 always speaks, 5000 almost never. */
static inline void speak(s32 silence, boss_Sound &voice)
{
    boss_Attachment_start(boss_pickSound(silence, &voice, 0, 0, 0, 0));
}

static inline u8 isOpen(boss_bossBase *self, f32 threshold)
{
    u8 result = 0;
    if (self->unknown_7B && self->cooldown <= threshold)
        result = 1;
    return result;
}

/* Gives the rollers their speeds: the mean is moveSpeed (800 while it cannot be hit), the difference turns the robot to its goal. */
static inline __attribute__((always_inline)) void steer(boss_TomoukiTestRobo *self)
{
    LaneWrite height;
    u128 point;
    /* matching device: keep the two speeds and the threshold over the call for the angle. */
    f32 *left = &self->roller[0].speed, *right = &self->roller[1].speed;
    f32 threshold = 0.0f;
    asm("" : "+r"(left), "+r"(right), "+f"(threshold));
    self->unknown_7B = true;
    Vec way = __builtin_mips5900_vsub(15, *(Vec *)&self->goal, self->origin, *(Vec *)&self->goal);
    Vec towards = normalize(way);
    f32 turn = boss_getAngleBetween((u128 &)self->direction, (u128)towards) * 0.318309873f;    /* -1 to 1 for half a turn */
    u8 open = isOpen(self, threshold);
    f32 speed;
    if (open) {
        speed = self->moveSpeed;
        /* matching device: keep the other speed in a branch of its own. */
        asm("" : "+f"(speed));
    } else {
        speed = 800.0f;
    }
    way = __builtin_mips5900_vsub(15, *(Vec *)&self->goal, self->origin, *(Vec *)&self->goal);
    /* matching device: the registers of the two speeds and their differences. */
    register f32 correction asm("$f0") = turn * self->turnSpeed;
    register f32 leftGoal asm("$f3") = speed + correction;
    register f32 rightGoal asm("$f20") = speed - correction;
    asm("" : "+f"(leftGoal));
    register f32 leftGap asm("$f0") = leftGoal - *left;
    *left += leftGap * self->frameTime;
    register f32 rightGap asm("$f0") = rightGoal - *right;
    *right += rightGap * self->frameTime;
    if (__builtin_sqrtf(Vector_dot((u128)way, (u128)way)) < 300.0f) {
        point = randomDirectionInSpace();
        height.vector = &point;
        height.lane = 1;
        /* matching device: both stores of the new goal go through vf1. */
        register Vec flat asm("vf1") = (Vec)simd_Vector_with(point, height.lane, 0.0f);
        *(Vec *)&point = flat;
        register Vec v asm("vf2") = normalize(flat);
        asm("" : "+j"(v) : "j"(flat));
        register Vec place asm("vf1") = __builtin_mips5900_vmulf(15, v, 500.0f, v);
        asm("" : : "j"(place));
        *(Vec *)&self->goal = *(Vec *)&point = place;
    }
    if (self->runTime >= 25.0f) {
        if (self->energy.energy / self->energy.full > 0.5f)
            boss_bossBase_setState(self, TOMOUKI_STOP, true);
        else
            boss_bossBase_setState(self, TOMOUKI_BEAM, true);
        self->runTime = 0;
    }
}

/* Drives from one place to another. While the player is before it, it shoots with the rifle, twice in a second; otherwise it waits
 * for two seconds (120 frames) and fires six missiles, one in five frames. After 25 seconds the beam: with more than half of the energy it brakes first,
 * otherwise the beam comes at once. */
extern "C" void boss_TomoukiTestRobo_stateRun(boss_TomoukiTestRobo *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_Puppet_play(self->model, "RunFR");
        boss_Puppet_playPair(self->model, "RunFR", "RunFL");
        boss_bossBase_advance(self, BOSS_STEP);
        self->looksAtPlayer = true;
        startSparks(self, self->sparksL);
        startOnce(self->sparksR);
        startOnce(self->smokeL);
        startOnce(self->smokeR);
        break;
    case 1:
        steer(self);
        break;
    case 2:
        break;
    }
    switch (self->burstPhase) {
    case 0:
        if (!self->isPlayerAside) {
            if (++self->shotFrames >= 30) {
                speak(1, self->voiceShot);
                self->shoots = true;
                self->shotFrames = 0;
            }
        } else if (++boss_TomoukiTestRobo_pauseFrames == 120) {
            boss_TomoukiTestRobo_pauseFrames = 0;
            self->burstPhase = 1;
            self->burstFrames = self->burstMissiles = 0;
            speak(0, self->voiceBurst);
            boss_Attachment_startAfter(&self->burstSound1, 0.1f);
            boss_Attachment_startAfter(&self->burstSound2, 0.5f);
        }
        break;
    case 1:
        if (++self->burstFrames >= 5) {
            self->firesMissile = true;
            self->burstFrames = 0;
            if (++self->burstMissiles >= 6) {
                self->burstMissiles = 0;
                self->burstPhase = 0;
            }
        }
        break;
    case 2:
        break;
    }
    self->runTime += self->frameTime;
    speak(5000, self->voiceTaunt);
}

/* Slows both rollers down. */
static inline void brake(boss_TomoukiTestRobo *self)
{
    self->roller[0].speed = (self->roller[0].speed + -self->roller[0].speed * self->frameTime) * 0.95f;
    self->roller[1].speed = (self->roller[1].speed + -self->roller[1].speed * self->frameTime) * 0.95f;
}

/* Brakes until the rollers are slower than 30 together, then waits until 1.5 seconds are over. */
extern "C" void boss_TomoukiTestRobo_stateStop(boss_TomoukiTestRobo *self)
{
    switch (self->activeStep()) {
    case 0:
        self->unknown_7B = false;
        boss_Attachment_start(&self->brakeSound);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1: {
        f32 left = self->roller[0].speed;
        f32 right = self->roller[1].speed;
        self->looksAtPlayer = false;
        f32 frameTime = self->frameTime;
        f32 nextLeft = (left + (-left * frameTime)) * 0.95f;
        f32 nextRight = (right + (-right * frameTime)) * 0.95f;
        self->roller[0].speed = nextLeft;
        self->roller[1].speed = nextRight;
        if (__builtin_fabsf(nextLeft + nextRight) < 30.0f) {
            boss_Puppet_fadeTo(self->model, "Taiki");
            boss_Attachment_stop(&self->sparksL);
            boss_Attachment_stop(&self->sparksR);
            boss_Attachment_stop(&self->smokeL);
            boss_Attachment_stop(&self->smokeR);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    }
    case 2: {
        f32 left = self->roller[0].speed;
        f32 right = self->roller[1].speed;
        f32 frameTime = self->frameTime;
        self->roller[0].speed = left + (-left * frameTime);
        self->roller[1].speed = right + (-right * frameTime);
        if (boss_bossBase_getTime(self, BOSS_STATE) > 1.5f)
            boss_bossBase_setState(self, TOMOUKI_BEAM, true);
        break;
    }
    }
}

static inline f32 energyShare(const boss_TomoukiTestRobo *self) { return self->energy.energy / self->energy.full; }

/* The beam. The row BeamSpeed of b_GenelalFloatTbl.exdb has two percentages of the energy: below the first it plays the motion
 * Beam, below the second Beam1 (bos_tom_beam15), otherwise Beam2 (bos_tom_beam30). It loses no energy meanwhile. The rollers keep their
 * speeds: if TOMOUKI_STOP did not come before, the robot drives on. */
extern "C" void boss_TomoukiTestRobo_stateBeam(boss_TomoukiTestRobo *self)
{
    switch (self->activeStep()) {
    case 0: {
        self->unknown_7B = false;
        boss_Attachment_start(&self->barrier);
        if (self->beam)
            boss_bossBase_advance(self->beam, BOSS_STEP);
        self->beam = new boss_Beam(boss_Puppet_getModel(self->model), "mark_mouth", self);
        puppetOf(self)->fadeSeconds() = 0.0f;
        f32 percent = energyShare(self) * 100.0f;
        if (percent < boss_getGeneralFloatByName("BeamSpeed", 1))
            boss_Puppet_play(self->model, "Beam");
        else if (percent < boss_getGeneralFloatByName("BeamSpeed", 2))
            boss_Puppet_play(self->model, "Beam1");
        else
            boss_Puppet_play(self->model, "Beam2");
        boss_Cutin_create("UI_tom_cutin1_m", 0, 0.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        self->beamLoops = 0;
        f32 share = energyShare(self);
        self->stepDelay = 2.0f;
        if (share >= 0.66f)
            self->beamLoopLimit = 2;
        else if (share >= 0.33f)
            self->beamLoopLimit = 3;
        else
            self->beamLoopLimit = 4;
        self->unknown_1EA = false;
        boss_Attachment_startAfter(&self->voiceBeam, 0.333f);
        boss_Attachment_start(&self->beamSound);
        self->unknown_7B = false;
        break;
    }
    case 1:     /* once for each end of the motion */
        awaitAnyMotion(self);
        if (++self->beamLoops > self->beamLoopLimit) {
            boss_Puppet_play(self->model, "BeamEnd");
            boss_bossBase_advance(self->beam, BOSS_STEP);
            boss_Attachment_stop(&self->beamSound);
            boss_bossBase_advance(self, BOSS_STEP);
            self->beam = 0;
        }
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STEP);
        awaitAnyMotion(self);
        puppetOf(self)->fadeSeconds() = 0.3f;
        break;
    case 3:
        boss_Attachment_stop(&self->barrier);
        self->unknown_1EA = true;
        self->cooldown = 0.5f;
        boss_bossBase_setState(self, TOMOUKI_RUN, true);
        break;
    }
}

static inline void setReaction(boss_TomoukiTestRobo *self, s32 flinches, s32 addsUp)
{
    boss_HitReaction_setFlinches(&self->reaction, flinches);
    boss_HitReaction_setAddsUp(&self->reaction, addsUp);
}

/* m * v with the position. */
static inline Vec transform(const WorldMatrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.row[0].q, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[1].q, v, 2, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[2].q, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[3].q, v, 8, v);
}

/*
 * A hit from behind, within 20 degrees (from 2.8 radians on), throws the robot down: steps 3 to 8. The angle is measured from where the
 * head looks, not the body. It lies until its motion is over; from standing up on every hit counts for damageBlinking seconds.
 * After any other hit it only staggers, steps 1 and 2, and goes on with the state from before.
 */
extern "C" void boss_TomoukiTestRobo_stateDamage(boss_TomoukiTestRobo *self)
{
    switch (self->activeStep()) {
    case 0: {
        self->unknown_7B = false;
        void *animator = animatorOf(boss_Puppet_getModel(self->model));
        s32 joint = Animator_lookUpNode(animator, Octaword_fromText("jnt_head"), 0);
        WorldMatrix head = self->getWorldMatrix() * Animator_getModelMtxArray(animatorOf(boss_Puppet_getModel(self->model)))[joint];
        u128 facing = bits(transform(head, (Vec)vector(0.0f, -1.0f, 0.0f, 0.0f)));
        f32 angle = boss_getAngleBetween(bits(normalizeInPlace((Vec)withHeight(facing, 0.0f))), self->hitFrom);
        if (angle < -2.8f || angle >= 2.8f) {
            boss_Puppet_play(self->model, "Down");
            self->looksAtPlayer = false;
            self->roller[0].speed *= 2.0f;
            self->roller[1].speed *= 2.0f;
            boss_bossBase_setStep(self, 3);
            boss_Attachment_startAfter(&self->fall, 0.6f);
            boss_Attachment_startAfter(&self->fallSound, 0.4f);
            boss_Attachment_startAfter(&self->shake, 0.6f);
            boss_Attachment_start(&self->weakHit);
            WorldMatrix place = *(WorldMatrix *)((u8 *)self->keyModel + 0x50);
            boss_Effect_setMatrix(&self->weakHit, &place);
        } else {
            if (angle < -1.0f)
                boss_Puppet_fadeTo(self->model, "DamageL");
            else if (angle < 1.0f)
                boss_Puppet_fadeTo(self->model, "DamageB");
            else if (angle < 2.8f)
                boss_Puppet_fadeTo(self->model, "DamageR");
            boss_Attachment_start(&self->shake);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    }
    case 1:
        brake(self);
        if (boss_Puppet_hasPlayed(self->model, 0)) {
            self->cooldown = 1.0f;
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 2:
        begin(self, self->previousState);
        break;
    case 3:
        playWeakPointHit(bits(add(self->origin, (Vec)vector(0.0f, 60.0f, 0.0f, 0.0f))),
                      bits(subtract(subtract(vuUnitW, vuUnitW), self->direction)), 6.0f, 6.0f);
        brake(self);
        Pulse_onHit(&self->key);
        if (boss_bossBase_getTime(self, BOSS_STEP) > 0.2f)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 4:
        self->pause = 0.2f;
        boss_bossBase_advance(self, BOSS_STEP);
        cameras_shake(10.0f, 0.0f, 0.5f, 0.2f);
        break;
    case 5:
        brake(self);
        if (boss_Puppet_hasPlayed(self->model, 0)) {
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = 0.5f;
        }
        break;
    case 6:     /* stands up; now every hit counts, and none makes it stagger */
        boss_Puppet_play(self->model, "Down0");
        boss_Attachment_startAfter(&self->standUpSound, 0.5f);
        self->unknown_7B = true;
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = self->damageBlinking;
        setReaction(self, 0, 0);
        break;
    case 7:
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        self->unknown_7B = true;
        setReaction(self, 0, 0);
        break;
    case 8:
        setReaction(self, 1, 0);
        self->looksAtPlayer = true;
        self->cooldown = 2.0f;
        begin(self, TOMOUKI_RUN);
        break;
    }
}

/* The end: explosions all over the robot for four seconds, then the stage is won. */
extern "C" void boss_TomoukiTestRobo_stateExplosion(boss_TomoukiTestRobo *self)
{
    switch (self->activeStep()) {
    case 0:
        self->unknown_7B = self->looksAtPlayer = false;
        boss_Puppet_play(self->model, "Explosion");
        boss_Attachment_startAfter(&self->fall, 0.6f);
        boss_bossBase_advance(self, BOSS_STEP);
        screenGhost_start(2.0f, 0.4f);
        boss_resetPlayCamera(0.2f);
        break;
    case 1:
        brake(self);
        if (!Random_int(gameRandom, 0, 5)) {
            Vec place = self->origin;
            Vec v = times((Vec)randomDirectionInSpace(), 40.0f);
            /* matching device: add the position in place to the scaled offset. */
            asm("vadd.xyzw %0,%1,%0" : "+j"(v) : "j"(place));
            boss_Effect_setPosition(&self->smallExplosion, bitsOf(v));
            boss_Attachment_start(&self->smallExplosion);
            if (Random_int(gameRandom, 0, 3))
                boss_Attachment_start(&self->explosionSound1);
            else
                boss_Attachment_start(&self->explosionSound2);
        }
        if (boss_bossBase_getTime(self, BOSS_STEP) >= 4.0f) {
            stageCommand_clearStage(0);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 2:
        break;
    }
}

/* ---- The vector of the parts: instances of templates of the C++ library -------------------------------------------------- */

inline void *operator new(unsigned int, void *place) throw() { return place; }

extern "C" void std_vector_SceneryModel_pushBack(boss_TomoukiParts *self, SceneryModel *const &model)
{
    if (self->last != self->limit) {
        new (self->last) SceneryModel *(model);
        ++self->last;
    } else
        std_vector_SceneryModel_insertAux(self, SceneryIterator(self->last), model);
}

static inline SceneryModel **copyPointers(SceneryModel *const *first, SceneryModel *const *last, SceneryModel **out)
{
    memmove(out, first, sizeof(SceneryModel *) * (last - first));
    return out + (last - first);
}

static inline SceneryIterator copyForward(SceneryIterator first, SceneryIterator last, SceneryIterator out)
{
    return SceneryIterator(copyPointers(first.base(), last.base(), out.base()));
}

static inline void *allocate(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

static inline SceneryModel **allocatePointers(u32 count)
{
    return count == 0 ? 0 : (SceneryModel **)allocate(count * sizeof(SceneryModel *));
}

static inline void freePointers(SceneryModel **array, u32 count)
{
    if (count != 0)
        free(array);
}

/* Puts a pointer in at a place; if the array is full, it gets one of twice the size. */
extern "C" void std_vector_SceneryModel_insertAux(boss_TomoukiParts *self, SceneryIterator place, SceneryModel *const &model)
{
    if (self->last != self->limit) {
        new (self->last) SceneryModel *(*(self->last - 1));
        ++self->last;
        SceneryModel *copy = model;
        std_vector_SceneryModel_copyBackward(place.base(), self->last - 2, self->last - 1);
        *place.base() = copy;
    } else {
        const u32 oldCount = self->last - self->first;
        const u32 count = oldCount != 0 ? 2 * oldCount : 1;
        SceneryIterator first(allocatePointers(count));
        SceneryIterator last(first);
        last = copyForward(SceneryIterator(self->first), place, first);
        new (last.base()) SceneryModel *(model);
        ++last;
        last = copyForward(place, SceneryIterator(self->last), last);
        freePointers(self->first, self->limit - self->first);
        self->first = first.base();
        self->last = last.base();
        self->limit = first.base() + count;
    }
}

/* Moves pointers so that the last one ends before end. */
extern "C" SceneryModel **std_vector_SceneryModel_copyBackward(SceneryModel **first, SceneryModel **last, SceneryModel **end)
{
    s32 count = last - first;
    SceneryModel **out = end - count;
    memmove(out, first, count * sizeof(SceneryModel *));
    return out;
}

inline boss_TomoukiParts::~boss_TomoukiParts() throw()
{
    for (s32 i = 0; i < 9; i++) {
        void *scenes = getSceneManager();
        void *scene = SceneManager_find(scenes, Octaword_fromText("default"));
        SceneryModel **models = first;
        s32 offset = i * sizeof(SceneryModel *);
        Scene_deleteModel(scene, *(SceneryModel **)((u8 *)models + offset));
    }
    SceneryModel **array = first;
    std_vector_SceneryModel_deallocate(array, limit - array);
}

/* ---- The missile ------------------------------------------------------------------------------------------------------ */

/* boss_Curve without a constructor. */
struct CurveData {
    WorldMatrix basis[2];
    u128 point, tangent;
    void *coefficients;
    f32 t;
    s32 flags, closed;
};

/* matching device: Curve_setFourPoints with the first point in the vector unit, too. */
extern "C" void boss_Curve_bend(CurveData *self, Vec start, Vec second, Vec third, Vec end, s32 closed) asm("Curve_setFourPoints");

/* matching device: a vector is changed in place, which keeps equal products apart. */
#define MULTIPLY(v, factor) ({ f32 number = factor; v = __builtin_mips5900_vmulf(15, v, number, v); })
#define MOVE(v, way) (v = __builtin_mips5900_vadd(15, v, way, v))

/* position: the point behind the shield; towards: the direction in which it begins. The first curve goes from there to 500 above. */
inline boss_MissileTomouki::boss_MissileTomouki(u128 position, u128 towards)
    : boss_bossBase(nameOf(Octaword_fromText("Missile")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), serial(nextSerial())
{
    CurveData rise;
    s32 table = configPool_findTable("b_TomoukiParam.exdb", Exdbb_TomoukiParam_getTypeName());
    boss_TomoukiParam *parameters = Exdbb_TomoukiParam_getRow(table, boss_isRematch());
    (u128 &)origin = position;
    riseGravity = parameters->missileRiseGravity;
    riseFirstSpeed = parameters->missileRiseFirstSpeed;
    riseAccelerator = parameters->missileRiseAccelerator;
    downGravity = parameters->missileDownGravity;
    downAccelerator = parameters->missileDownAccelerator;
    boss_Effect_init(&jet, this, "fx_bs6_missJet_m", 1, 1);
    boss_Attachment_start(&jet);
    boss_Attachment_setStopsWithIt(&jet, 1);
    boss_Effect_init(&explosion, this, "fx_bs6_missExp_m", 1, 1);
    boss_Sound_init(&explosionSound, this, "BOS9203", 0);
    boss_bossBase_setState(this, MISSILE_RISE, true);
    scenery = boss_bossBase_createScenery(this, "default", "missile");
    innerMark = boss_bossBase_createScenery(this, "default", "fx_bs6_shoujun1_m");
    outerMark = boss_bossBase_createScenery(this, "default", "fx_bs6_shoujun2_m");
    Vec way = (Vec)towards;
    innerMark->visible = false;
    outerMark->visible = false;
    Vec none = way;
    MULTIPLY(none, 20.0f);
    MULTIPLY(none, 0.0f);
    Vec ground = (Vec)withHeight(position, 0.0f);
    Vec far = way;
    MULTIPLY(far, 20.0f);
    MULTIPLY(far, 4.0f);
    Vec near = way;
    MULTIPLY(near, 20.0f);
    Vec high = (Vec)withHeight(position, 500.0f);
    Vec end = add(high, none);
    Vec second = add(ground, near);
    Vec third = add(ground, far);
    Vec start = (Vec)position;
    MOVE(start, (Vec)vector(0.0f, 0.0f, 0.0f, 0.0f));
    Matrix_construct(&rise.basis[0]);
    Matrix_construct(&rise.basis[1]);
    boss_Curve_bend(&rise, start, second, third, end, 0);
    (CurveData &)curve = rise;
}

/* ---- The beam: constructor -------------------------------------------------------------------------------------------- */

inline boss_Beam::boss_Beam(void *skeletonOfOwner, const char *point, Entity *robot)
    : boss_bossBase(nameOf(Octaword_fromText("Beam")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), skeleton(skeletonOfOwner),
      node(point), owner(robot), serial(nextSerial())
{
    scenery = boss_bossBase_createScenery(this, "default", "fx_bs6_beam2_m");
    scenery->visible = false;
    radius = 1.0f;
    length = 10.0f;
    (u128 &)origin = vector(0.0f, 0.0f, 300.0f, 0.0f);
    (u128 &)direction = vector(0.0f, 0.0f, -1.0f, 0.0f);
    boss_Effect_init(&muzzle, this, "fx_bs6_beam1_m", 1, 0x61);
    boss_Effect_init(&tip, this, "fx_bs6_beam3_m", 0, 0x70);
    boss_Effect_init(&flash, this, "fx_bs6_beam4_m", 1, 0x61);
    boss_Effect_init(&impact, this, "fx_bs6_beam5_m", 0, 0x70);
    boss_Effect_init(&struck, this, "fx_bs6_beam6_m", 0, 0x70);
    boss_bossBase_setState(this, BEAM_FIRE, true);
}

extern "C" void std_vector_SceneryModel_deallocate(SceneryModel **array, s32 count)
{
    if (count != 0)
        free(array);
}

/* ---- The missile: its flight ------------------------------------------------------------------------------------------ */

const char *boss_MissileTomouki::getStateName(s32 number)
{
    if (number < 1)
        return boss_MissileTomouki_stateNames[number];
    return 0;
}

void boss_MissileTomouki::doUpdate()
{
    boss_HitList_clear(&hitList);
    switch (bossState) {
    case MISSILE_IDLE:
    case 1:
        break;
    case MISSILE_RISE:
        boss_MissileTomouki_stateRise(this);
        break;
    case MISSILE_FALL:
        boss_MissileTomouki_stateFall(this);
        break;
    case MISSILE_EXPLODE:
        boss_MissileTomouki_stateExplode(this);
        break;
    }
}

/* translationMatrix. matching device: the register of the position is not reserved. */
static inline TranslationMatrix unreservedTranslation(Vec position)
{
    TranslationMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (Doublewords)x;
    m.y = y;
    m.z = (Doublewords)z;
    return TranslationMatrix(m);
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

/* Puts the two marks on the floor where the missile will hit. */
void boss_MissileTomouki::doPreDraw()
{
    Model_setMatrix(outerMark, unreservedTranslation((Vec)withHeight(target, 0.1f)) * rotationAboutY(markAngle)
        * diagonalMatrix(vectorMixed(markSize, 1.0f, markSize, 0.0f)));
    Model_setMatrix(innerMark, unreservedTranslation((Vec)withHeight(target, 0.1f)) * rotationAboutY(-markAngle)
        * diagonalMatrix(vectorMixed(8.0f, 1.0f, 8.0f, 0.0f)));
}

void boss_MissileTomouki::interact()
{
    boss_HitList_deliver(&hitList);
}

/* rowMatrix in two given places. */
static inline void makeRowMatrix(RowMatrix &out, RowMatrix &m, Vec position)
{
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = (Words)y;
    m.z = z;
    out = m;
}

/* The square root. matching device: it begins after the vector is ready, with two empty instructions before it. */
static inline f32 rootAfter(f32 x, Vec ready)
{
    f32 r;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x), "j"(ready));
    return r;
}

/* Turned so that its axis Z looks along direction: the shortest rotation, as a quaternion. */
WorldMatrix boss_MissileTomouki::getWorldMatrix()
{
    WorldMatrix place, temporary, rotation;
    f32 one = 1.0f;
    makeRowMatrix((RowMatrix &)place, (RowMatrix &)temporary, origin);
    u128 axis = vector(0.0f, 0.0f, one, 0.0f);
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
static inline __attribute__((always_inline)) u8 followCurve(boss_MissileTomouki *self, f32 share)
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

/* Up: riseFirstSpeed at the beginning, riseAccelerator more in each second. */
extern "C" void boss_MissileTomouki_stateRise(boss_MissileTomouki *self)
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
        if (followCurve(self, 0.01f))
            boss_bossBase_setState(self, MISSILE_FALL, true);
        break;
    case 2:
        break;
    }
}

/* Down to a place at random around the middle between the missile and the player. It is at most half of their distance away from the
 * middle, or 150 if that is more; the random direction is one in space, so on the floor it is often less. */
extern "C" void boss_MissileTomouki_stateFall(boss_MissileTomouki *self)
{
    switch (self->activeStep()) {
    case 0: {
        IndexedVector player, origin;
        player.q = boss_getPlayerPosition();
        IndexedVector *target = (IndexedVector *)&self->target;
        player[1] = 0.0f;
        origin.q = (u128 &)self->origin;
        u128 flat = (origin[1] = 0.0f);
        Vec a = (Vec)player.q, b = (Vec)flat;
        Vec middle = times(add(a, b), 0.5f);
        Vec way = subtract(a, b);
        f32 half = __builtin_sqrtf(Vector_dot((u128)way, (u128)way)) * 0.5f;
        f32 distance;
        /* matching device: keep the maximum separate from its two operands. */
        asm("max.s %0,%1,%2" : "=&f"(distance) : "f"(half), "f"(150.0f));
        /* matching device: carry the distance across the call in s1. */
        register f32 kept asm("s1") = distance;
        Vec random = (Vec)randomDirectionInSpace();
        /* matching device: load the middle again before the offset is scaled. */
        register Vec center asm("vf3") = middle;
        Vec factor = __builtin_mips5900_vpromotef(kept);
        Vec offset = __builtin_mips5900_vmulbc(15, random, factor, 1, random);
        offset = __builtin_mips5900_vadd(15, offset, center, offset);
        target->q = (u128)offset;
        (*target)[1] = 0.0f;
        boss_bossBase_advance(self, BOSS_STEP);

        f32 change = self->downAccelerator - self->downGravity;
        self->unknown_130 = vertical(0.0f);
        self->unknown_140 = vertical(change);
        (u128 &)self->direction = vertical(-1.0f);
        self->innerMark->visible = true;
        self->outerMark->visible = true;
        self->markSize = 8.0f;
        self->markAngle = 0.0f;
        self->unknown_168 = 1.0f;
        Vec up = (Vec)vertical(600.0f);
        u128 start = (u128 &)self->origin;
        Vec end = (Vec)self->target;
        Vec top = add(times(add((Vec)start, end), 0.5f), up);
        Vec launch = add((Vec)start, times(self->direction, 20.0f));
        Curve_setFourPoints(&self->curve, start, launch, top, end, 0);
        break;
    }
    case 1: {
        f32 limit = 4.0f;
        self->markAngle += self->frameTime * 2.0f;
        f32 size = self->markSize - self->frameTime * limit;
        limit = limit >? size;
        self->markSize = limit;
        if (followCurve(self, 0.01f)) {
            boss_Attachment_start(&self->explosionSound);
            boss_bossBase_setState(self, MISSILE_EXPLODE, true);
        }
        break;
    }
    case 2:
        break;
    }
}

/* matching device: boss_makeHit and boss_HitList_addSphere with their hidden arguments written out: the hit has one place on the stack. */
extern "C" void Hit_write(Hit *out, const char *attack, u128 direction, u128 position, s64 serial) asm("boss_makeHit");
extern "C" void boss_HitList_addSphereAt(boss_HitList *self, u128 center, Entity *source, const Hit *hit, f32 radius) asm("boss_HitList_addSphere");

/* Hits everything within 40 for 0.3 seconds (attack Missile), then removes the missile and its marks. */
extern "C" void boss_MissileTomouki_stateExplode(boss_MissileTomouki *self)
{
    Hit hit;
    Octaword firstName, secondName;

    switch (self->activeStep()) {
    case 0:
        boss_Attachment_stop(&self->jet);
        boss_Attachment_start(&self->explosion);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        Hit_write(&hit, "Missile", 0, (u128 &)self->origin, self->serial);
        boss_HitList_addSphereAt(&self->hitList, (u128 &)self->origin, self, &hit, 40.0f);
        if (boss_bossBase_getTime(self, BOSS_STEP) > 0.3f)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2: {
        boss_DebugMenus_release(&self->debugMenus);
        boss_bossBase_releaseModels(self);
        void *scenes = getSceneManager();
        Octaword_write(&firstName, "default");
        Scene_deleteModel(SceneManager_find(scenes, firstName), self->innerMark);
        void *again = getSceneManager();
        Octaword_write(&secondName, "default");
        Scene_deleteModel(SceneManager_find(again, secondName), self->outerMark);
        self->innerMark = 0;
        self->outerMark = 0;
        Entity_kill(self);
        break;
    }
    }
}

/* ---- The beam --------------------------------------------------------------------------------------------------------- */

const char *boss_Beam::getStateName(s32 number)
{
    if (number < 2)
        return boss_Beam_stateNames[number];
    return 0;
}

/* The end of the beam. */
static inline u128 endOf(boss_Beam *self)
{
    Vec towards = self->direction;
    Vec from = self->origin;
    return bits(add(from, times(towards, self->length)));
}

void boss_Beam::doUpdate()
{
    if (bossState == BEAM_FIRE)
        boss_Beam_stateFire(this);
    boss_Effect_setPosition(&tip, endOf(this));
    boss_Effect_setPosition(&impact, endOf(this));
    boss_Effect_setDirection(&muzzle, (u128 &)direction);
    boss_Effect_setDirection(&flash, (u128 &)direction);
    WorldMatrix mouth = boss_getPointMatrix(skeleton, node);
    u128 axis = vector(0.0f, 0.0f, 1.0f, 0.0f);
    (u128 &)origin = mouth.row[3].q;
    (u128 &)direction = multiplyMatrixVector(&mouth, axis);
}

/* Hits what the beam meets (attack Beam). After a hit that counts it waits for half a second. */
void boss_Beam::interact()
{
    if (canBeHit(this)) {
        FoundShapes found;
        f32 width = radius;
        FoundObjects_constructInCapsule(&found, bits(origin), endOf(this), width, owner, 4);
        for (s32 i = 0; i < found.count; ++i) {
            Entity *target = found.entries[i].object;
            s32 shape = found.entries[i].shape;
            Hit hit = boss_makeHit("Beam", (u128 &)direction, (u128 &)origin, serial);
            s32 result = target->onHit(this, shape, &hit) ^ 1;
            /* matching device: keep the comparison separate from the branch. */
            asm("" : "+r"(result));
            if (!result) {
                cooldown = 0.5f;
                boss_Attachment_start(&struck);
                boss_Effect_setPosition(&struck, (u128 &)found.entries[i].object->position);
                boss_Effect_setDirection(&struck, (u128 &)direction);
                boss_Effect_setUniformScale(&struck, 1.0f);
                serial = nextSerial();
                return;
            }
        }
    }
}

/* matching device: returned by value, so that the view keeps a copy of its own. */
static inline WorldMatrix viewAlong(u128 eye, u128 towards)
{
    Vec a = (Vec)eye, b = (Vec)towards;
    u128 up = vectorMixed(0.0f, 1.0f, 0.0f, 0.0f);
    u128 target = (u128)__builtin_mips5900_vadd(15, a, b, b);
    WorldMatrix m;
    Matrix_construct(&m);
    return WorldMatrix(*Matrix_makeView(&m, eye, target, up));
}

static inline WorldMatrix inverseOf(const WorldMatrix &view)
{
    WorldMatrix m;
    Matrix_construct(&m);
    return WorldMatrix(*Matrix_invert(&m, &view));
}

/* The model of the beam is 10 long. */
WorldMatrix boss_Beam::getWorldMatrix()
{
    WorldMatrix view = viewAlong((u128 &)origin, (u128 &)direction);
    return inverseOf(view) * diagonalMatrix(vectorMixed(radius, radius, length * 0.1f, 0.0f));
}

/* The beam ends at a wall. The fourth number of the point is the share of the way up to it. */
static inline void endAtWall(boss_Beam *self, const LineHit &wall)
{
    IndexedVector point;
    point.q = wall.point;
    self->length *= point[3];
    if (!self->meetsWall) {
        self->meetsWall = true;
        boss_Attachment_stop(&self->tip);
        boss_Attachment_start(&self->impact);
    }
    boss_Effect_setDirection(&self->impact, wall.normal);
}

static inline f32 largerOf(f32 a, f32 b)
{
    f32 r;
    /* matching device: max.s. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* After 1.2 seconds the beam comes and grows by 8000 units per second; when the robot moves it on, by 800; when the robot is done, it
 * becomes thinner and disappears. */
extern "C" void boss_Beam_stateFire(boss_Beam *self)
{
    LineHit wall;

    switch (self->activeStep()) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->muzzle);
        self->meetsWall = false;
        self->stepDelay = 1.2f;
        self->length = 10.0f;
        break;
    case 1:
        self->scenery->visible = 1;
        boss_Attachment_start(&self->flash);
        boss_Attachment_start(&self->tip);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        self->length += self->frameTime * 8000.0f;
        LineHit_construct(&wall, bits(self->origin), endOf(self), 0, 0, 0);
        if (wall.found)
            endAtWall(self, wall);
        break;
    case 3:
        self->length += self->frameTime * 800.0f;
        LineHit_construct(&wall, bits(self->origin), endOf(self), 0, 0, 0);
        if (wall.found)
            endAtWall(self, wall);
        if (boss_bossBase_getTime(self, BOSS_STEP) > 1.0f)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 4: {
        self->radius -= self->frameTime * 0.5f;
        LineHit_construct(&wall, bits(self->origin), endOf(self), 0, 0, 0);
        if (wall.found) {
            IndexedVector point;
            point.q = wall.point;
            self->length *= point[3];
            boss_Effect_setDirection(&self->impact, wall.normal);
        }
        f32 size = largerOf(self->radius, 0.2f);
        boss_Effect_setUniformScale(&self->muzzle, size);
        boss_Effect_setUniformScale(&self->tip, size);
        boss_Effect_setUniformScale(&self->flash, size);
        boss_Effect_setUniformScale(&self->impact, size);
        if (self->radius <= 0.0f) {
            boss_Attachment_stop(&self->muzzle);
            boss_Attachment_stop(&self->tip);
            boss_Attachment_stop(&self->flash);
            boss_Attachment_stop(&self->impact);
            self->radius = 0.0f;
            boss_bossBase_releaseModels(self);
            Entity_kill(self);
        }
        break;
    }
    }
}
