/*
 * The yellow boss and what belongs to his stage: the manager, the block with the button, the wall, the lantern, the gears, the
 * shuriken and the manager of the enemies. The header tells who is who; docs/game/bosses.md tells the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/yellow_local.h"

/* ---- What the manager loads, and the motions ---- */

extern "C" {
extern const char *const boss_Yellow_effects[13];
extern boss_MotionEntry boss_Yellow_motions[27];
extern boss_MotionEntry boss_FallObjct_motions[1];
extern boss_MotionEntry boss_Yellow_ballMotions[1];
extern u8 boss_JanetWeapon_isCalledOff;     /* 1: all shuriken disappear */
extern s32 boss_Yellow_shots;               /* since the attack janet began */

extern const char *const boss_Wall_stateNames[1];
extern const char *const boss_EnemyManagerYellow_stateNames[1];
extern const char *const boss_FallObjct_stateNames[1];
extern const char *const boss_Yellow_stateNames[17];
extern const char *const boss_Gimmic_stateNames[4];
extern const char *const boss_Giar_stateNames[1];
}

static const LongName managerText = {"boss_yellow"};

/* Called by boss_createManager when the script of the stage creates the boss "yellow". */
extern "C" boss_ManagerYellow *boss_ManagerYellow_create(const Octaword &name)
{
    boss_ManagerYellow *self = new boss_ManagerYellow(name);
    stageSounds_ignoreStageName(copyOf(managerText, self));
    boss_debugMenu_setBossName("boss_yellow");
    self->boss = new boss_Yellow;
    new boss_Gimmic(self->boss);
    boss_debugMenu_setEffects(boss_Yellow_effects, 13);
    boss_createCamerasYellow();
    boss_switchCamera("battle", 0.0f);
    return self;
}

/* matching device: a macro, so that the four stores of each row stay in this order */
#define SET_MOTION(row, name_, motion_, next_, loops_) \
    ((row).name = (name_), (row).motion = (motion_), (row).next = (next_), (row).loops = (loops_))
#define LOOPED(row, name, motion) SET_MOTION(row, name, motion, 0, true)
#define ONCE(row, name, motion) SET_MOTION(row, name, motion, 0, false)
#define FOLLOWED(row, name, motion, next) SET_MOTION(row, name, motion, next, !(next))

/* Fills in the tables of motions at the start of the program; made by the compiler. */
extern "C" void boss_Yellow_staticInit(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        boss_MotionEntry *motions = boss_Yellow_motions;
        boss_MotionEntry *lantern = boss_FallObjct_motions;
        boss_MotionEntry *ball = boss_Yellow_ballMotions;

        LOOPED(motions[0], "Harite0", "bos_yel_harite1_m");
        LOOPED(motions[1], "Harite1", "bos_yel_harite2_m");
        ONCE(motions[2], "Harite2", "bos_yel_harite3_m");
        ONCE(motions[3], "Harite3", "bos_yel_harite4_m");
        ONCE(motions[4], "Harite4", "bos_yel_harite5_m");
        ONCE(motions[5], "Harite5", "bos_yel_harite6_m");
        LOOPED(motions[6], "Kabuki", "bos_yel_kabuki1_m");
        LOOPED(motions[7], "Taiki", "bos_yel_taiki1_m");
        LOOPED(motions[8], "TaikiL", "bos_yel_taiki1L_m");
        LOOPED(motions[9], "TaikiR", "bos_yel_taiki1R_m");
        LOOPED(motions[10], "Damage0", "bos_yel_yarareM_m");
        LOOPED(motions[11], "Damage1", "bos_yel_yarare1_m");
        ONCE(motions[12], "Janet1", "bos_yel_janet1_m");
        ONCE(motions[13], "Janet3", "bos_yel_janet3_m");
        FOLLOWED(motions[14], "Janet4", "bos_yel_janet4_m", "Janet5");
        LOOPED(motions[15], "Janet5", "bos_yel_janet5_m");
        ONCE(motions[16], "Janet7", "bos_yel_janet7_m");
        FOLLOWED(motions[17], "Janet8", "bos_yel_janet8_m", "Janet9");
        LOOPED(motions[18], "Janet9", "bos_yel_janet9_m");
        FOLLOWED(motions[19], "Janet10", "bos_yel_janet10_m", "Taiki");
        FOLLOWED(motions[20], "Janet11", "bos_yel_janet11_m", "Janet12");
        FOLLOWED(motions[21], "Janet12", "bos_yel_janet12_m", "Taiki");
        FOLLOWED(motions[22], "Janet13", "bos_yel_janet13_m", "Taiki");
        ONCE(motions[23], "JumpStart", "bos_yel_jump1_m");
        ONCE(motions[24], "JumpEnd", "bos_yel_jump2_m");
        FOLLOWED(motions[25], "KO0", "bos_yel_ko1_m", "KO1");
        LOOPED(motions[26], "KO1", "bos_yel_ko2_m");

        ONCE(lantern[0], "Fall", "obj_yel_chouchin_m");

        LOOPED(ball[0], "Janet1", "obj_yel_tama_move_m");
    }
}

extern "C" void boss_Yellow_globalInit()
{
    boss_Yellow_staticInit(1, 0xFFFF);
}

/* ---- Constructors ---- */

/* matching device: the three objects that the boss creates write their names into variables of his constructor (nameSpace),
 * which gives the retail places on the stack */
inline boss_Wall::boss_Wall(Octaword *nameSpace, u128 position)
    : boss_bossBase(asName(*writeName(nameSpace, "Wall")), position, ENTITY_BOSS)
{
    boss_YellowTable table;
    boss_YellowTable_construct(&table, "b_YellowParam.exdb");
    s32 number = table.number;
    startDelay = Exdbb_YellowParam_getRow(number, boss_isRematch())->Wall_startDelay;
    scenery = boss_bossBase_createScenery(this, "default", "a_boss3_a_kabe");
    unknown_79 = true;
    bits(origin) = simd_Vector_make(-260.0f, 50.0f, 0.0f, 0.0f);
    speed = 20.0f;
}

inline boss_FallObjct::boss_FallObjct(Octaword *nameSpace, Octaword *modelSpace, u128 position)
    : boss_bossBase(asName(*writeName(nameSpace, "FallObjct")), position, ENTITY_BOSS)
{
    model = (PuppetModel *)new boss_Puppet(this, *writeName(modelSpace, "a_boss3_a_chouchin"), boss_FallObjct_motions, 1);
    boss_Puppet_setPaused((boss_Puppet *)model, 1, 0);
}

inline boss_EnemyManagerYellow::boss_EnemyManagerYellow(Octaword *nameSpace, u128 position)
    : boss_bossBase(asName(*writeName(nameSpace, "EnemyManager")), position, ENTITY_BOSS)
{
    boss_EnemyManagerYellow_loadParam(this);
    time = 0.0f;
}

/* matching device: names copied as two vectors of floats */
struct FloatName {
    Vec half[2];
};
static inline void copyName(Octaword &to, const Octaword &from) { (FloatName &)to = (const FloatName &)from; }

static const LongName otherTexture = {"pipo_blue"};
static const LongName lampTexture = {"pipo"};

/* Adds two parts that move with each update of their owner. */
static inline void addParts(boss_PartList &parts, void *first, void *second)
{
    boss_Part **slot = parts.part;
    s32 count = parts.count;
    s32 next = count + 1;
    slot[count] = (boss_Part *)first;
    slot[next] = (boss_Part *)second;
    parts.count = next + 1;
}

/* He begins in state YELLOW_WAIT; the wall, the lantern, the gears and the manager of the enemies come with him. */
inline boss_Yellow::boss_Yellow()
    : boss_bossBase(asName(Octaword_fromText("Yellow")), zeroVector(), ENTITY_BOSS), energy(this), flash(this),
      hitTable(findDamageReceiver(Octaword_fromText("boss3")))
{
    Octaword text, wallName, name, otherName;
    UnitRows place, unit;
    boss_Yellow_loadParam(this);
    boss_Yellow_nameEffects(this);
    addParts(parts, &push, &energy);

    model = (PuppetModel *)new boss_Puppet(this, *writeName(&text, "bos_yel_body_m"), boss_Yellow_motions, 27);
    boss_Puppet_play(model, "Taiki");
    Puppet_addShapes(model, *writeName(&text, "col_yel_body_m"));
    Puppet_addCollision(model, *writeName(&text, "col_yel_body_m"));
    ((boss_Puppet *)model)->unknown_AD = true;
    ((boss_Puppet *)model)->unknown_AC = true;
    Puppet_setShadowMark(model, *writeName(&text, "mark_yel_center"));
    ((boss_Puppet *)model)->unknown_B0 = 15.0f;
    ((boss_Puppet *)model)->unknown_B4 = 200.0f;
    flash.model = boss_Puppet_getModel(model);
    boss_Energy_init(&energy, "yelHP", false, yelHPMax);
    boss_HitReaction_reset(&reaction);
    janetTime = 0.0f;
    boss_Energy_addToDebugMenu(&energy, this, &debugMenus);

    wall = new boss_Wall(&wallName, simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f));
    lantern = new boss_FallObjct(&text, &otherName, simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f));
    ((boss_Puppet *)lantern->model)->unknown_AC = false;
    gears = new boss_Giar;
    lean = 0.0f;
    bits(scale) = quadVector(1.2f, 1.2f, 1.2f, 0.0f);
    (s128 &)direction = joinPairs(quadPair(0.0f, 1.0f), quadPair(0.0f, 0.0f));
    showsPalm = false;
    boss_bossBase_setState(this, YELLOW_WAIT, true);

    boss_Effect_init(&takeOff, this, "fx_bs3_jump1_m", 1, 0x10);
    boss_Effect_init(&landing, this, "fx_bs3_jump2_m", 1, 0x10);
    /* matching device: the address of this name is made before the six calls */
    const char *struckName = "fx_bs3_yarare_m";
    boss_Effect_setName(&blow, "fx_bs3_harite1_m");
    boss_Effect_setFlags(&blow, 1);
    boss_Attachment_setPlace(&blow, 1);
    boss_Effect_setName(&stamp, "fx_bs3_kabuki_m");
    boss_Effect_setFlags(&stamp, 1);
    boss_Attachment_setPlace(&stamp, 1);
    shake.height = 2.0f;
    shake.runsWithoutOwner = true;
    shake.seconds = 0.15f;
    shake.swings = 2.0f;
    shake.unknown_48 = 0.0f;
    boss_Effect_init(&struck, this, struckName, 1, 1);
    boss_Effect_init(&smoke, this, "fx_bs3_kemuri_m", 1, 0x10);
    blow.owner = this;
    stamp.owner = this;
    boss_Attachment_startAfter(&voiceBegin, 2.0f);
    boss_HitReaction_setFlinches(&reaction, 1);
    boss_HitReaction_setAddsUp(&reaction, 1);
    copyName(otherName, otherTexture);
    copyName(name, lampTexture);
    isOnPerch = false;
    unknown_151 = false;
    Puppet_replaceTexture(model, name, otherName);
    unknown_154 = 0;
    boss_Lamp_init(&lamp, this, model);
    setUnitRows(unit);
    place = unit;
    boss_DizzyStars_init(&stars, this, "mark_lamp", &place);
    ball = 0;
    boss_Attachment_start(&voiceEntrance);
    enemyManager = new boss_EnemyManagerYellow(&name, zeroVector());
    hasBattleCamera = true;
}

inline boss_Gimmic::boss_Gimmic(boss_Yellow *owner)
    : boss_bossBase(asName(Octaword_fromText("Gimmic")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    boss = owner;
    button = boss_bossBase_createScenery(this, "default", "a_boss3_a_oseru_button");
    scenery = boss_bossBase_createScenery(this, "default", "a_boss3_a_oseru_base");
    grid = boss_bossBase_createScenery(this, "default", "a_boss3_a_saku");
    unknown_79 = true;
    boss_bossBase_setState(this, GIMMIC_PUSHABLE, true);
    buttonDepth = 0.0f;
    touched = false;
    outX = -161.0f;
    inX = 15.0f;
    bits(origin) = vector(-161.0f, 71.0f, -78.0f, 0.0f);
}

extern "C" void boss_YellowTable_construct(boss_YellowTable *self, const char *file)
{
    self->number = configPool_findTable(file, Exdbb_YellowParam_getTypeName());
}

/* Stops the motion in one of the two slots of a model, or lets it go on. */
extern "C" void boss_Puppet_setPaused(boss_Puppet *self, bool paused, u32 slot)
{
    if (slot < 2)
        *(bool *)((u8 *)self + slot * 0x4C + 0x11D) = paused;
}

struct GearNames {
    const char *name[4];
};

/* std::numeric_limits<float>::max() of the C++ library */
static inline f32 greatestFloat() { return 6.80564694e+38f; }

/* matching device: as vector, but zw first and as a quadword; the pair that all four places share keeps its register */
static inline u128 gearPlace(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw;
    VuWords xy;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((VuWords)zw, xy);
}

inline boss_Giar::boss_Giar() : boss_bossBase(asName(Octaword_fromText("Giar")), vectorOf(0.0f), ENTITY_BOSS)
{
    GearNames names = {{"a_boss3_a_gear1", "a_boss3_a_gear2", "a_boss3_a_gear3", "a_boss3_a_gear4"}};
    for (s32 i = 0; i < 4; i++) {
        /* matching device: keeps the number of the gear as the only counter of the loop */
        asm("" : "+r"(i));
        /* matching device: the address is the number of the gear from the beginning of the object */
        ((SceneryModel **)this)[i + 0x124 / 4] = boss_bossBase_createScenery(this, "default", names.name[i]);
    }

    boss_DebugMenus *menu = &debugMenus;
    bits(place[0].v) = gearPlace(3.0f, 99.0f, -90.0f, 0.0f);
    bits(place[1].v) = gearPlace(-6.0f, 133.0f, -90.0f, 0.0f);
    bits(place[2].v) = gearPlace(-14.0f, 163.0f, -90.0f, 0.0f);
    bits(place[3].v) = gearPlace(-7.0f, 197.0f, -90.0f, 0.0f);
    speed[0] = 1.0f;
    speed[1] = -1.0f;
    speed[2] = 1.0f;
    speed[3] = -1.0f;
    angle[0] = angle[1] = angle[2] = angle[3] = 0.0f;

    /* matching device: the four addresses are formed before the first call */
    f32 *speed0 = &speed[0], *speed1 = &speed[1], *speed2 = &speed[2], *speed3 = &speed[3];
    boss_DebugMenus_setTitle(menu, 0, "\xE5\x9B\x9E\xE8\xBB\xA2\xE8\xAA\xBF\xE6\x95\xB4");     /* how they turn */
    f32 most = greatestFloat();
    boss_DebugMenus_addFloat(menu, 0.01f, -most, most, this, 0, "G0", speed0);
    boss_DebugMenus_addFloat(menu, 0.01f, -most, most, this, 0, "G1", speed1);
    boss_DebugMenus_addFloat(menu, 0.01f, -most, most, this, 0, "G2", speed2);
    boss_DebugMenus_addFloat(menu, 0.01f, -most, most, this, 0, "G3", speed3);
}

/* ---- The wall ---- */

const char *boss_Wall::getStateName(s32 state)
{
    return state < 1 ? boss_Wall_stateNames[state] : 0;
}

void boss_Wall::doUpdate()
{
    switch (bossState) {
    case WALL_PREPARING:
        break;
    case WALL_BACK:
        return;
    case WALL_COME_OUT:
        boss_Wall_stateComeOut(this);
        break;
    case WALL_GO_BACK:
        boss_Wall_stateGoBack(this);
        break;
    }
}

void boss_Wall::doPreDraw()
{
    boss_ShapeList_enter(&floor);
}

static inline bool isAlive(Entity *self) { return (u32)self->state < ENTITY_DEAD; }

/* The player stands on the floor of the arena. */
void boss_Wall::onTouch(Entity *other, s32, s32, u128)
{
    if (isAlive(this)) {
        if (isPlayer(other))
            playerOnFloor = true;
    }
}

/* Comes out after startDelay seconds and stays until the player is on the floor of the arena. */
extern "C" void boss_Wall_stateComeOut(boss_Wall *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        self->playerOnFloor = false;
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = self->startDelay;
        break;
    case 1:
        if (placeOf(self)[0] < -180.0f) {
            placeOf(self)[0] = placeOf(self)[0] + self->speed * self->frameTime;
        } else {
            if (self->playerOnFloor == true)
                boss_bossBase_setState(self, WALL_GO_BACK, true);
            u128 size = vectorZwFirst(240.0f, 10.0f, 160.0f, 0.0f);
            UnitRows rotation, unit;
            setUnitRows(unit);
            rotation = unit;
            boss_ShapeList_addBox(&self->floor, 1, vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f), &rotation, size, self, 0);
        }
        break;
    }
}

/* Goes back to x = -260. */
extern "C" void boss_Wall_stateGoBack(boss_Wall *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        if (-260.0f < placeOf(self)[0])
            placeOf(self)[0] = placeOf(self)[0] - self->speed * self->frameTime;
        else
            boss_bossBase_setState(self, WALL_BACK, true);
        break;
    }
}

/* ---- The manager of the enemies ---- */

extern "C" void boss_EnemyManagerYellow_loadParam(boss_EnemyManagerYellow *self)
{
    s32 table = configPool_findTable("b_YellowParam.exdb", Exdbb_YellowParam_getTypeName());
    boss_YellowParam *param = Exdbb_YellowParam_getRow(table, boss_isRematch());
    self->interval = param->emRespownTime;
    self->most = param->emZakoMax;
}

const char *boss_EnemyManagerYellow::getStateName(s32 state)
{
    return state < 1 ? boss_EnemyManagerYellow_stateNames[state] : 0;
}

static const ShortName generatorPart = {"generator"};

/* Has the generator of the stage make an enemy when the last one is long enough ago and fewer than the most are alive. */
void boss_EnemyManagerYellow::doUpdate()
{
    if (!boss_areEnemiesAllowed() || bossState != 0)
        return;
    time += frameTime;
    if (enemy_getCount() < most) {
        if (interval <= time) {
            time = 0.0f;
            Octaword name = Octaword_fromText("enemy_generator0");
            Entity *object = entities_find(&name);
            if (object) {
                EnemyGenerator *generator = (EnemyGenerator *)object->query(generatorPart);
                if (generator) {
                    generator->generate(1);
                    time = 0.0f;
                }
            }
        }
    } else {
        time = 0.0f;
    }
}

/* ---- The lantern ---- */

const char *boss_FallObjct::getStateName(s32 state)
{
    return state < 1 ? boss_FallObjct_stateNames[state] : 0;
}

void boss_FallObjct::doUpdate()
{
    switch (bossState) {
    case LANTERN_PREPARING:
        break;
    case LANTERN_HANGS:
        boss_Puppet_play(model, "Fall");
        ((boss_Puppet *)model)->paused = true;
        break;
    case LANTERN_FALLS:
        boss_FallObjct_stateFall(this);
        break;
    }
}

/* Plays the fall once; what it does to the boss stands in boss_Yellow_stateDemo. */
extern "C" void boss_FallObjct_stateFall(boss_FallObjct *self)
{
    if (self->activeStep() == 0) {
        boss_Puppet_play(self->model, "Fall");
        boss_bossBase_advance(self, BOSS_STEP);
    }
}

/* ---- The boss: settings, effects, sounds ---- */

inline boss_YellowHarite::boss_YellowHarite()
{
}

/* Copies the row of this fight out of b_YellowParam.exdb; called once by the constructor. */
extern "C" void boss_Yellow_loadParam(boss_Yellow *self)
{
    s32 table = configPool_findTable("b_YellowParam.exdb", Exdbb_YellowParam_getTypeName());
    boss_YellowParam *param = Exdbb_YellowParam_getRow(table, boss_isRematch());
    self->jumpGravity = param->jumpGravity;
    self->jumpTime = param->jumpTime;
    self->jumpHight = param->jumpHight;
    self->moveTimeMin = param->moveTimeMin;
    self->moveTimeMax = param->moveTimeMax;
    self->moveSpeed = param->moveSpeed;
    self->hariteWait = param->hariteWait;
    self->haritePredict = param->haritePredict;
    self->hariteSpeed = param->hariteSpeed;
    self->stepSpeed = param->stepSpeed;
    self->stepAngle = param->stepAngle;
    self->damageBlinking = param->damageBlinking;
    self->specialAttackDamage = param->specialAttackDamage;
    self->JanetJumpGravity = param->JanetJumpGravity;
    self->JanetJumpTime = param->JanetJumpTime;
    self->JanetJumpHight = param->JanetJumpHight;
    self->JanetJumpVelocity = param->JanetJumpVelocity;
    self->yelHPMax = param->yelHPMax;
    self->janetBoot = param->janetBoot;
    self->hitStopTime = param->hitStopTime;
    self->dmgStackLimit = param->dmgStackLimit;
    self->nockBackRate = param->nockBackRate;
    self->nockBackTime = param->nockBackTime;
}

/* Tells each effect and sound its name and its place; called once by the constructor. */
extern "C" void boss_Yellow_nameEffects(boss_Yellow *self)
{
    boss_Effect_init(&self->falling, self, "fx_bs3_jump3_m", 8, 1);
    boss_Attachment_setNode(&self->falling, "mark_yel_center");
    boss_Effect_init(&self->leftShuriken, self, "fx_bs3_shuri2_m", 8, 1);
    boss_Attachment_setNode(&self->leftShuriken, "mark_yel_chichiL");
    boss_Effect_init(&self->rightShuriken, self, "fx_bs3_shuri2_m", 8, 1);
    boss_Attachment_setNode(&self->rightShuriken, "mark_yel_chichiR");
    boss_Effect_init(&self->beaten, self, "fx_bs3_ko_m", 1, 1);

    boss_Sound_init(&self->voiceJanet, self, "BOS8400", 1);
    boss_Sound_init(&self->voiceJanetJump, self, "BOS8401", 1);
    boss_Sound_init(&self->voiceShooting, self, "BOS8402", 1);
    boss_Sound_init(&self->voiceShotAll, self, "BOS8403", 1);
    boss_Sound_init(&self->voiceAim, self, "BOS8404", 1);
    boss_Sound_init(&self->voiceBlow, self, "BOS8405", 1);
    boss_Sound_init(&self->voiceKabuki, self, "BOS8406", 1);
    boss_Sound_init(&self->voiceStep, self, "BOS8407", 1);
    self->voiceStep.replaces = true;
    boss_Sound_init(&self->voiceInterrupted, self, "BOS8408", 1);
    boss_Sound_init(&self->voiceFall, self, "BOS8409", 1);
    boss_Sound_init(&self->voiceStruck, self, "BOS8410", 1);
    boss_Sound_init(&self->voiceDownHit, self, "BOS8411", 1);
    boss_Sound_init(&self->voiceDamage, self, "BOS8412", 1);
    boss_Sound_init(&self->voiceWeakPoint, self, "BOS8413", 1);
    boss_Sound_init(&self->voiceWait0, self, "BOS8414", 1);
    boss_Sound_init(&self->voiceWait1, self, "BOS8415", 1);
    boss_Sound_init(&self->voiceMock0, self, "BOS8416", 1);
    boss_Sound_init(&self->voiceMock1, self, "BOS8417", 1);
    boss_Sound_init(&self->voiceMock2, self, "BOS8418", 1);
    boss_Sound_init(&self->voiceBegin, self, "BOS8419", 1);
    boss_Sound_init(&self->voiceEntrance, self, "BOS8420", 1);
    boss_Sound_init(&self->voiceDown, self, "BOS8421", 1);
    boss_Sound_init(&self->unknown_1CF0, self, "BOS8422", 1);
    boss_Sound_init(&self->voiceBeaten, self, "BOS8423", 1);
    boss_Sound_init(&self->voiceVictory, self, "BOS8424", 1);
    boss_Sound_init(&self->unknown_1E70, self, "BOS8425", 1);

    boss_Sound_init(&self->takeOffNoise, self, "BOS8500", 0);
    boss_Sound_init(&self->landingNoise, self, "BOS8501", 0);
    boss_Sound_init(&self->blowNoise, self, "BOS8502", 0);
    boss_Sound_init(&self->shotNoise, self, "BOS8503", 0);
    boss_Sound_init(&self->unknown_20F0, self, "BOS8504", 0);
    boss_Sound_init(&self->unknown_2170, self, "BOS8505", 0);
    boss_Sound_init(&self->fallNoise, self, "BOS8506", 0);
    boss_Sound_init(&self->demoNoise, self, "BOS8507", 0);
    boss_Sound_init(&self->unknown_22F0, self, "BOS8508", 0);
    boss_Sound_init(&self->demoMusic, self, "yel_Ddemo", 0);
    boss_Sound_init(&self->woodNoise, self, "st_obj_wood_bound", 0);
    boss_Sound_init(&self->explosion, self, "COM2_Saru_Missile_Explosion", 0);
    boss_Sound_init(&self->beatenNoise, self, "COM2_Landing_M", 0);
    boss_Sound_init(&self->starsNoise, self, "COM2_Saru_PiyoPiyo", 0);

    self->voiceBlow.replaces = true;
    self->voiceStep.replaces = true;
    self->voiceShooting.replaces = true;
    self->voiceInterrupted.replaces = true;
    self->voiceFall.replaces = true;
    self->voiceDownHit.replaces = true;
    self->voiceDamage.replaces = true;
    self->voiceVictory.replaces = true;
    self->voiceBeaten.replaces = true;
    self->starsNoise.atOwner = false;
}

boss_Yellow::~boss_Yellow() throw()
{
    delete ball;
}

/* ---- The boss as a monkey, for the net and others ---- */

static const ShortName monkeyPart = {"monkey"};
static const LongName monkeyName = {"ape_bs3_00"};      /* his row in monkeyprofile.exdb */

void *boss_Yellow::query(u128 part)
{
    if (equal(part, monkeyPart))
        return boss_isMonkeyPartHidden() ? 0 : static_cast<boss_MonkeyPart *>(this);
    return 0;
}

void *boss_Yellow::getProfile()
{
    Octaword name = monkeyName;
    s32 table = configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName());
    return ExdbMonkeyProfile_findRow(table, name);
}

s32 boss_Yellow::getMonkeyValue04()
{
    return 2;
}

f32 boss_Yellow::getMonkeyValue08()
{
    return -1.0f;
}

f32 boss_Yellow::getMonkeyValue0C()
{
    return -1.0f;
}

void boss_Yellow::onMonkey14()
{
}

s32 boss_Yellow::getMonkeyValue18()
{
    return 0;
}

void boss_Yellow::onMonkey1C()
{
}

void boss_Yellow::onCaught()
{
    boss_bossBase_setState(this, YELLOW_CAUGHT, true);
    Puppet_setContext(model, 13);
    Octaword name = Octaword_fromText("ape_bs3_00");
    boss_markMonkey(&name);
}

void boss_Yellow::followNet(u128, const WorldMatrix *net)
{
    bits(origin) = net->row[3].q;
}

/* ---- Hits ---- */

static const ShortName enemyHit = {"enemy"};

/* Hits count: not while he falls from the perch, and not within the pause after some hits. */
static inline bool canBeHit(boss_Yellow *self) { return self->unknown_7B && self->cooldown <= 0.0f; }

/* Takes from the energy, but in one frame not more than the strongest hit. */
static inline bool takeEnergy(boss_Yellow *self, f32 power)
{
    f32 left = self->energy.before - power;
    if (self->energy.energy < left)
        return false;
    self->energy.energy = left;
    return true;
}

static inline void keepHit(boss_HitHistory *history, const Hit *hit, boss_Yellow *self)
{
    s32 next = self->history.next;
    s32 slot = history->next;
    self->history.next = next == 7 ? 0 : next + 1;
    ((BossHit *)history->entry)[slot] = *(const BossHit *)hit;
}

static inline void pushAway(boss_Yellow *self, Vec direction, f32 speed, f32 seconds)
{
    self->push.direction = normalized(direction);
    self->push.speed = speed;
    self->push.time = seconds;
    (s128 &)self->push.step = 0;
}

/* Another object hits him. Shape -1 is the ball before him that doUpdate enters while he shows his palm: a hit there interrupts
 * the blow. Any other hit takes energy and pushes him away. Hits by enemies do nothing. */
s32 boss_Yellow::onHit(Entity *, s32 shape, const Hit *hit)
{
    if (!boss_isPlayerAlive())
        return 0;
    if (!isAlive(this))
        return 0;
    if (bossState == YELLOW_CAUGHT)
        return 0;
    if (!canBeHit(this))
        return 0;
    if (equal(hit->kind, enemyHit))
        return 2;
    if (shape == -1) {
        boss_HitHistory *kept = &history;
        showsPalm = false;
        keepHit(kept, hit, this);
        boss_Attachment_start(&struck);
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.1f, 1.0f);
        boss_bossBase_setState(this, YELLOW_WEAK_POINT_HIT, true);
        boss_HitReaction_clearReports(&reaction);
        return 1;
    }
    boss_HitHistory *kept = &history;
    if (!boss_HitHistory_isNew(kept, hit))
        return 0;
    keepHit(kept, hit, this);
    DamageReceiver_getReaction(hitTable, hit);
    f32 power = hit->power;
    if (!takeEnergy(this, power))
        return 1;
    boss_HitReaction_hit(&reaction, power);
    pushAway(this, floats(withHeight((u128 &)hit->direction, 0.0f)), hit->power * nockBackRate, nockBackTime);
    return 1;
}

void boss_Yellow::interact()
{
    boss_HitList_deliver(&hits);
}

static const ShortName centerPoint = {"target0"};

/* The point "target0": the middle of the model, or 30 units above his place. */
bool boss_Yellow::getMatrix(u128 point, Matrix *out)
{
    if (m2c_ee_eq128(point, centerPoint)) {
        if (model) {
            *(UnitRows *)out = nodeRows(boss_Puppet_getModel(model), "mark_yel_center");
        } else {
            u128 place = asBits(add(floats(bits(origin)), floats(vectorZwFirst(0.0f, 30.0f, 0.0f, 0.0f))));
            *(UnitRows *)out = rowsAt(place);
        }
        return true;
    }
    return false;
}

/* Rotations. matching device: the working matrix and the result are two variables. */
static inline WorldMatrix rotationX(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 s = fastSin(radians);
    f32 c = fastCos(radians);
    u128 x = rotationRow(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

static inline WorldMatrix rotationY(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 s = fastSin(radians);
    f32 c = fastCos(radians);
    u128 x = rotationRow(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

static inline WorldMatrix rotationZ(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 s = fastSin(radians);
    f32 c = fastCos(radians);
    u128 x = rotationRow(c, s, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

/* matching device: as translationMatrix, with other types of the rows and one variable for two of them */
struct LeanTranslation {
    u128 x;
    VuWords y;
    u128 z;
    Vec w;
    LeanTranslation() {}
    LeanTranslation(const LeanTranslation &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline LeanTranslation leanTranslation(u128 place)
{
    LeanTranslation m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, floats(place), w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    u128 axis = (u128)vuUnitW;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)axis));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    axis = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.w = w;
    m.y = (VuWords)y;
    m.x = x;
    m.z = axis;
    return LeanTranslation(m);
}

static inline WorldMatrix operator*(const LeanTranslation &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }
static inline WorldMatrix operator*(const WorldMatrix &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }

/* The usual matrix of a boss, leaned forward around his x axis. */
WorldMatrix boss_Yellow::getWorldMatrix()
{
    return leanTranslation(bits(origin)) * boss_makeLookMatrix(direction) * rotationX(lean) * scaleMatrix(bits(scale));
}

/* A hit stopped what he did: he cries out. */
void boss_Yellow::onInterrupt()
{
    if (bossState == YELLOW_JANET_DAMAGE)
        boss_Attachment_start(boss_pickSound(0, &voiceDownHit, &voiceDamage, 0, 0, 0));
    else
        boss_Attachment_start(&voiceInterrupted);
}

void boss_Yellow::onPlayerHurt()
{
    if (bossState != YELLOW_DEFEATED)
        boss_Attachment_start(boss_pickSound(0, &voiceMock0, &voiceMock1, &voiceMock2, 0, 0));
}

void boss_Yellow::onPlayerBeaten()
{
    if (bossState != YELLOW_DEFEATED)
        boss_Attachment_start(&voiceVictory);
}

/* The model flashes, stronger for a stronger hit. */
void boss_Yellow::onDamage(f32 power)
{
    if (bossState == YELLOW_DEFEATED)
        return;
    if (power >= 10.0f)
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.65f, 1.0f);
    else
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.5f, 1.0f);
}

/* Chooses the state after a hit: beaten, down from the perch, hit on the floor, or the usual one. */
static inline __attribute__((always_inline)) void takeHit(boss_Yellow *self, s32 usualState)
{
    boss_Attachment_stop(&self->falling);
    if (self->bossState == YELLOW_DEFEATED) {
        boss_Puppet_play(self->model, "KO0");
        boss_Attachment_start(&self->voiceDown);
        boss_Attachment_start(&self->struck);
        boss_Attachment_startAfter(&self->beatenNoise, 0.5f);
        self->cooldown = 0.6f;
    } else if (self->energy.energy / self->energy.full < 0.0f && self->bossState != YELLOW_JANET) {
        boss_bossBase_setState(self, YELLOW_DEFEATED, true);
    } else if (self->bossState == YELLOW_JANET) {
        boss_bossBase_setState(self, YELLOW_JANET_DAMAGE, true);
        self->cooldown = 1.0f;
    } else if (self->bossState == YELLOW_JANET_DAMAGE) {
        boss_bossBase_setState(self, YELLOW_DOWN_DAMAGE, true);
    } else {
        boss_bossBase_setState(self, usualState, true);
    }
}

void boss_Yellow::onFlinch()
{
    takeHit(this, YELLOW_DAMAGE);
}

void boss_Yellow::onKnockDown()
{
    takeHit(this, YELLOW_DAMAGE1);
}

/* ---- Every frame ---- */

/* Draws the next attack. boss_mode_select.exdb has a row for each of three levels of his energy and three of the distance to
 * the player; its columns are the six states below. When the last attack janet is janetBoot seconds ago, it comes next. */
static inline __attribute__((always_inline)) void drawAttack(boss_Yellow *self)
{
    s32 near = 2 - boss_getDistanceLevel(placeOf(self).q, boss_getPlayerPosition(), 0);
    s32 column = boss_pickMode(boss_getHpLevel(0, 3, self->energy.energy / self->energy.full) * 3 + near);
    s32 attacks[] = {YELLOW_KABUKI_STEP, YELLOW_HARITE, YELLOW_JANET, YELLOW_WAIT, YELLOW_MOVE, YELLOW_JUMP};
    boss_bossBase_setState(self, attacks[column], true);
    self->unknown_7B = true;
    if (self->janetTime >= self->janetBoot)
        boss_bossBase_setState(self, YELLOW_JANET, true);
}

/* boss_Yellow::doUpdate stands in yellow/update.cpp, because it needs another option of the compiler. */

/* The model, the ball and the shapes get their places. */
void boss_Yellow::doPreDraw()
{
    Puppet_setDirection(model, bits(direction));
    boss_ColorFlash_apply(&flash);
    if (ball) {
        ball->matrix = getWorldMatrix();
        Puppet_setPosition(ball, &bits(origin));
        boss_Puppet_placeModel(ball);
    }
    boss_ShapeList_enter(&shapes);
    u128 head = asBits(add(floats(bits(origin)), floats(vectorZwFirst(0.0f, 18.0f, 0.0f, 0.0f))));
    Octaword name = Octaword_fromText("ape_bs3_00");
    boss_enterMonkey(head, &name);
}

const char *boss_Yellow::getStateName(s32 state)
{
    return state < 17 ? boss_Yellow_stateNames[state] : 0;
}

/* ---- States ---- */

static inline void setReaction(boss_Yellow *self, bool flinches, bool addsUp)
{
    boss_HitReaction_setFlinches(&self->reaction, flinches);
    boss_HitReaction_setAddsUp(&self->reaction, addsUp);
}

/* Waits until the motion that plays now is over. */
static inline void awaitMotion(boss_Yellow *self)
{
    self->awaitsMotion = true;
    self->awaitedMotion = 0;
}

/* Two seconds and the end of the motion pass, then he attacks. He turns to the player meanwhile. */
extern "C" void boss_Yellow_stateWait(boss_Yellow *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        setReaction(self, true, true);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_play(self->model, "Taiki");
        self->stepDelay = 2.0f;
        break;
    case 1:
        boss_Attachment_start(boss_pickSound(0, &self->voiceWait0, &self->voiceWait1, 0, 0, 0));
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self);
        break;
    case 2:
        drawAttack(self);
        break;
    }
    u128 toward = boss_blendDirection(bits(self->direction), boss_getDirectionToPlayer(bits(self->origin)), 1.0f);
    bits(self->direction) = asBits(normalized(floats(withHeight(toward, 0.0f))));
}

/* Moves by one frame along a throw. */
template <class Throw>
static inline void moveAlong(boss_Yellow *self, Throw &flight, f32 gravity)
{
    f32 seconds = self->frameTime;
    placeOf(self).q = asBits(add(floats(placeOf(self).q), scaled(floats(pointOf(flight.velocity).q), seconds)));
    pointOf(flight.velocity)[1] = pointOf(flight.velocity)[1] - gravity * seconds;
}

static const ShortName jumpHit = {"bash"};

static inline u128 transform(const WorldMatrix &m, u128 point)
{
    Vec v = floats(point);
    Vec r = __builtin_mips5900_vmulbc(15, floats(m.row[0].q), v, 1, floats(m.row[0].q));
    r = __builtin_mips5900_vmaddbc(15, r, floats(m.row[1].q), v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, floats(m.row[2].q), v, 4, r);
    r = __builtin_mips5900_vmaddbc(15, r, floats(m.row[3].q), v, 8, r);
    return (u128)r;
}

/* Jumps across to another part of the arena in jumpTime seconds. On the way down he hits what is within 5 units with a power of 20. */
extern "C" void boss_Yellow_stateJump(boss_Yellow *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        setReaction(self, true, true);
        boss_Puppet_play(self->model, "JumpStart");
        Point target;
        target.q = boss_Yellow_pickJumpTarget(self);
        boss_bossBase_advance(self, BOSS_STEP);
        f32 seconds = self->jumpTime;
        f32 gravity = self->jumpGravity;
        bits(self->jump.velocity) = asBits(scaled(sub(floats(target.q), floats(placeOf(self).q)), 1.0f / seconds));
        self->jump.gravity = gravity;
        self->jump.time = seconds;
        boss_Throw flight(placeOf(self)[1], 0.0f, seconds, self->jumpHight, gravity, 10.0f);
        boss_Throw_solve(&flight, 1);
        pointOf(self->jump.velocity)[1] = flight.speed;
        boss_Effect_setPosition(&self->takeOff, placeOf(self).q);
        boss_Attachment_startAfter(&self->takeOff, 0.3f);
        boss_Attachment_startAfter(&self->takeOffNoise, 0.3f);
        self->stepDelay = 0.4f;
        break;
    }
    case 1:         /* up */
        setReaction(self, false, false);
        moveAlong(self, self->jump, self->jump.gravity);
        self->jump.time -= self->frameTime;
        if (self->jump.time <= self->jumpTime * 0.5f)
            boss_bossBase_advance(self, BOSS_STEP);
        directionOf(self).q = boss_Yellow_getDirectionToPlayer(self);
        break;
    case 2: {       /* down */
        moveAlong(self, self->jump, self->jump.gravity);
        if (self->jump.time <= 0.1f) {
            boss_bossBase_advance(self, BOSS_STEP);
            boss_Puppet_play(self->model, "JumpEnd");
        }
        self->jump.time -= self->frameTime;
        directionOf(self).q = boss_Yellow_getDirectionToPlayer(self);
        WorldMatrix matrix = self->getWorldMatrix();
        boss_HitList_addSphere(&self->hits, transform(matrix, vectorZwFirst(0.0f, 0.0f, 0.0f, 1.0f)), self,
                      BossHit(20.0f, vectorZwFirst(0.0f, -1.0f, 0.0f, 0.0f), placeOf(self).q, jumpHit, nextSerial()), 5.0f);
        break;
    }
    case 3:         /* the last tenth of a second */
        moveAlong(self, self->jump, self->jump.gravity);
        if (self->jump.time <= 0.0f) {
            boss_bossBase_advance(self, BOSS_STEP);
            placeOf(self)[1] = 0.0f;
        }
        self->jump.time -= self->frameTime;
        directionOf(self).q = boss_Yellow_getDirectionToPlayer(self);
        break;
    case 4:         /* he lands */
        boss_Effect_setPosition(&self->landing, placeOf(self).q);
        boss_Attachment_start(&self->landing);
        boss_Attachment_start(&self->shake);
        boss_Attachment_start(&self->landingNoise);
        boss_bossBase_advance(self, BOSS_STEP);
        directionOf(self).q = boss_Yellow_getDirectionToPlayer(self);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        break;
    case 5:
        placeOf(self)[1] = 0.0f;
        drawAttack(self);
        break;
    }
}

/* matching device: each number of a vector is reached through a reference with a place of its own on the stack */
struct PlainLane {
    u128 *vector;
    s32 axis;
} __attribute__((aligned(16)));
extern "C" void simd_VectorElement_construct(PlainLane *self, u128 *vector, s32 axis);    /* its constructor */

static inline f32 readLane(const PlainLane &lane) { return simd_Vector_get(*lane.vector, lane.axis); }

static inline void writeLane(const PlainLane &lane, f32 value)
{
    s32 axis = lane.axis;
    u128 *vector = lane.vector;
    /* matching device: the number is finished before the vector is loaded */
    asm("" : "+f"(value) : : "memory");
    *vector = simd_Vector_with(*vector, axis, value);
}

/* matching device: the same with the number finished before the reference is read */
static inline void writeLaneAfter(const PlainLane &lane, f32 value)
{
    asm("" : "+f"(value) : : "memory");
    s32 axis = lane.axis;
    u128 *vector = lane.vector;
    *vector = simd_Vector_with(*vector, axis, value);
}

/* Keeps a point 10 units inside of the arena. matching device: a macro, so that no address of the references is formed before
 * the first call. */
#define KEEP_INSIDE(point, lane)                        \
    simd_VectorElement_construct(&lane[0], point, 0);                  \
    simd_VectorElement_construct(&lane[1], point, 0);                  \
    writeLane(lane[0], readLane(lane[1]) >? -105.0f);   \
    simd_VectorElement_construct(&lane[2], point, 0);                  \
    simd_VectorElement_construct(&lane[3], point, 0);                  \
    writeLane(lane[2], readLane(lane[3]) <? 105.0f);    \
    simd_VectorElement_construct(&lane[4], point, 2);                  \
    simd_VectorElement_construct(&lane[5], point, 2);                  \
    writeLane(lane[4], readLane(lane[5]) >? -55.0f);    \
    simd_VectorElement_construct(&lane[6], point, 2);                  \
    simd_VectorElement_construct(&lane[7], point, 2);                  \
    writeLane(lane[6], readLane(lane[7]) <? 65.0f);

static inline void turnY(WorldMatrix &result, WorldMatrix &m, f32 radians)
{
    Matrix_construct(&m);
    f32 s = fastSin(radians);
    f32 c = fastCos(radians);
    u128 x = simd_Vector_make(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    result.row[0].q = m.row[0].q;
    result.row[1].q = m.row[1].q;
    result.row[2].q = m.row[2].q;
    result.row[3].q = m.row[3].q;
}

/* A point 40 units before him, up to half of stepAngle beside his direction. */
static inline __attribute__((always_inline)) u128 pickStepTarget(boss_Yellow *self, WorldMatrix &turn, WorldMatrix &scratch)
{
    f32 half = self->stepAngle * 0.01745329f * 0.5f;
    turnY(turn, scratch, Random_float(gameRandom, -half, half));
    Vec way = floats(multiplyMatrixVector(turn, bits(self->direction)));
    return (u128)__builtin_mips5900_vadd(15, floats(bits(self->origin)), scaled(way, 40.0f), floats(bits(self->origin)));
}

/* Begins one step of half a second. */
static inline void beginStep(boss_Yellow *self, u128 target)
{
    Vec to = floats(target);
    u128 way = simd_normalize(Vector_withHeight((u128)__builtin_mips5900_vsub(15, to, floats(bits(self->origin)), to), 0.0f));
    bits(self->direction) = way;
    self->kabuki.velocity = scaled(floats(way), self->stepSpeed);
    self->kabuki.time = 0.5f;
    boss_bossBase_advance(self, BOSS_STEP);
}

/* matching device: macros, because the end of each step stands in the function three times */
#define MOVE_STEP(self) {                                                                                           \
    f32 seconds = self->frameTime;                                                                                  \
    bits(self->origin) = (u128)__builtin_mips5900_vadd(15, floats(bits(self->origin)),                              \
                                                       scaled(self->kabuki.velocity, seconds), floats(bits(self->origin))); \
    self->kabuki.time -= seconds;                                                                                   \
}
#define END_STEP(self)                                                                      \
    Octaword_write(&name, "");                                                              \
    ShockWave_create(name, "yellow_step", bits(self->origin), self);                  \
    boss_bossBase_advance(self, BOSS_STEP);                                                 \
    boss_Attachment_start(&self->shake);

/* Three steps toward the player, each with a shock wave at its end. After damage hits do not interrupt them. */
extern "C" void boss_Yellow_stateKabukiStep(boss_Yellow *self)
{
    /* matching device: the variables follow the order in which the original temporaries were created */
    WorldMatrix first, second;
    PlainLane lanes1[8];
    Octaword name;
    PlainLane lanes3[8];
    PlainLane lanes5[8];
    u128 target1, target3, target5;
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        if (self->previousState == YELLOW_DAMAGE)
            setReaction(self, false, false);
        else if (self->previousState == YELLOW_DAMAGE1)
            setReaction(self, false, false);
        else
            setReaction(self, true, true);
        boss_Puppet_play(self->model, "Kabuki");
        bits(self->direction) = boss_Yellow_getDirectionToPlayer(self);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->voiceKabuki);
        self->stepDelay = 0.7f;
        break;
    case 1: {
        boss_HitReaction *reaction = &self->reaction;
        boss_HitReaction *again = reaction;
        boss_HitReaction_setFlinches(reaction, 0);
        /* matching device: an unused value after the first call frees a place for the loads of the constants */
        asm("" : "+r"(reaction));
        boss_HitReaction_setAddsUp(again, 0);
        boss_Attachment_start(&self->voiceStep);
        target1 = pickStepTarget(self, first, second);
        u128 *point = &target1;
        KEEP_INSIDE(point, lanes1);
        beginStep(self, target1);
        break;
    }
    case 2:
        MOVE_STEP(self);
        if (self->kabuki.time <= 0.0f) {
            END_STEP(self);
            self->stepDelay = 0.2f;
            boss_Attachment_start(&self->stamp);
            boss_Attachment_start(&self->landingNoise);
        }
        break;
    case 3:
        boss_Attachment_start(&self->voiceStep);
        {
            target3 = pickStepTarget(self, second, first);
            u128 *point = &target3;
            KEEP_INSIDE(point, lanes3);
            beginStep(self, target3);
        }
        break;
    case 4:
        MOVE_STEP(self);
        if (self->kabuki.time <= 0.0f) {
            END_STEP(self);
            self->stepDelay = 0.2f;
            boss_Attachment_start(&self->stamp);
            boss_Attachment_start(&self->landingNoise);
        }
        break;
    case 5:
        boss_Attachment_start(&self->voiceStep);
        {
            target5 = pickStepTarget(self, second, first);
            u128 *point = &target5;
            KEEP_INSIDE(point, lanes5);
            beginStep(self, target5);
        }
        break;
    case 6:
        MOVE_STEP(self);
        if (self->kabuki.time <= 0.0f) {
            END_STEP(self);
            self->awaitedMotion = 0;
            self->awaitsMotion = true;
            boss_Attachment_start(&self->stamp);
            boss_Attachment_start(&self->landingNoise);
        }
        break;
    case 7:
        boss_HitReaction_setFlinches(&self->reaction, 0);
        drawAttack(self);
        break;
    }
}

static const ShortName palmHit = {"bash"};

/* self->getWorldMatrix(). matching device: with the address of the result written out it goes into the variable at once */
static inline void writeWorldMatrix(WorldMatrix *out, boss_bossBase *self)
{
    typedef void (*Write)(WorldMatrix *out, boss_bossBase *self);
    (*(Write **)self)[11](out, self);
}

/*
 * Aims for hariteWait - haritePredict seconds and then runs at the player with his palm. Step 1 looks where the player is, step 2
 * looks again and aims by the way that he went between (boss_Yellow_aimHarite). The names of the settings say that
 * haritePredict seconds should pass between the two, but step 1 sets no stepDelay: it is one frame. While he aims a hit at his
 * palm stops him.
 */
extern "C" void boss_Yellow_stateHarite(boss_Yellow *self)
{
    PlainLane height;
    WorldMatrix matrix;
    BossHit hit;
    u128 target;
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        setReaction(self, false, false);
        bits(self->direction) = boss_Yellow_getDirectionToPlayer(self);
        boss_Puppet_play(self->model, "Harite0");
        bits(self->harite.seen) = bits(self->origin);
        bits(self->harite.target) = bits(self->origin);
        bits(self->harite.unknown_40) = bits(self->origin);
        bits(self->harite.end) = bits(self->origin);
        s64 serial = nextSerial();
        self->harite.serial = serial;
        boss_bossBase_advance(self, BOSS_STEP);
        self->showsPalm = true;
        self->stepDelay = self->hariteWait - self->haritePredict;
        boss_Attachment_start(&self->voiceAim);
        break;
    }
    case 1:
        self->showsPalm = false;
        target = boss_getPlayerPosition();
        /* matching device: the reference to the height stays on the stack */
        height.vector = &target;
        height.axis = 1;
        target = simd_Vector_with(target, height.axis, 0.0f);
        bits(self->harite.seen) = target;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        boss_Yellow_aimHarite(self);
        boss_Puppet_play(self->model, "Harite1");
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->blow);
        boss_Attachment_stop(&self->voiceAim);
        boss_Attachment_startAfter(&self->voiceBlow, 0.1f);
        boss_Attachment_start(&self->blowNoise);
        boss_Attachment_start(&self->shake);
        break;
    case 3: {       /* runs; hits a line 30 units high and 10 thick, 5 units before him, with a power of 20 */
        if (boss_bossBase_getTime(self, BOSS_STEP) > 0.3f) {
            boss_Attachment_start(&self->blow);
            boss_Attachment_start(&self->shake);
            boss_Attachment_start(&self->blowNoise);
            boss_bossBase_resetTime(self, BOSS_STEP);
        }
        f32 seconds = self->frameTime;
        Vec way = scaled(self->harite.velocity, seconds);
        bits(self->origin) = (u128)__builtin_mips5900_vadd(15, floats(bits(self->origin)), way, floats(bits(self->origin)));
        self->harite.time -= seconds;
        writeWorldMatrix(&matrix, self);
        Vec local = floats(vectorZwFirst(0.0f, 0.0f, 5.0f, 1.0f));
        Vec height = floats(vectorZwFirst(0.0f, 30.0f, 0.0f, 0.0f));
        Vec place = __builtin_mips5900_vmulbc(15, floats(matrix.row[0].q), local, 1, floats(matrix.row[0].q));
        place = __builtin_mips5900_vmaddbc(15, place, floats(matrix.row[1].q), local, 2, floats(matrix.row[1].q));
        place = __builtin_mips5900_vmaddbc(15, place, floats(matrix.row[2].q), local, 4, floats(matrix.row[2].q));
        Vec from = __builtin_mips5900_vmaddbc(15, place, floats(matrix.row[3].q), local, 8, place);
        Vec to = __builtin_mips5900_vadd(15, from, height, height);
        hit.direction = bits(self->direction);
        hit.position = bits(self->origin);
        hit.power = 20.0f;
        hit.kind = palmHit;
        hit.serial = self->harite.serial;
        boss_HitList_addCapsule(&self->hits, (u128)from, (u128)to, self, 10.0f, hit);
        if (self->harite.time <= 0.0f)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 4:
        boss_Puppet_play(self->model, "Harite2");
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_Attachment_stop(&self->voiceBlow);
        break;
    case 5:         /* looks round for the player, to the left or to the right */
        if (boss_getAngleBetween(bits(self->direction), boss_getDirectionToPlayer(bits(self->origin))) > 0.0f)
            boss_Puppet_play(self->model, "Harite3");
        else
            boss_Puppet_play(self->model, "Harite4");
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 6:
        bits(self->direction) = boss_blendDirection(bits(self->direction), boss_getDirectionToPlayer(bits(self->origin)), 10.0f);
        if (boss_bossBase_getTime(self, BOSS_STEP) > 0.5f)
            drawAttack(self);
        break;
    }
}

/* matching device: single instructions for greater and smaller, after the references are on the stack */
static inline f32 atLeast(f32 least, f32 value)
{
    asm("max.s %0,%0,%1" : "+f"(least) : "f"(value));
    return least;
}
static inline f32 atMost(f32 most, f32 value)
{
    asm("min.s %0,%0,%1" : "+f"(most) : "f"(value));
    return most;
}

static inline Point operator*(const WorldMatrix &m, Point p)
{
    Vec sum, last;
    sum = __builtin_mips5900_vmulbc(15, floats(m.row[0].q), floats(p.q), 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, floats(m.row[1].q), floats(p.q), 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, floats(m.row[2].q), floats(p.q), 4, sum);
    last = __builtin_mips5900_vmaddbc(15, sum, floats(m.row[3].q), floats(p.q), 8, last);
    return Point(asBits(last));
}
static inline Point operator*(Point v, f32 factor) { return Point(asBits(scaled(floats(v.q), factor))); }
static inline Point operator+(Point a, Point b) { return Point(asBits(add(floats(a.q), floats(b.q)))); }
static inline Point operator-(Point a, Point b) { return Point(asBits(sub(floats(a.q), floats(b.q)))); }

static inline f32 pickBetween(f32 low, f32 high) { return Random_float(gameRandom, low, high); }

/* One step to the side, moveTimeMin to moveTimeMax seconds long: of the two sides the one that leads farther away from the
 * player. */
extern "C" void boss_Yellow_stateMove(boss_Yellow *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        setReaction(self, true, true);
        u128 forward = boss_Yellow_getDirectionToPlayer(self);
        Point left = rotationY(1.5707964f) * Point(forward);
        Point right = rotationY(-1.5707964f) * Point(forward);
        f32 seconds = pickBetween(self->moveTimeMin, self->moveTimeMax);
        left = left * self->moveSpeed * seconds + placeOf(self);
        right = right * self->moveSpeed * seconds + placeOf(self);
        left[0] = atLeast(-105.0f, left[0]);
        left[0] = atMost(105.0f, left[0]);
        left[2] = atLeast(-55.0f, left[2]);
        left[2] = atMost(65.0f, left[2]);
        right[0] = atLeast(-105.0f, right[0]);
        right[0] = atMost(105.0f, right[0]);
        right[2] = atLeast(-55.0f, right[2]);
        right[2] = atMost(65.0f, right[2]);
        f32 leftDistance = length(floats((left - Point(boss_getPlayerPosition())).q));
        f32 rightDistance = length(floats((right - Point(boss_getPlayerPosition())).q));
        if (leftDistance > rightDistance) {
            pointOf(self->move.velocity) = (left - placeOf(self)) * (1.0f / seconds);
            boss_Puppet_play(self->model, "TaikiL");
        } else {
            pointOf(self->move.velocity) = (right - placeOf(self)) * (1.0f / seconds);
            boss_Puppet_play(self->model, "TaikiR");
        }
        self->move.seconds = seconds;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 1:
        placeOf(self) = placeOf(self) + pointOf(self->move.velocity) * self->frameTime;
        directionOf(self) = boss_blendDirection(directionOf(self).q, boss_getDirectionToPlayer(placeOf(self).q), 2.0f);
        if (boss_bossBase_getTime(self, BOSS_STEP) > self->move.seconds)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        break;
    case 3:
        drawAttack(self);
        break;
    }
}

/* Sets the speed of a jump to the perch or back. */
static inline void beginFlight(boss_Yellow *self, u128 target, boss_Throw &flight)
{
    boss_Throw_solve(&flight, 1);
    pointOf(self->janet.velocity)[1] = flight.speed;
    self->janet.time = flight.time;
    bits(self->janet.velocity) =
        asBits(scaled(sub(floats(target), floats(bits(self->origin))), 1.0f / self->JanetJumpTime));
    pointOf(self->janet.velocity)[1] = flight.speed;
}

static inline void fly(boss_Yellow *self)
{
    f32 seconds = self->frameTime;
    Point *place = &placeOf(self);
    place->q = asBits(add(floats(place->q), scaled(floats(bits(self->janet.velocity)), seconds)));
    loosePointOf(self->janet.velocity)[1] = loosePointOf(self->janet.velocity)[1] - self->JanetJumpGravity * seconds;
}

static inline bool isStill(boss_Wall *wall) { return !(wall->bossState == WALL_COME_OUT || wall->bossState == WALL_GO_BACK); }

/*
 * The attack "janet": after a cut-in picture he jumps on the perch at x = -210, 50 units high, and throws seven shuriken at
 * the player, the last two with ropes. Then he jumps back into the middle of the arena, and the wall comes out. The time
 * between two shots and the wait at the end depend on his energy. While the wall moves he draws another attack instead.
 */
extern "C" void boss_Yellow_stateJanet(boss_Yellow *self)
{
    s32 step = -1;
    self->janetTime = 0.0f;
    if (!self->awaitsMotion && !(self->stepDelay > self->janetTime))
        step = self->step;
    switch (step) {
    case -1:
        break;
    case 0:
        setReaction(self, false, false);
        if (!isStill(self->wall))
            drawAttack(self);
        else
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1: {       /* a ball falls on him and smoke hides him */
        f32 seconds = 0.7f;
        boss_Puppet_play(self->model, "Janet1");
        boss_Puppet *ball = new boss_Puppet(self, Octaword_fromText("obj_yel_tama_m"), boss_Yellow_ballMotions, 1);
        self->ball = ball;
        boss_Puppet_play((PuppetModel *)ball, "Janet1");
        boss_Attachment_startAfter(&self->smoke, seconds);
        boss_Effect_setPosition(&self->smoke, placeOf(self).q);
        boss_Attachment_startAfter(&self->explosion, seconds);
        self->janet.unknown_19 = false;
        boss_Cutin_create("UI_yel_cutin1_m", true, 3.25f);
        boss_Attachment_start(&self->voiceJanet);
        boss_Attachment_startAfter(&self->voiceJanetJump, 3.5f);
        boss_Yellow_shots = 0;
        boss_JanetWeapon_isCalledOff = 1;
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.8f;
        break;
    }
    case 2:
        delete self->ball;
        self->ball = 0;
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.2f;
        break;
    case 3:
        boss_releasePlayer();
        boss_switchCamera("Janet3", 0.5f);
        self->hasBattleCamera = false;
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.1f;
        break;
    case 4: {
        boss_bossBase_advance(self, BOSS_STEP);
        u128 target = vectorZwFirst(-210.0f, 0.0f, 0.0f, 0.0f);
        placeOf(self)[1] = 0.0f;
        boss_Throw flight(placeOf(self)[1], 50.0f, self->JanetJumpTime, self->JanetJumpHight, self->JanetJumpGravity,
                          self->JanetJumpVelocity);
        beginFlight(self, target, flight);
        self->janet.leans = false;
        break;
    }
    case 5:         /* up; he turns over in the air */
        if (boss_Puppet_hasPlayed(self->model, 0))
            self->janet.leans = true;
        if (self->janet.leans)
            self->lean += self->frameTime * 25.0f;
        directionOf(self).q = boss_blendDirection(directionOf(self).q, vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f), 0.5f);
        fly(self);
        self->janet.time -= self->frameTime;
        if (self->janet.time <= 0.2f) {
            self->lean = 0.0f;
            boss_Puppet_play(self->model, "Janet3");
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 6: {       /* lands on the perch */
        setReaction(self, true, true);
        LoosePoint player;
        player.q = boss_getPlayerPosition();
        if (player[0] <= -160.0f)
            directionOf(self).q = boss_blendDirection(directionOf(self).q, vectorZwFirst(1.0f, 0.0f, 0.0f, 0.0f), 0.6f);
        else
            directionOf(self).q = boss_blendDirection(directionOf(self).q, boss_getDirectionToPlayer(placeOf(self).q), 0.6f);
        fly(self);
        self->janet.time -= self->frameTime;
        if (self->janet.time <= 0.0f) {
            placeOf(self)[1] = 50.0f;
            boss_Effect_setPosition(&self->landing, placeOf(self).q);
            boss_Attachment_start(&self->landing);
            boss_Attachment_start(&self->woodNoise);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    }
    case 7: {       /* takes the shuriken out */
        self->isOnPerch = true;
        s32 on;
        /* matching device: the second 1 is made after the first one was stored */
        asm("li %0,1" : "=r"(on) : "m"(self->isOnPerch));
        (u8 &)self->unknown_7B = on;
        LoosePoint player;
        player.q = boss_getPlayerPosition();
        if (player[0] <= -160.0f)
            directionOf(self).q = vectorZwFirst(1.0f, 0.0f, 0.0f, 0.0f);
        else
            directionOf(self).q = boss_Yellow_getDirectionToPlayer(self);
        f32 seconds = 3.4f;
        boss_Puppet_play(self->model, "Janet4");
        boss_bossBase_advance(self, BOSS_STEP);
        boss_JanetWeapon_isCalledOff = 0;
        boss_Attachment_startAfter(&self->leftShuriken, seconds);
        boss_Attachment_startAfter(&self->rightShuriken, seconds);
        boss_Attachment_startAfter(&self->voiceShooting, 4.4f);
        self->stepDelay = 1.6f;
        break;
    }
    case 8:         /* one shot, left and right by turns; after the last one the test of step 9 runs at once */
        if (boss_Yellow_shots < 7) {
            bool isOdd = boss_Yellow_shots & 1;
            u128 from = *(isOdd ? &boss_Puppet_getNodeMatrix(self->model, "mark_yel_chichiL").row[3].q
                                : &boss_Puppet_getNodeMatrix(self->model, "mark_yel_chichiR").row[3].q);
            bool hasRope = boss_Yellow_shots >= 5;
            new boss_JanetWeapon(from, entity_getNearestTargetPoint(getPlayer(), from), self, hasRope, -1.0f);
            boss_Attachment_start(&self->shotNoise);
            boss_Yellow_shots++;
            self->stepDelay = boss_getGeneralFloat(0, boss_getHpLevel(1, 5, self->energy.energy / self->energy.full));
        } else {
            boss_bossBase_advance(self, BOSS_STEP);
        }
    case 9:
        if (boss_bossBase_getTime(self, BOSS_STEP) >=
            boss_getGeneralFloat(1, boss_getHpLevel(1, 5, self->energy.energy / self->energy.full))) {
            boss_Attachment_stop(&self->leftShuriken);
            boss_Attachment_stop(&self->rightShuriken);
            boss_bossBase_advance(self, BOSS_STEP);
            boss_HitReaction_setAddsUp(&self->reaction, 0);
            boss_HitReaction_setFlinches(&self->reaction, 0);
        }
        break;
    case 10:
        boss_JanetWeapon_isCalledOff = 1;
        boss_Puppet_play(self->model, "Taiki");
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_stop(&self->voiceShooting);
        boss_Attachment_start(&self->voiceShotAll);
        break;
    case 11: {      /* back into the middle of the arena */
        u128 target = vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f);
        boss_Throw flight(placeOf(self)[1], 0.0f, self->JanetJumpTime, self->JanetJumpHight, self->JanetJumpGravity,
                          self->JanetJumpVelocity);
        beginFlight(self, target, flight);
        boss_Puppet_play(self->model, "Janet7");
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.4f;
        boss_bossBase_setState(self->wall, WALL_COME_OUT, true);
        self->isOnPerch = false;
        break;
    }
    case 12:
        fly(self);
        self->janet.time -= self->frameTime;
        if (self->janet.time <= 0.1f) {
            boss_bossBase_advance(self, BOSS_STEP);
            boss_Puppet_play(self->model, "JumpEnd");
        }
        break;
    case 13:
        fly(self);
        if (self->janet.time <= 0.0f) {
            boss_bossBase_advance(self, BOSS_STEP);
            placeOf(self)[1] = 0.0f;
            boss_Effect_setPosition(&self->landing, placeOf(self).q);
            boss_Attachment_start(&self->landing);
            boss_Attachment_start(&self->landingNoise);
            self->awaitedMotion = 0;
            self->awaitsMotion = true;
        }
        self->janet.time -= self->frameTime;
        break;
    case 14:
        boss_HitReaction_setAddsUp(&self->reaction, 1);
        boss_HitReaction_setFlinches(&self->reaction, 1);
        drawAttack(self);
        break;
    }
}

/* Reels and then answers with kabuki steps. He blinks for damageBlinking seconds. */
extern "C" void boss_Yellow_stateDamage(boss_Yellow *self)
{
    s32 step = self->activeStep();
    boss_HitReaction *reaction = &self->reaction;
    switch (step) {
    case -1:
        break;
    case 0: {
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_play(self->model, "Damage0");
        /* matching device: the number stays in f1 while f0 gets 0.2 */
        register f32 seconds asm("$f1") = self->damageBlinking;
        self->awaitsMotion = true;
        self->blinkTime = seconds;
        self->awaitedMotion = 0;
        self->blinkDelay = 0.2f;
        boss_Attachment_start(&self->voiceDamage);
        boss_HitReaction_setFlinches(reaction, 0);
        boss_HitReaction_setAddsUp(reaction, 0);
        break;
    }
    case 1:
        self->unknown_7B = step;
        boss_bossBase_setState(self, YELLOW_KABUKI_STEP, true);
        break;
    }
}

/* The same after a stronger hit, without blinking. */
extern "C" void boss_Yellow_stateDamage1(boss_Yellow *self)
{
    s32 step = self->activeStep();
    boss_HitReaction *reaction = &self->reaction;
    switch (step) {
    case -1:
        break;
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_play(self->model, "Damage1");
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_Attachment_start(&self->voiceDamage);
        boss_HitReaction_setFlinches(reaction, 0);
        boss_HitReaction_setAddsUp(reaction, 0);
        break;
    case 1:
        self->unknown_7B = step;
        boss_bossBase_setState(self, YELLOW_KABUKI_STEP, true);
        break;
    }
}

/* Puts him into the middle of the arena, looking along z. */
static inline void standInTheMiddle(boss_Yellow *self)
{
    s128 zeroPair = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 onePair = m2c_ee_ppacw_bits(0.0f, 1.0f);
    s128 front = m2c_ee_ppacw(onePair, zeroPair);
    s128 zero = m2c_ee_ppacw(zeroPair, zeroPair);
    (s128 &)self->direction = front;
    (s128 &)self->origin = zero;
}

/* Falls from the perch into the middle of the arena and lies there for five seconds; now the lantern can hit him. */
extern "C" void boss_Yellow_stateJanetDamage(boss_Yellow *self)
{
    self->janetTime = 0.0f;
    s32 step = -1;
    if (!self->awaitsMotion && !(self->stepDelay > self->janetTime))
        step = self->step;
    switch (step) {
    case -1:
        break;
    case 0: {
        boss_Attachment_stop(&self->leftShuriken);
        boss_Attachment_stop(&self->rightShuriken);
        boss_Cutin_cancel();
        setReaction(self, false, false);
        boss_Puppet *puppet = (boss_Puppet *)self->model;
        puppet->fadeSeconds = 0.0f;
        boss_Puppet_play((PuppetModel *)puppet, "Janet8");
        boss_bossBase_advance(self, BOSS_STEP);
        self->unknown_7B = false;
        boss_bossBase_setState(self->wall, WALL_COME_OUT, true);
        boss_Attachment_start(&self->voiceInterrupted);
        boss_Attachment_startAfter(&self->voiceFall, 1.0f);
        boss_Attachment_start(&self->fallNoise);
        self->unknown_151 = false;
        boss_Attachment_startAfter(&self->falling, 0.5f);
        boss_JanetWeapon_isCalledOff = 1;
        break;
    }
    case 1: {
        standInTheMiddle(self);
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitsMotion = true;
        ((boss_Puppet *)self->model)->fadeSeconds = 0.0f;
    anyMotion:      /* matching device: step 4 ends in the same store, reached by a jump */
        self->awaitedMotion = 0;
        break;
    }
    case 2:
        boss_Attachment_stop(&self->falling);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 3:         /* on the floor */
        setReaction(self, true, true);
        bits(self->direction) = vectorZwFirst(1.0f, 0.0f, 0.0f, 0.0f);
        self->unknown_7B = true;
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->voiceDown);
        self->stepDelay = 5.0f;
        break;
    case 4: {       /* gets up */
        s32 on = 1;
        /* matching device: the argument of the call is the base of the store before it */
        register boss_Puppet *puppet asm("a0") = (boss_Puppet *)self->model;
        (u8 &)self->unknown_151 = on;
        puppet->fadeSeconds = 0.08f;
        boss_Puppet_play((PuppetModel *)puppet, "Janet12");
        boss_Attachment_startAfter(&self->woodNoise, 1.8f);
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitsMotion = true;
        goto anyMotion;
    }
    case 5:
        drawAttack(self);
        break;
    }
}

/* Hit while he lay on the floor: he gets up at once. */
extern "C" void boss_Yellow_stateDownDamage(boss_Yellow *self)
{
    s32 step = self->activeStep();
    boss_HitReaction *reaction = &self->reaction;
    switch (step) {
    case -1:
        break;
    case 0: {
        /* matching device: the 1 is made before the address is moved */
        s32 on = 1;
        asm("" : : "r"(on));
        boss_HitReaction_setFlinches(reaction, on);
        boss_HitReaction_setAddsUp(reaction, 1);
        boss_Puppet_play(self->model, "Janet11");
        s128 zeroPair = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 onePair = m2c_ee_ppacw_bits(0.0f, 1.0f);
        s128 front = m2c_ee_ppacw(zeroPair, onePair);
        s128 zero = m2c_ee_ppacw(zeroPair, zeroPair);
        (s128 &)self->direction = front;
        (s128 &)self->origin = zero;
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitsMotion = true;
        self->awaitedMotion = "Janet12";
        boss_Attachment_startAfter(&self->woodNoise, 3.1f);
        break;
    }
    case 1:
        self->unknown_7B = step;
        drawAttack(self);
        break;
    }
}

/* Keeps a place in the middle of the arena, x from -70 to 70 and z from -40 to 40. */
static inline Vec clampPlace(Vec place, Vec &raised)
{
    Vec least = floats(vectorZwFirst(-70.0f, 0.0f, -40.0f, 0.0f));
    Vec most = floats(vectorZwFirst(70.0f, 0.0f, 40.0f, 0.0f));
    raised = __builtin_mips5900_vmax(15, place, least, place);
    return __builtin_mips5900_vmini(15, raised, most, raised);
}

/* Beaten: the picture turns white for a moment, all enemies die, and he waits with stars around his head for the net. */
extern "C" void boss_Yellow_stateDefeated(boss_Yellow *self)
{
    s32 enemies;
    UnitRows rotation, unit;
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, YELLOW_PREPARING, true);
            return;
        }
        screenFade_toWhite(0.8f);
        boss_beginFlagEvent();
        boss_holdPlayer();
        setReaction(self, true, true);
        self->cooldown = 0.2f;
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_play(self->model, "KO0");
        boss_Attachment_start(&self->beaten);
        boss_Attachment_start(&self->voiceBeaten);
        if (self->enemyManager) {
            Entity_kill(self->enemyManager);
            self->enemyManager = 0;
        }
        boss_Attachment_startAfter(&self->beatenNoise, 0.5f);
        boss_Attachment_start(&self->starsNoise);
        boss_DizzyStars_show(&self->stars, 1);
        boss_resetPlayCamera(0.2f);
        boss_setEnemiesAllowed(0);
        self->stepDelay = 1.0f;
        break;
    case 1: {
        Vec raised;
        /* matching device: the result has a register of its own, and the raised place lives until it is stored */
        register Vec place asm("vf2") = clampPlace(self->origin, raised);
        asm("sqc2 %1,%0" : "=m"(self->origin) : "j"(place), "j"(raised));
        screenFade_fromWhite(0.5f);
        boss_endFlagEvent();
        boss_releasePlayer();
        /* matching device: the kind is loaded before the address of the mask */
        register s32 kind asm("a1") = ENTITY_ENEMY;
        asm("" : : "r"(kind));
        EntityKinds_constructFromFour(&enemies, kind, 0, 0, 0);
        entities_killKinds(enemies);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 2: {
        Vec raised;
        /* matching device: as above */
        register Vec place asm("vf1") = clampPlace(self->origin, raised);
        asm("sqc2 %1,%0" : "=m"(self->origin) : "j"(place), "j"(raised));
        break;
    }
    }
    if (!screenFade_isBusy()) {
        u128 size = vectorZwFirst(40.0f, 30.0f, 40.0f, 0.0f);
        setUnitRows(unit);
        rotation = unit;
        boss_ShapeList_addBox(&self->shapes, 8, (u128)self->origin, &rotation, size, self, 0);
    }
}

/* Falls into the middle of the arena, then YELLOW_DEFEATED. Nothing begins this state. */
extern "C" void boss_Yellow_stateJanetDefeated(boss_Yellow *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        screenGhost_start(2.0f, 0.4f);
        boss_Puppet *puppet = (boss_Puppet *)self->model;
        puppet->fadeSeconds = 0.0f;
        boss_Puppet_play((PuppetModel *)puppet, "Janet8");
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 1: {
        standInTheMiddle(self);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Wall *wall = self->wall;
        self->unknown_7B = false;
        ((boss_Puppet *)self->model)->fadeSeconds = 0.08f;
        self->stepDelay = 2.0f;
        boss_bossBase_setState(wall, WALL_COME_OUT, true);
        break;
    }
    case 2:
        self->unknown_7B = true;
        boss_bossBase_setState(self, YELLOW_DEFEATED, true);
        break;
    case 3:
        drawAttack(self);
        break;
    }
}

/* The demo after the button was pushed in: the gears turn, the lantern falls on him and takes specialAttackDamage energy. */
extern "C" void boss_Yellow_stateDemo(boss_Yellow *self)
{
    switch ((u32)self->activeStep()) {
    case 0: {
        boss_DemoEvent *event = &self->demoEvent;
        screenFade_fromWhite(0.05f);
        boss_DemoEvent_reset(event);
        stageCommand_beginModelEvent(event);
        boss_holdPlayer();
        self->demoCamera = new boss_Util_MotionCamera("cam_yel_demo1_m", "cam_yel_demo1");
        boss_bossBase_setState(self->gears, GEARS_TURN, true);
        boss_Attachment_startAfter(&self->demoNoise, 2.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_switchCamera("CtrlCam", 0.0f);
        self->stepDelay = 0.05f;
        boss_Puppet_play(self->model, "Janet10");
        boss_bossBase_setState(self->lantern, LANTERN_FALLS, true);
        boss_Attachment_start(&self->demoMusic);
        self->hasBattleCamera = true;
        boss_Attachment_stop(&self->falling);
        boss_placePlayerAt(withHeight(boss_getPlayerPosition(), 0.0f), false);
        break;
    }
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.45f;
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        break;
    case 3:         /* it hits him */
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->struck);
        boss_Attachment_start(&self->voiceStruck);
        self->stepDelay = 0.2f;
        break;
    case 4:
        if (self->demoCamera->ended) {
            boss_bossBase_advance(self, BOSS_STEP);
            boss_Util_MotionCamera_remove(self->demoCamera);
            boss_DemoEvent_end(&self->demoEvent);
            boss_releasePlayer();
            f32 damage = self->specialAttackDamage;
            f32 left = self->energy.before - damage;
            if (!(self->energy.energy < left))
                self->energy.energy = left;
            boss_Puppet_play(self->model, "Janet12");
            boss_switchCamera("battle", 2.0f);
            self->awaitedMotion = 0;
            self->awaitsMotion = true;
            boss_Attachment_startAfter(&self->woodNoise, 1.7f);
        }
        break;
    case 5:
        boss_bossBase_setState(self->gears, GEARS_STAND, true);
        drawAttack(self);
        break;
    }
}

/* Hit at the palm: then the attack janet. */
extern "C" void boss_Yellow_stateWeakPointHit(boss_Yellow *self)
{
    s32 step = self->activeStep();
    boss_HitReaction *reaction = &self->reaction;
    switch (step) {
    case 0:
        boss_HitReaction_setFlinches(reaction, 0);
        boss_HitReaction_setAddsUp(reaction, 0);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_play(self->model, "Harite5");
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_Attachment_start(&self->voiceWeakPoint);
        break;
    case 1:
        boss_bossBase_setState(self, YELLOW_JANET, true);
        break;
    }
}

/* In the net: he is squashed to half his height and springs back (0.3 seconds), waits until 0.9, then turns four times while he
 * becomes thin and four times as high. After 1.3 seconds he is gone. */
extern "C" void boss_Yellow_stateCaught(boss_Yellow *self)
{
    f32 seconds = boss_bossBase_getTime(self, BOSS_STATE);
    if (seconds < 0.3f) {
        f32 strength;
        f32 angle = fastSin(seconds * 5.235987f) * 6.2831855f;
        strength = 0.25f;
        f32 width = 1.25f - fastCos(angle) * strength;
        f32 height = fastCos(angle) * strength + 0.75f;
        bits(self->scale) = vector(width, height, width, 1.0f);
    } else if (seconds < 0.9f) {
        bits(self->scale) = vectorOf(1.0f);
    } else if (seconds < 1.3f) {
        Puppet_setContext(self->model, 11);
        f32 angle = (seconds - 0.9f) * 3.9269905f;
        f32 side = fastCos(angle);
        f32 width = side * side * 0.5f;
        f32 up = fastCos(angle);
        f32 height = 4.0f - up * up * 3.0f;
        bits(self->scale) = vector(width, height, width, 1.0f);
        Puppet_setAngle(self->model, (1.0f - fastCos(angle)) * 25.132742f);
        bits(self->direction) = ((boss_Puppet *)self->model)->direction;
    } else {
        Puppet_show(self->model, false);
        boss_bossBase_releaseModels(self);
        if (self->ball) {
            delete self->ball;
            self->ball = 0;
        } else {
            self->ball = 0;
        }
        boss_Attachment_stop(&self->starsNoise);
        boss_Lamp_remove(&self->lamp);
        boss_DizzyStars_show(&self->stars, 0);
        Entity_kill(self);
        /* matching device: keeps the last call from becoming a jump */
        asm("");
    }
}

/* ---- Directions and places ---- */

/* matching device: the length and the direction of one difference share registers of the vector unit */
static inline Vec directionFrom(Vec v, Vec squareSum)
{
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, squareSum, 1)), v);
}

/* matching device: lowFloat for a vector of the vector unit */
static inline f32 firstOf(Vec v)
{
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"((s128)v));
    return value;
}

/* The level direction to the player, length 1; (0, 0, 1) if he stands nearer than 0.1. */
extern "C" u128 boss_Yellow_getDirectionToPlayer(boss_Yellow *self)
{
    Point from, player;
    from = placeOf(self);
    player.q = boss_getPlayerPosition();
    from[1] = 0.0f;
    Lane height = player[1];
    u128 level = simd_Vector_with(player.q, height.axis, 0.0f);
    Vec to = (Vec)level;
    /* matching device: the registers of these four and the order of the store and the subtraction */
    register Vec base asm("vf1") = floats(from.q);
    asm("sq %1,%0" : "=m"(player.q) : "r"(level), "j"(base));
    register Vec way asm("vf3");
    asm("vsub.xyzw %0,%1,%2" : "=&j"(way) : "j"(to), "j"(base), "m"(player.q));
    register Vec sum asm("vf2") = square(way);
    asm("" : "+j"(sum), "+j"(way));
    Vec result;
    if (__builtin_sqrtf(firstOf(sum)) < 0.1f) {
        result = floats(vector(0.0f, 0.0f, 1.0f, 0.0f));
    } else {
        Vec flat = floats(withHeight(asBits(directionFrom(way, sum)), 0.0f));
        result = directionFrom(flat, square(flat));
    }
    return (u128)result;
}

/* drawAttack as a function, for the state YELLOW_CHOOSE. */
extern "C" void boss_Yellow_chooseNextState(boss_Yellow *self)
{
    drawAttack(self);
}

static inline u128 addTo(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)b); }
static inline u128 multiplied(u128 v, f32 factor) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, factor, (Vec)v); }
static inline u128 subtractPoint(u128 a, const LoosePoint &b)
{
    u128 value = b.q;
    return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)value, (Vec)value);
}

static inline f32 greater(f32 a, f32 b)
{
    f32 result;
    /* matching device: one instruction, after the references are on the stack */
    asm("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}
static inline f32 smaller(f32 a, f32 b)
{
    f32 result;
    /* matching device: as above */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

static inline u128 directionOfWay(u128 bitsOfWay)
{
    Vec way = (Vec)bitsOfWay;
    Vec sum = __builtin_mips5900_vmul(15, way, way, way);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    sum = __builtin_mips5900_vmulf(15, way, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, sum, 1)), sum);
    return (u128)sum;
}

/*
 * Works out a blow. The player went from harite.seen to where he is now; the blow aims as far ahead of him again, less if he is
 * nearer than 80 units, and behind him below 20. It lasts until the boss comes 10 units near to a side of the arena.
 */
extern "C" void boss_Yellow_aimHarite(boss_Yellow *self)
{
    LoosePoint target = {boss_getPlayerPosition()};
    target[1] = 0.0f;
    u128 way = subtractPoint(target.q, loosePointOf(self->harite.seen));
    f32 distance = boss_getDistanceToPlayer(bits(self->origin));
    f32 part = distance < 80.0f ? (distance - 20.0f) * 0.016666666f : 1.0f;
    LoosePoint end = {addTo(target.q, multiplied(way, part))};
    end[0] = greater(-105.0f, end[0]);
    end[0] = smaller(105.0f, end[0]);
    end[2] = greater(-55.0f, end[2]);
    end[2] = smaller(65.0f, end[2]);

    u128 direction = directionOfWay(subtractPoint(end.q, loosePointOf(self->origin)));
    loosePointOf(self->harite.target) = target;
    loosePointOf(self->harite.end) = end;
    bits(self->direction) = direction;
    bits(self->harite.velocity) = multiplied(direction, self->hariteSpeed);

    f32 seconds;
    f32 least = 2000.0f;
    if (loosePointOf(self->harite.velocity)[0] < -0.1f) {
        seconds = (-115.0f - loosePointOf(self->origin)[0] + 10.0f) / loosePointOf(self->harite.velocity)[0];
        least = seconds <? least;
    } else if (loosePointOf(self->harite.velocity)[0] > 0.1f) {
        seconds = (115.0f - loosePointOf(self->origin)[0] - 10.0f) / loosePointOf(self->harite.velocity)[0];
        least = seconds <? least;
    }
    if (loosePointOf(self->harite.velocity)[2] < -0.1f) {
        seconds = (-65.0f - loosePointOf(self->origin)[2] + 10.0f) / loosePointOf(self->harite.velocity)[2];
        least = seconds <? least;
    } else if (loosePointOf(self->harite.velocity)[2] > 0.1f) {
        seconds = (75.0f - loosePointOf(self->origin)[2] - 10.0f) / loosePointOf(self->harite.velocity)[2];
        least = seconds <? least;
    }
    self->harite.time = least;
}

/* For each of the eight cells of the arena, four cells to jump to; all are at least two columns away. */
struct JumpTargets {
    s32 cell[8][4];
};
extern "C" const JumpTargets boss_Yellow_jumpTargets;

/* matching device: the number stays in a general register from the vector to its use */
static inline f32 laneInPlace(const Lane &lane)
{
    u128 shifted;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane.axis * 4), "r"(lane.point->q));
    f32 value;
    asm("sll %0,%0,0" : "=r"(value) : "0"(shifted));
    return value;
}

/* matching device: the bits of a number in a general register */
static inline s32 bitsOf(f32 value)
{
    s32 word;
    asm("" : "=r"(word) : "0"(value));
    return word;
}
static inline VuWords pairWithBits(s32 low, f32 high)
{
    VuWords pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

/* The arena has four cells along x (57.5 units) and two along z (70 units). Returns the
 * middle of a cell at least two columns away from his own. */
extern "C" u128 boss_Yellow_pickJumpTarget(boss_Yellow *self)
{
    f32 left = -115.0f, back = -65.0f;
    f32 width = 57.5f, depth = 70.0f;
    f32 placeX = laneInPlace(placeOf(self)[0]), placeZ = laneInPlace(placeOf(self)[2]);
    s32 column = (s32)((placeX - left) / width);
    s32 row = (s32)((placeZ - back) / depth);
    s32 cell = column + row * 4;
    s32 first = 0;
    cell = first < cell ? cell : first;
    cell = cell < 8 ? cell : 7;

    JumpTargets targets = boss_Yellow_jumpTargets;
    s32 target = targets.cell[cell][Random_int(gameRandom, 0, 4)];
    column = target % 4;
    row = target / 4;

    f32 x = column;
    f32 z = row;
    z = z * depth + -65.0f;
    x = x * width + -115.0f;
    z += 35.0f;
    x += 28.75f;

    s32 word = bitsOf(x);
    /* matching device: the variable is used again for the bits of z, which gives its register */
    column = bitsOf(z);
    VuWords xy = pairWithBits(word, 0.0f);
    VuWords zw = pairWithBits(column, 0.0f);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Whether he is at least 10 units away from all sides. Only then a push after a hit moves him. */
extern "C" bool boss_Yellow_isInArena(boss_Yellow *self)
{
    f32 x = placeOf(self)[0];
    f32 z = placeOf(self)[2];
    return !(x < -105.0f || x > 105.0f || z < -55.0f || z > 65.0f);
}

/* ---- The button ---- */

const char *boss_Gimmic::getStateName(s32 state)
{
    return state < 4 ? boss_Gimmic_stateNames[state] : 0;
}

void boss_Gimmic::onKill()
{
    boss_bossBase_releaseModels(this);
    boss_bossBase_removeScenery(this, grid);
    boss_bossBase_removeScenery(this, button);
    button = 0;
    grid = 0;
}

/* matching device: writes a number of a vector through a reference that is on the stack already */
static inline void setLane(const Lane &lane, f32 value)
{
    lane.point->q = simd_Vector_with(lane.point->q, lane.axis, value);
}

/* The block is at its end: the lantern falls. If the boss lies on the floor, that is the demo; else it falls for nothing. */
static inline void dropLantern(boss_Yellow *boss)
{
    if (boss) {
        if (boss->bossState != YELLOW_JANET_DAMAGE)
            boss_bossBase_setState(boss->lantern, LANTERN_FALLS, true);
        else {
            /* the motion is begun twice in the original too */
            bits(boss->direction) = simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f);
            bits(boss->origin) = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
            boss_Puppet_play(boss->model, "Janet9");
            boss_Puppet_play(boss->model, "Janet9");
            boss_bossBase_setState(boss, YELLOW_DEMO, true);
        }
    }
}

/* The player pushes the block: it stays 25 units before him along x. */
void boss_Gimmic::onTouch(Entity *other, s32, s32, u128)
{
    if (isAlive(this) && isPlayer(other)) {
        const Lane &place = placeOf(this)[0];
#ifdef VERSION_SCPS_15096
        s32 one = 1;
        touched = true;
        /* matching device: the result is set before the comparison and narrowed at the branch */
        s32 isOut = one;
        if (!(place < inX))
            isOut = 0;
        if ((u8)isOut) {
            Point player;
            player.q = boss_getPlayerPosition();
            const Lane &from = player[0];
            f32 x = from + 25.0f;
            setLane(placeOf(this)[0], x);
        }
        const Lane &now = placeOf(this)[0];
        s32 isIn = inX < now;
        if ((u8)isIn) {
            setLane(placeOf(this)[0], inX);
            boss_bossBase_setState(this, GIMMIC_STOP, true);
            dropLantern(boss);
        }
#else
        touched = true;
        /* matching device: the result is narrowed at the branch */
        s32 isOut = place < inX;
        if ((u8)isOut) {
            Point player;
            player.q = boss_getPlayerPosition();
            const Lane &from = player[0];
            f32 x = from + 25.0f;
            const Lane &before = placeOf(this)[0];
            step = x - before;
            setLane(placeOf(this)[0], x);
        }
#endif
    }
}

static inline WorldMatrix operator*(const WorldMatrix &a, const UnitRows &b) { return multiplyMatrices(a, b); }

/* Places the button buttonDepth units along z of the block, and enters the box in which the player touches the block: 5 by 70 by
 * 15 units, 20 units before it. */
void boss_Gimmic::doPreDraw()
{
    WorldMatrix matrix = getWorldMatrix();
    matrix = matrix * rowsAt(vector(0.0f, 0.0f, buttonDepth, 0.0f));
    Model_setMatrix(button, &matrix);
    u128 size = vector(5.0f, 70.0f, 15.0f, 0.0f);
    UnitRows unit = unitRows();
    Vec side = floats(vector(20.0f, 0.0f, 0.0f, 0.0f));
    Vec place = floats(bits(origin));
    place = __builtin_mips5900_vsub(15, place, side, place);
    collision_addBox(1, (u128)place, &unit, size, this, 0);
}

void boss_Gimmic::doUpdate()
{
#ifdef VERSION_SCPS_15096
    PlainLane current, dest, from, low;
#endif
    switch (bossState) {
    case GIMMIC_PREPARING:
        break;
    case GIMMIC_PUSHABLE:
#ifdef VERSION_SCPS_15096
        {
            /* moves out again by half a unit each frame */
            u128 *place = &bits(origin);
            current.vector = place;
            current.axis = 0;
            s32 isIn = outX < simd_Vector_get(*current.vector, current.axis);
            if ((u8)isIn) {
                simd_VectorElement_construct(&dest, place, 0);
                simd_VectorElement_construct(&from, place, 0);
                f32 x = simd_Vector_get(*from.vector, from.axis) - 0.5f;
                u128 *out = dest.vector;
                *out = simd_Vector_with(*out, dest.axis, x);
            } else {
                simd_VectorElement_construct(&low, place, 0);
                u128 *out = low.vector;
                f32 x = outX;
                u128 value = *out;
                s32 axis = low.axis;
                *out = simd_Vector_with(value, axis, x);
            }
        }
#else
        boss_Gimmic_statePushable(this);
#endif
        break;
    case GIMMIC_RETURN:
        boss_Gimmic_stateReturn(this);
        break;
    case GIMMIC_STOP:
        boss_Gimmic_stateStop(this);
        break;
    }
    bool now = touched;
    wasTouched = now;
    touched = false;
}

#ifndef VERSION_SCPS_15096
/* Up to x = -15 the block comes back by half a unit each frame. Beyond it the block goes on by itself, at the speed of the last
 * push. */
extern "C" void boss_Gimmic_statePushable(boss_Gimmic *self)
{
    if (loosePointOf(self->origin)[0] > -15.0f) {
        loosePointOf(self->origin)[0] = self->step + loosePointOf(self->origin)[0];
        if (loosePointOf(self->origin)[0] > self->inX) {
            loosePointOf(self->origin)[0] = self->inX;
            boss_bossBase_setState(self, GIMMIC_STOP, true);
            dropLantern(self->boss);
        }
    } else if (loosePointOf(self->origin)[0] > self->outX)
        loosePointOf(self->origin)[0] = loosePointOf(self->origin)[0] - 0.5f;
    else
        loosePointOf(self->origin)[0] = self->outX;
}
#endif

/* Comes back by half a unit each frame; the button comes out again. */
extern "C" void boss_Gimmic_stateReturn(boss_Gimmic *self)
{
    if (placeOf(self)[0] > self->outX)
        placeOf(self)[0] = placeOf(self)[0] - 0.5f;
    else {
        placeOf(self)[0] = self->outX;
        boss_bossBase_setState(self, GIMMIC_PUSHABLE, true);
    }
    if (self->buttonDepth < 0.0f)
        self->buttonDepth += 0.1f;
}

/* At its end: the button sinks in for a second, then the block rests for six seconds. */
extern "C" void boss_Gimmic_stateStop(boss_Gimmic *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        self->buttonDepth -= 0.1f;
        if (boss_bossBase_getTime(self, BOSS_STEP) > 1.0f)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 6.0f;
        break;
    case 3:
        boss_bossBase_setState(self, GIMMIC_RETURN, true);
        break;
    }
}

/* ---- The gears ---- */

const char *boss_Giar::getStateName(s32 state)
{
    return state < 1 ? boss_Giar_stateNames[state] : 0;
}

void boss_Giar::doUpdate()
{
    switch (bossState) {
    case GEARS_PREPARING:
        break;
    case GEARS_STAND:
        return;
    case GEARS_TURN:
        boss_Giar_stateTurn(this);
        break;
    }
}

/* matching device: a translation with three rows as words, whose first row lives until after the second one was stored */
struct GearTranslation {
    VuWords x, y, z;
    Vec w;
    GearTranslation() { Matrix_construct(this); }
    GearTranslation(const GearTranslation &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline GearTranslation gearTranslation(Vec place)
{
    GearTranslation m;
    Vec w;
    w = __builtin_mips5900_vmove(7, place, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.y = (VuWords)y;
    asm("" : "+r"(x) : );   /* matching device, see above */
    m.x = x;
    m.z = z;
    return GearTranslation(m);
}

static inline WorldMatrix operator*(const GearTranslation &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }

void boss_Giar::doPreDraw()
{
    for (s32 i = 0; i < 4; i++) {
        WorldMatrix matrix = gearTranslation(place[i].v) * rotationZ(angle[i]);
        Model_setMatrix(gear[i], &matrix);
    }
}

/* The gears turn from angle 0 on. */
extern "C" void boss_Giar_stateTurn(boss_Giar *self)
{
    s32 i;
    if (boss_bossBase_getTime(self, BOSS_STEP) == 0.0f) {
        self->angle[3] = 0.0f;
        self->angle[2] = 0.0f;
        self->angle[1] = 0.0f;
        self->angle[0] = 0.0f;
    }
    for (i = 0; i < 4; i++)
        self->angle[i] = self->angle[i] + self->speed[i] * self->frameTime;
}

/* ---- The shuriken ---- */

/* RopeEntitySettings once more. matching device: with these types of the names and vectors the stores keep their order */
struct RopeName {
    s128 lo, hi;
    RopeName() {}
    RopeName(const RopeName &n) { lo = n.lo; hi = n.hi; }
    RopeName &operator=(const RopeName &n) { lo = n.lo; hi = n.hi; return *this; }
};
struct RopeDefaults {
    RopeName f000, name, start, end, model;
    f32 velocityFriction, springConstant;
    u8 runtime;
    s128 startPoint, endPoint;
    f32 throwingTime;
    RopeName target;
    u8 kickAtOnce;
    f32 f104, f108, centerDown, roll;
    u8 idle, forceDraw;
    u8 unknown_116, unknown_117; /* script_new_ent_Rope does not set these two */
};
static inline s128 ropePoint(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline void clearRopeName(RopeName &n) { n.lo = 0; n.hi = 0; }
static inline RopeName noRopeName() { RopeName n; clearRopeName(n); return n; }
/* Fills in the settings of a rope with their first values. */
extern "C" void RopeEntitySettings_construct(RopeEntitySettings *settings)
{
    RopeDefaults *self = (RopeDefaults *)settings;
    clearRopeName(self->f000);
    self->end = noRopeName();
    clearRopeName(self->start);
    clearRopeName(self->name);
    clearRopeName(self->target);
    clearRopeName(self->model);
    self->velocityFriction = 0.97f;
    self->springConstant = 100.0f;
    self->runtime = 0;
    self->startPoint = ropePoint(0.0f, 0.0f, 0.0f, 1.0f);
    self->endPoint = ropePoint(400.0f, 0.0f, 0.0f, 1.0f);
    self->throwingTime = 0.5f;
    self->kickAtOnce = 0;
    self->f104 = 3.0f;
    self->f108 = 4.0f;
    self->centerDown = 15.0f;
    self->roll = 0.0f;
    self->idle = 0;
    self->forceDraw = 0;
    self->unknown_116 = 1;
    self->unknown_117 = 0;
}

/*
 * Made by boss_Yellow_stateJanet at his chest. The shuriken flies along a curve to a place within 20 units of the target, on
 * the floor of the arena. The curve rises in its middle; bend moves the middle along z. Both grow with the distance of the middle
 * from the centre of the arena. Two of the seven pull a rope behind them.
 */
inline boss_JanetWeapon::boss_JanetWeapon(u128 start_, u128 target, Entity *source_, bool hasRope, f32 bend)
    : boss_bossBase(asName(Octaword_fromText("JanetWeapon")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), source(source_), landing(false), landingSound(false)
{
    /* matching device: the address of the effect has a register of its own up to the end */
    register boss_Effect *effect asm("s4") = &landing;
    boss_Effect_construct(effect);
    boss_Sound_construct(&landingSound);
    f32 leastX = -115.0f, mostX = 115.0f, leastZ = -65.0f, mostZ = 75.0f;
    const char *file = "b_YellowParam.exdb";
    s32 kind = Exdbb_YellowParam_getTypeName();
    s32 table = configPool_findTable(file, kind);
    boss_YellowParam *param = Exdbb_YellowParam_getRow(table, boss_isRematch());
    jwSpeed = param->jwSpeed;
    jwRot = param->jwRot;
    jwColRadius = param->jwColRadius;
    jwScale = param->jwScale;
    firstPlace = start_;
    place = start_;
    serial = nextSerial();
    unknown_290 = 0;
    flightSpeed = jwSpeed;
    turnSpeed = jwRot;
    angle = 0.0f;

    struct {
        PlainLane lanes[9];
        RopeEntitySettings settings;
        u128 point;
    } work;
    u128 &point = work.point;
    point = target;
    Vec aside = floats(randomDirectionInSpace());
    aside = __builtin_mips5900_vmulf(15, aside, 20.0f, aside);
    point = (u128)__builtin_mips5900_vadd(15, floats(target), aside, aside);

    /* into the arena and onto its floor */
    simd_VectorElement_construct(&work.lanes[0], &point, 0);
    simd_VectorElement_construct(&work.lanes[1], &point, 0);
    writeLaneAfter(work.lanes[0], leastX >? readLane(work.lanes[1]));
    simd_VectorElement_construct(&work.lanes[2], &point, 0);
    simd_VectorElement_construct(&work.lanes[3], &point, 0);
    writeLaneAfter(work.lanes[2], mostX <? readLane(work.lanes[3]));
    simd_VectorElement_construct(&work.lanes[4], &point, 2);
    simd_VectorElement_construct(&work.lanes[5], &point, 2);
    writeLaneAfter(work.lanes[4], leastZ >? readLane(work.lanes[5]));
    simd_VectorElement_construct(&work.lanes[6], &point, 2);
    simd_VectorElement_construct(&work.lanes[7], &point, 2);
    f32 z = mostZ <? readLane(work.lanes[7]);
    u128 *vector_ = work.lanes[6].vector;
    /* matching device: the pointer is loaded before the number moves to f12, and the vector in the delay slot of the call */
    register f32 value asm("$f12") = z;
    asm("" : "+f"(value) : "r"(vector_) : "memory");
    s32 axis = work.lanes[6].axis;
    asm("" : "+r"(axis) : : "memory");
    u128 old = *vector_;
    *vector_ = simd_Vector_with(old, axis, value);
    simd_VectorElement_construct(&work.lanes[8], &point, 1);
    s32 heightAxis = work.lanes[8].axis;
    u128 *heightVector = work.lanes[8].vector;
    *heightVector = simd_Vector_with(*heightVector, heightAxis, 0.0f);

    Vec last = (Vec)point;
    Vec sum = __builtin_mips5900_vadd(15, last, floats(start_), last);
    Vec half = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
    start = start_;
    (Vec &)end = last;
    (Vec &)middle = half;
    f32 distance = length(half);
    Vec rise = floats(vector(0.0f, distance * 0.5f, distance * bend * 0.33333331f, 0.0f));
    half = __builtin_mips5900_vadd(15, half, rise, half);
    (Vec &)middle = half;
    Curve_setThreePoints(&curve, start_, (u128)half, (u128)last, 0);
    scenery = boss_bossBase_createScenery(this, "default", "obj_yel_shuriken");

    RopeEntitySettings &settings = work.settings;
    RopeEntitySettings_construct(&settings);
    bits(settings.startPoint) = start_;
    *(bool *)((u8 *)&settings + 0x116) = false;
    rope = 0;
    settings.velocityFriction = 0.96f;
    Vec lift = floats(vector(0.0f, 20.0f, 0.0f, 0.0f));
    bits(settings.endPoint) = (u128)__builtin_mips5900_vadd(15, (Vec &)end, lift, lift);
    settings.throwingTime = 1.2f;
    settings.f104 = 0.7f;
    /* matching device: one register for both flags, set after the number before them was stored */
    register bool on asm("t7");
    asm("li %0,1\n\tsb %0,%1" : "=r"(on), "=m"(*(bool *)((u8 *)&settings + 0x117)) : "m"(settings.f104) : "memory");
    settings.runtime = on;
    settings.f108 = 1.0f;
    settings.centerDown = 6.6f;
    if (hasRope == 1) {
        /* matching device: keeps the register of the flag up to here */
        asm("" : : "r"(on));
        rope = RopeEntity_create(&settings);
    }
    /* matching device: and the register of the effect */
    asm("" : : "r"(effect));
    boss_Effect_init(effect, this, "fx_bs3_shuri_m", 1, 1);
    boss_Sound_init(&landingSound, this, "BOS8504", 0);
}

static const ShortName vectorMapPart = {"iVectorMap"};
static const LongName ropeEnd = {"end"};
static const ShortName messagePipePart = {"MessagePipe"};

/* Flies on, and at the end of the curve lands with an effect. Its rope ends 8 units above its place. When the attack is over it
 * disappears, and the rope with it. */
void boss_JanetWeapon::doUpdate()
{
    /* matching device: the address of the place and both names are made at the beginning */
    boss_Curve *way = &curve;
    u128 *here = &place;
    Octaword names[2];
    Curve_move(way, flightSpeed * frameTime);
    u32 isKnown = curve.flags & 1;
    /* matching device: limits the order of the instructions here */
    asm("" : "+r"(isKnown));
    u128 now;
    if ((u8)isKnown)
        now = curve.point;
    else
        now = Curve_calculatePoint(way);
    s32 hasArrived = 1;
    *here = now;
    angle += turnSpeed * frameTime;
    if (!(curve.t >= 1.0f))
        hasArrived = 0;
    if ((hasArrived & 0xFF) && flightSpeed != 0.0f) {
        flightSpeed = 0.0f;
        turnSpeed = 0.0f;
        boss_Attachment_start(&landingSound);
        boss_Attachment_start(&landing);
    }
    if (rope) {
        VectorMap *points = (VectorMap *)rope->query(vectorMapPart);
        if (points) {
            /* matching device: the register of the first pair, and the second half of the name is stored first */
            register s128 zeroPair asm("t5") = m2c_ee_ppacw_bits(0, 0);
            s128 heightPair = m2c_ee_ppacw_bits(8.0f, 0);
            const Octaword &endName = ropeEnd;
            u128 hi = endName.hi;
            u128 lo = endName.lo;
            asm("sq %1,%0" : "=m"(names[0].lo) : "r"(lo));
            names[0].hi = hi;
            s128 up = m2c_ee_ppacw_bits(zeroPair, heightPair);
            VectorMap_set(points, &names[0], asBits(add(floats(end), (Vec)up)));
        }
    }
    if (boss_JanetWeapon_isCalledOff == 1) {
        if (rope) {
            void *pipe = rope->query(messagePipePart);
            if (pipe) {
                Octaword_write(&names[1], "deactive");
                MessagePipe_send(pipe, &names[1]);
            }
        }
        boss_bossBase_releaseModels(this);
        Entity_kill(this);
    }
}

void boss_JanetWeapon::doPreDraw()
{
    u128 now = place;
    bits(position) = now;
    shadow_addBelow(now, 0, 10.0f, 20.0f);
}

/* Hits with a power of 20 what is within jwColRadius units, but not the boss. */
void boss_JanetWeapon::interact()
{
    ShapeHits found;
    u128 center = place;
    /* matching device: the radius is loaded into the register of the argument after the place */
    register f32 radius asm("$f12") = jwColRadius;
    FoundObjects_constructInSphere(&found, center, radius, source, 4);
    if (found.any) {
        for (s32 i = 0; i < found.count; i++) {
            ShapeHit *first = found.hits;
            /* matching device: the offset is made before the address of the list is added */
            ShapeHit *each = (ShapeHit *)(i * sizeof(ShapeHit) + (u32)first);
            Entity *target = each->object;
            s32 shape = each->shape;
            /* matching device: the shape is read before the hit is written */
            asm("" : "+r"(shape));
            BossHit hit;
            hit.power = 20.0f;
            hit.position = bits(target->position);
            hit.kind = 0;
            hit.direction = vectorZwFirst(1.0f, 0.0f, 0.0f, 0.0f);
            hit.serial = serial;
            target->onHit(this, shape, (const Hit *)&hit);
        }
    }
}

struct PlainRows {
    Vec x, y, z, w;
};

/* matching device: a scale whose rows are made in another matrix first */
struct WeaponScale {
    Vec row[4];
    WeaponScale() {}
    WeaponScale &set(Vec v)
    {
        Vec z = __builtin_mips5900_vsub(11, v, v, v);
        Vec x = __builtin_mips5900_vsub(14, v, v, v);
        v = __builtin_mips5900_vsub(13, v, v, v);
        row[1] = v;
        row[0] = x;
        row[2] = z;
        row[3] = vuUnitW;
        return *this;
    }
};

static inline PlainRows weaponScale(f32 factor)
{
    WeaponScale work;
    PlainRows result;
    Matrix_construct(&work);
    u128 v = simd_Vector_make(factor, factor, factor, 0.0f);
    result.w = vuUnitW;
    work.set((Vec)v);
    result.x = work.row[0];
    result.y = work.row[1];
    result.z = work.row[2];
    return result;
}

/* The direction of the curve at its present place. */
static inline u128 tangentOf(boss_JanetWeapon *self)
{
    boss_Curve *curve = &self->curve;
    if (self->curve.flags & 2)
        return self->curve.tangent;
    return Curve_calculateTangent(curve);
}

/* matching device: a translation with three rows as words */
struct WordTranslation {
    VuWords x, y, z;
    Vec w;
    WordTranslation() {}
    WordTranslation(const WordTranslation &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline WordTranslation wordTranslation(u128 place)
{
    WordTranslation m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, floats(place), w);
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
    return WordTranslation(m);
}

static inline WorldMatrix operator*(const WordTranslation &a, const PlainRows &b) { return multiplyMatrices(a, b); }

extern "C" WorldMatrix lookAlong(u128 direction) asm("boss_makeLookMatrix");
/* It flies upright along the curve and turns around its own axis. */
WorldMatrix boss_JanetWeapon::getWorldMatrix()
{
    return wordTranslation(place) * weaponScale(jwScale) * lookAlong(simd_normalize(tangentOf(this))) *
           rotationX(1.5707964f) * rotationZ(angle);
}

/* ---- Inline functions of the ropes and of the help for the buttons, whose copies stand here ---- */

/* matching device: as equal, from the low half of the packed mask */
static inline s32 equalName(u128 a, u128 b)
{
    typedef short VuHalves __attribute__((vector_size(16)));
    VuWords mask = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    VuHalves packed = __builtin_mips5900_ppach((VuHalves)(__int128_t)0, (VuHalves)mask);
    __int128_t full = (__int128_t)packed;
    u64 low = full;
    s32 same;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(low));
    return same;
}

/* Sets the vector with a name; a new name takes the first entry without one. */
extern "C" void VectorMap_set(VectorMap *self, const Octaword *source, u128 value)
{
    Octaword name;
    /* matching device: both halves go through one register, the first one is stored before the second one is loaded */
    u128 part;
    asm("lq %0,%1" : "=r"(part) : "m"(source->lo));
    name.lo = part;
    asm("lq %0,%1" : "=r"(part) : "m"(source->hi), "m"(name.lo));
    name.hi = part;
    /* matching device: registers of the address of the name, of the number of the entry and of the result */
    register Octaword *key asm("a1") = &name;
    for (register s32 i asm("t4") = 0; i < self->count; ++i) {
        VectorMap::Entry *entry = &self->entry[i];
        s32 isFound = equalName(key->lo, entry->name.lo) && equalName(key->hi, entry->name.hi);
        register u32 low asm("t7") = isFound & 0xFF;
        if (low) {
            entry->value = value;
            return;
        }
    }
    for (register s32 i asm("t4") = 0; i < self->count; ++i) {
        VectorMap::Entry *entry = &self->entry[i];
        s32 isFree = equalName(entry->name.lo, 0) && equalName(entry->name.hi, 0);
        if (isFree & 0xFF) {
            entry->name.lo = key->lo;
            entry->value = value;
            entry->name.hi = key->hi;
            return;
        }
    }
    VectorMap_onFull(self);
}

/* Called when no entry is free. The debug version probably printed the names here. */
extern "C" void VectorMap_onFull(VectorMap *self)
{
    s32 i = 0;
    s32 count = self->count;
    if (count > 0) {
        do {
            i++;
        } while (i < count);
    }
}

/*
 * The one object that shows the help for the buttons: makes it at the first call; release deletes it. It belongs to the film mode
 * (ButtonHelp_construct is its constructor), not to the boss; the copy of this inline function stands behind his.
 */
extern "C" void *buttonHelp_getInstance(bool release)
{
    void *help = buttonHelp_instance;
    if (help && release) {
        ButtonHelp_destruct(help);
        _ZdlPv(help);
        buttonHelp_instance = 0;
    } else if (buttonHelp_instance == 0) {
        help = operator new(0x3C);
        ButtonHelp_construct(help);
        buttonHelp_instance = help;
    }
    return buttonHelp_instance;
}
