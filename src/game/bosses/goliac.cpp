/*
 * Goliac, the large robot with Specter in its head (stage sp1_b): the head, the body with its arms, the two keys on the head, the
 * two cannons in the floor, and the flying turtle with the demos before and after its end. The header says what the classes are;
 * docs/game/bosses.md describes the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/goliac.h"
#include "game/bosses/goliac_local.h"

extern "C" {
extern boss_MotionEntry boss_GoliacHead_motions[12], boss_Cannon_motions[5], boss_Weak_motions[2], boss_FTDEMO_motions[2];
extern boss_MotionEntry boss_GoliacHead_specterMotions[2], boss_GoliacHead_chairMotions[2];
extern const char *boss_Goliac_effectNames[17];
extern const char *boss_GoliacHead_leftKeyNode, *boss_GoliacHead_rightKeyNode;
extern const char *const boss_GoliacHead_eyePalettes[4], *const boss_Goliac_lightPalettes[4];
extern const char *const boss_Weak_palettes[2], *const boss_Cannon_lightPalettes[4];
extern const char *const boss_GoliacHead_stateNames[7], *const boss_Goliac_stateNames[1], *const boss_Weak_stateNames[3];
extern const char *const boss_Cannon_stateNames[2], *const boss_FTDEMO_stateNames[3];
extern const char *boss_GoliacHead_demoCameras[3], *boss_FTDEMO_demoCameras[3];

s32 Exdbb_GoliacParam_getTypeName();                    /* the type of b_GoliacParam.exdb */
boss_GoliacParam *Exdbb_GoliacParam_getRow(s32 table, s32 row);
s32 Exdbboss_float_tbl_getTypeName();                    /* the type of b_DamageReactTbl.exdb */
void boss_createCamerasGoliac();                   /* makes the cameras of this stage */

/* the render of a view */
void SceneCamera_setSize(I3dRender *self, s32 width, s32 height); /* the size of the picture */
void SceneCamera_lookAt(I3dRender *self, u128 from, u128 to, u128 up, f32 roll); /* where the eye is, what it looks at */
void SceneCamera_setAngle(I3dRender *self, f32 degrees); /* the angle of the view */
void SceneCamera_update(I3dRender *self);    /* works out its matrices */
}

/* ---- Manager and motions ------------------------------------------------------------------------------------------------ */

boss_ManagerGoliac *boss_ManagerGoliac_create(const Octaword &name)
{
    boss_ManagerGoliac *self = new boss_ManagerGoliac(name);
    new boss_GoliacHead;
    self->boss = new boss_Goliac;
    boss_createCamerasGoliac();
    boss_switchCamera("LaneCamera1", 0.0f);
    boss_debugMenu_setEffects(boss_Goliac_effectNames, 17);
    return self;
}

/* Fills the tables of motions at the start of the program. In the original the compiler makes this from the tables. */
extern "C" void boss_Goliac_staticInit(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        boss_MotionEntry *head = boss_GoliacHead_motions;
        boss_MotionEntry *cannon = boss_Cannon_motions;
        boss_MotionEntry *key = boss_Weak_motions;
        boss_MotionEntry *turtle = boss_FTDEMO_motions;
        boss_MotionEntry *specter = boss_GoliacHead_specterMotions;
        boss_MotionEntry *chair = boss_GoliacHead_chairMotions;

        SET_MOTION(head[0], "Taiki", "bos_goa_head_std_o", false);
        SET_MOTION_THEN(head[1], "Damage1", "bos_goa_head_dmg1_o", "Stop");
        SET_MOTION_THEN(head[2], "Damage2", "bos_goa_head_dmg2_o", "Stop");
        SET_MOTION_THEN(head[3], "Damage3", "bos_goa_head_dmg3_o", "Stop");
        SET_MOTION(head[4], "Stop", "bos_goa_head_teisi_o", false);
        SET_MOTION_THEN(head[5], "Open", "bos_goa_head_open1_o", "Open1");
        SET_MOTION(head[6], "Open1", "bos_goa_head_open2_o", false);
        SET_MOTION(head[7], "Close", "bos_goa_head_open3_o", false);
        SET_MOTION_THEN(head[8], "OpenDamage", "bos_goa_head_opendmg_o", "Close");
        SET_MOTION_THEN(head[9], "Demo", "dem_sp1b_goa_head_o", "Open1");
        SET_MOTION(head[10], "Eject", "dem_sp1a_gori2_m", false);
        SET_MOTION_THEN(head[11], "Reboot", "bos_goa_head_fukki_o", "Taiki");

        SET_MOTION(cannon[0], "WaitD", "bos_ga2_houdai_std1_o", false);
        SET_MOTION_THEN(cannon[1], "Open", "bos_ga2_houdai_open_o", "WaitU");
        SET_MOTION(cannon[2], "WaitU", "bos_ga2_houdai_std2_o", false);
        SET_MOTION_THEN(cannon[3], "Shot", "bos_ga2_houdai_shot_o", "WaitU");
        SET_MOTION_THEN(cannon[4], "Close", "bos_ga2_houdai_modori_o", "WaitD");

        SET_MOTION(key[0], "Close", "bos_goa_head_zen_a_o", false);
        SET_MOTION(key[1], "Open", "bos_goa_head_zen_b_o", false);

        SET_MOTION(turtle[0], "Demo", "dem_sp1a_totas2_m", false);
        SET_MOTION(turtle[1], "Demo2", "dem_sp1b_tatol3_m", false);

        SET_MOTION_THEN(specter[0], "Demo", "dem_sp1b_sp_a_o", "Wait");
        SET_MOTION(specter[1], "Wait", "bos_spt_sp1_b_a_o", true);

        SET_MOTION_THEN(chair[0], "Demo", "dem_sp1b_sp_b_o", "Wait");
        SET_MOTION(chair[1], "Wait", "bos_spt_sp1_b_b_o", true);
    }
}

extern "C" void boss_Goliac_globalInit()
{
    boss_Goliac_staticInit(1, 0xFFFF);
}

/* ---- Constructors ------------------------------------------------------------------------------------------------------ */

static inline boss_GoliacParam *readParameters()
{
    s32 table = configPool_findTable("b_GoliacParam.exdb", Exdbb_GoliacParam_getTypeName());
    return Exdbb_GoliacParam_getRow(table, boss_isRematch());
}

inline boss_GoliacHead::boss_GoliacHead()
    : boss_bossBase(nameOf(Octaword_fromText("GoliacHead")), vectorUpperFirst(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS),
      unknown_E80(this), flash(this)
{
    specter = 0;
    chair = 0;
    boss_GoliacParam *parameters = readParameters();
    maxStopTime = parameters->maxStopTime;
    weakOpenTime = parameters->weakOpenTime;
    turnSpeed = parameters->normalTrace0;
    turnShare = parameters->normalTrace1;
    shotWait = parameters->shotWait;
    findRadius = parameters->findRadius1;
    boss_GoliacHead_initEffects(this);

    model = new boss_Puppet(this, Octaword_fromText("bos_goa_head"), boss_GoliacHead_motions, 12);
    Puppet_addShapes(model, Octaword_fromText("bos_goa_head"));
    Puppet_addCollision(model, Octaword_fromText("bos_goa_head"));
    ((boss_Puppet *)model)->unknown_176() = false;
    (u128 &)direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
    unknown_79 = true;
    entersShapes = true;
    boss_DebugMenus_addVectorElement(&debugMenus, this, 0, "場所Z", unknown_160, 1, 1, -0x7FFFFFFF, 0x7FFFFFFF);
    boss_DebugMenus_addFloat(&debugMenus, 0.1f, -largestNumber(), largestNumber(), this, 0, "ズーム\t", &viewAngle);
    viewAngle = 20.0f;
    boss_PaletteFade_init(&eyes, boss_Puppet_getModel(model), "bos_ga2_eye_o", boss_GoliacHead_eyePalettes, 4);
    boss_bossBase_setState(this, GOLIAC_HEAD_FOUND, true);
    stopTime = 0.0f;
    addPart(parts, &unknown_E80);

    left = new boss_Weak("WeakL", this, boss_GoliacHead_leftKeyNode);
    right = new boss_Weak("WeakR", this, boss_GoliacHead_rightKeyNode);
    cannon[0] = new boss_Cannon(vector(125.6f, -10.0f, 103.6f, 0.0f), 0.0f);
    cannon[1] = new boss_Cannon(vector(-125.6f, -10.0f, 103.6f, 0.0f), 5.0f);
    hasShot = false;

    specter = new boss_Puppet(this, Octaword_fromText("bos_sp2_body"), boss_GoliacHead_specterMotions, 2);
    boss_Puppet_play(specter, "Demo");
    Puppet_show(specter, 1);
    chair = new boss_Puppet(this, Octaword_fromText("bos_sp2_chair"), boss_GoliacHead_chairMotions, 2);
    boss_Puppet_play(chair, "Demo");
    Puppet_show(chair, 1);
    shape = boss_bossBase_createScenery(this, "default", "sp1_b_head");
    camera = 0;
    turtle = 0;
}

inline boss_Goliac::boss_Goliac() : boss_bossBase(nameOf(Octaword_fromText("Goliac")), zeroVector(), ENTITY_BOSS)
{
    rightArm = boss_bossBase_createScenery(this, "default", "bos_ga2_armR");
    leftArm = boss_bossBase_createScenery(this, "default", "bos_ga2_armL");
    base = (SceneryModel *)boss_findSceneObject("sp1_a_base1");
    boss_PaletteFade_init(&lights[0], rightArm, "bos_ga2_light_o", boss_Goliac_lightPalettes, 4);
    boss_PaletteFade_init(&lights[1], leftArm, "bos_ga2_light_o", boss_Goliac_lightPalettes, 4);
    boss_PaletteFade_init(&lights[2], base, "bos_ga2_light_o", boss_Goliac_lightPalettes, 4);
}

/* point: the name of the point of the head where the key sits. The ring that marks it is drawn at twice its size. */
inline boss_Weak::boss_Weak(const char *name, boss_bossBase *owner, const char *point)
    : boss_bossBase(nameOf(Octaword_fromText(name)), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), spinner(this)
{
    s32 table = configPool_findTable("b_GoliacParam.exdb", Exdbb_GoliacParam_getTypeName());
    weakrotSpeed = Exdbb_GoliacParam_getRow(table, boss_isRematch())->weakrotSpeed;
    boss_Effect_init(&struck, this, "fx_sp1_yarareSp_m", 1, 1);
    boss_Effect_init(&ring, this, "fx_com_weak_hit", 2, 0x80);
    boss_Effect &effect = ring;
    ring.usesOffset = true;
    PlaceMatrix twice, m;
    Matrix_construct(&m);
    Vec v = (Vec)simd_Vector_make(2.0f, 2.0f, 2.0f, 0.0f);
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (u128)vuUnitW;
    twice.x = m.x;
    twice.y = m.y;
    twice.z = m.z;
    twice.w = m.w;
    if (!ring.offset) {
        WorldMatrix *offset = new WorldMatrix;
        Matrix_construct(offset);
        ring.offset = offset;
    }
    *(PlaceMatrix *)effect.offset = twice;
    boss_Sound_init(&struckSound, this, "gol_b_weak_damage", 0);

    head = owner;
    node = point;
    model = new boss_Puppet(this, Octaword_fromText("bos_goa_head_zenmai"), boss_Weak_motions, 2);
    boss_Puppet_play(model, "Open");
    ((boss_Puppet *)model)->unknown_176() = false;
    boss_bossBase_setState(this, WEAK_OPEN, true);
    boss_PaletteFade_init(&lights, boss_Puppet_getModel(model), "bos_ga2_zenmai2_o", boss_Weak_palettes, 2);
    boss_PaletteFade_setMode(&lights, 0);
    Pulse_start(&spinner);
}

/* position: on the floor; delay: seconds until it comes up for the first time, so that the two do not shoot together. */
inline boss_Cannon::boss_Cannon(u128 position, f32 delay)
    : boss_bossBase(nameOf(Octaword_fromText("Cannon")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS), height(this)
{
    addPart(parts, &height);
    wait = 6.0f;
    turnShare = 0.05f;
    boss_Sound_init(&upSound, this, "gol_b_cannon_up", 0);
    boss_Sound_init(&shotSound, this, "gol_b_cannon_shot", 0);
    boss_Sound_init(&downSound, this, "gol_b_cannon_down", 0);
    model = new boss_Puppet(this, Octaword_fromText("bos_ga2_houdai"), boss_Cannon_motions, 5);
    Puppet_addShapes(model, Octaword_fromText("bos_ga2_houdai"));
    Puppet_addCollision(model, Octaword_fromText("bos_ga2_houdai"));
    (u128 &)origin = position;
    (u128 &)direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
    unknown_79 = true;
    entersShapes = true;
    boss_PaletteFade_init(&lights, boss_Puppet_getModel(model), "bos_ga2_light_o", boss_Cannon_lightPalettes, 4);
    boss_bossBase_setState(this, CANNON_SHOOT, true);
    stepDelay = delay;
    height.value = -10.0f;
    height.time = 0.0f;
}

/* ---- The head --------------------------------------------------------------------------------------------------------- */

extern "C" void boss_GoliacHead_initEffects(boss_GoliacHead *self)
{
    char node[32];
    for (s32 i = 0; i < 3; i++) {
        boss_Effect_init(&self->stopSmoke[i], self, "fx_sp1_smoke1_m", 8, 8);
        boss_Effect_init(&self->thinSmoke[i], self, "fx_sp1_smoke2_m", 8, 8);
        sprintf(node, "mark_goa_head_kem%d", i + 1);
        boss_Attachment_setNode(&self->stopSmoke[i], node);
        boss_Attachment_setNode(&self->thinSmoke[i], node);
    }
    boss_Effect_init(&self->bodyHit, self, "fx_sp1_yarareBody1_m", 0, 0x10);
    boss_Effect_init(&self->headHit, self, "fx_sp1_yarareHead1_m", 8, 8);
    boss_Attachment_setNode(&self->headHit, "mark_goa_head_neck");
    boss_Effect_init(&self->explosions, self, "fx_sp1_koExp1_m", 0, 0x10);
    boss_Effect_init(&self->burner, self, "fx_sp1_Gburner1_m", 8, 8);
    boss_Attachment_setNode(&self->burner, "mark_goa_head_neck");
    boss_Effect_init(&self->burnerSmoke, self, "fx_sp1_Gsmoke1_m", 0, 0x10);
    boss_Sound_init(&self->cockpitHit, self, "gol_b_cokpit_damage", 0);
    boss_Sound_init(&self->keyHit, self, "gol_b_weak_damage", 0);
    boss_Sound_init(&self->voiceScream, self, "gol_vo_uwaaa", 0);
    boss_Sound_init(&self->demoSound, self, "gol_b_d011", 0);
    boss_Sound_init(&self->voiceTrouble, self, "gol_vo_yabai", 0);
}

const char *boss_GoliacHead::getStateName(s32 number)
{
    if (number < 7)
        return boss_GoliacHead_stateNames[number];
    return 0;
}

boss_GoliacHead::~boss_GoliacHead() throw()
{
    delete specter;
    delete chair;
    boss_bossBase_removeScenery(this, shape);
}

/* The color without its fourth number, which becomes 1. */
static inline u128 opaque(u128 color)
{
    s128 z = m2c_ee_ppacw_bits(1.0f, color);
    return m2c_ee_pcpyld(m2c_ee_prot3w(z), color);
}

/* Runs the state, ends the standstill after hits, and lets the view follow the player. */
void boss_GoliacHead::doUpdate()
{
    if (chair)
        boss_Puppet_update(chair);
    if (specter)
        boss_Puppet_update(specter);
    switch (bossState) {
    case GOLIAC_HEAD_IDLE:
        break;
    case GOLIAC_HEAD_DEMO:
        boss_GoliacHead_stateDemo(this);
        break;
    case GOLIAC_HEAD_DEMO2:
        boss_GoliacHead_stateDemo2(this);
        break;
    case GOLIAC_HEAD_FOUND:
        boss_GoliacHead_stateFound(this);
        break;
    case GOLIAC_HEAD_LASER:
        break;
    case GOLIAC_HEAD_STOPPED:
        if (left->bossState == WEAK_STORED && right->bossState == WEAK_STORED)
            boss_bossBase_setState(this, GOLIAC_HEAD_WEAK, true);
        break;
    case GOLIAC_HEAD_WEAK:
        break;
    }
    if (stopTime > 0.0f) {
        stopTime -= frameTime;
        if (stopTime <= 0.0f) {
            stopTime = 0.0f;
            if (bossState == GOLIAC_HEAD_STOPPED)
                boss_bossBase_setState(this, GOLIAC_HEAD_FOUND, true);
        }
    }
    boss_PaletteFade_update(&eyes);

    (u128 &)viewFrom = add(times((u128 &)viewFrom, 0.8f),
        times(add(add((u128 &)origin, times((u128 &)direction, 50.0f)), vector(0.0f, 55.0f, 0.0f, 0.0f)), 0.2f));

    /* The point to look at: 10 above the player, at least 60 from the middle of the stage. */
    IndexedVector point;
    point.q = add(boss_getPlayerPosition(), vector(0.0f, 10.0f, 0.0f, 0.0f));
    u128 flat = withHeight(boss_getPlayerPosition(), 0.0f);
    f32 radius = 60.0f;
    if (length(flat) < radius) {
        IndexedVector before = point;
        point.q = times(bits(normalize((Vec)withHeight(point.q, 0.0f))), radius);
        point[1] = before[1];
    }

    /* The view goes straight ahead, as far as the player is away, at the height of the player. */
    IndexedVector &target = (IndexedVector &)viewTarget;
    u128 before = target.q;
    f32 distance = length(subtract(withHeight(point.q, 0.0f), withHeight((u128 &)viewFrom, 0.0f)));
    target.q = add((u128 &)viewFrom, times((u128 &)direction, distance));
    target[1] = point[1];
    target.q = add(times(before, 0.8f), times(target.q, 0.2f));

    f32 angle = 15.0f - boss_getFraction(length(subtract(withHeight(boss_getPlayerPosition(), 0.0f), (u128 &)viewFrom)), 50.0f, 200.0f) * 10.0f;
    if (!isPlayerNear)
        angle += 20.0f;
    viewAngle += (angle - viewAngle) * frameTime;
    looks = true;

    boss_ColorFlash_update(&flash);
    bool flashes = flash.colors != 0;
    u128 color = flash.color;
    if (flashes && boss_Puppet_getModel(model)) {
        Model_enableTint(boss_Puppet_getModel(model), flashes);
        Model_setTintShare(boss_Puppet_getModel(model), fourthOf(color));
        Model_setTintColor(boss_Puppet_getModel(model), opaque(color));
    }
}

/* The unit matrix. */
static inline void setUnitRows(UnitRows &rows)
{
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords w = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    rows.w = (Words)w;
    Doublewords y = __builtin_mips5900_pcpyud(w, zero);
    rows.y = y;
    Words x = __builtin_mips5900_prot3w((Words)y);
    rows.x = (Doublewords)x;
    rows.z = (Doublewords)__builtin_mips5900_prot3w(x);
}

/* Puts Specter, the chair and the part of the scene where the head is. While the turtle waits, a box at the left of the stage tells
 * onTouch that the player has reached it. */
void boss_GoliacHead::doPreDraw()
{
    Puppet_setDirection(model, (u128 &)direction);
    if (specter) {
        WorldMatrix seat = boss_getPointMatrix(boss_Puppet_getModel(model), "mark_goe_head_sp");
        Puppet_setMatrix(specter, &seat);
    }
    if (chair) {
        WorldMatrix seat = boss_getPointMatrix(boss_Puppet_getModel(model), "mark_goe_head_sp");
        Puppet_setMatrix(chair, &seat);
    }
    if (bossState == GOLIAC_HEAD_DEMO && turtle && turtle->hasArrived) {
        u128 size = vector(60.0f, 5.0f, 60.0f, 0.0f);
        UnitRows rotation, unit;
        Matrix_construct(&unit);
        setUnitRows(unit);
        rotation.x = unit.x;
        rotation.y = unit.y;
        rotation.z = unit.z;
        rotation.w = unit.w;
        collision_addBox(1, vector(-380.0f, -20.0f, 0.0f, 0.0f), &rotation, size, this, 0);
    }
    ModelCollision_submit(Model_getCollision(shape), this);
    ((void (*)(SceneryModel *, RowMatrix))Model_setMatrix)(shape, rowMatrix(origin));
}

/* The player jumps into the turtle. */
void boss_GoliacHead::onTouch(Entity *other, s32, s32, u128)
{
    if (isAlive(this)) {
        if (isPlayer(other) && turtle && turtle->hasArrived) {
            boss_bossBase_setState(turtle, TURTLE_ESCAPE, true);
            boss_bossBase_setState(this, GOLIAC_HEAD_IDLE, true);
            sound_stopAll();
        }
    }
}

static const ShortName targetPoint = {"target0"};

static inline PlaceMatrix placeMatrix(u128 position)
{
    PlaceMatrix m;
    Matrix_construct(&m);
    /* matching device: the position in vf2 and its row in vf1. Both moves together write all four numbers. */
    register Vec xyz asm("vf2") = (Vec)position;
    register Vec w asm("vf1");
    asm("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.y = (u128)y;
    m.w = (u128)w;
    m.x = (u128)x;
    m.z = (u128)z;
    return PlaceMatrix(m);
}

/* matching device: boss_getPointMatrix with the other type of matrix. */
#define placeOfPoint ((PlaceMatrix (*)(void *, const char *))boss_getPointMatrix)

/* "target0", the point that the slingshot and the genie aim at: the key on the side of the player while the head stands still, the
 * cockpit when it is open, otherwise a point above the head. */
bool boss_GoliacHead::getMatrix(u128 point, Matrix *out)
{
    PlaceMatrix &matrix = *(PlaceMatrix *)out;
    if (equalHalf(point, (u128 &)targetPoint)) {
        if (stopTime > 0.0f) {
            IndexedVector player;
            player.q = boss_getPlayerPosition();
            if (player[0] > 0.0f)
                matrix = placeOfPoint(boss_Puppet_getModel(model), boss_GoliacHead_leftKeyNode);
            else
                matrix = placeOfPoint(boss_Puppet_getModel(model), boss_GoliacHead_rightKeyNode);
        } else {
            matrix = placeMatrix(add((u128 &)origin, vector(0.0f, 60.0f, 0.0f, 0.0f)));
        }
        if (bossState == GOLIAC_HEAD_WEAK)
            matrix = placeOfPoint(boss_Puppet_getModel(model), "mark_goe_head_sp");
        return true;
    }
    return false;
}

/* Looks for the player: along the line of sight, and around the point it looks at. */
void boss_GoliacHead::interact()
{
    if (looks) {
        seesPlayer = false;
        isPlayerNear = false;
        LineHit wall;
        LineHit_construct(&wall, (u128 &)viewFrom, (u128 &)viewTarget, 0, 0, 0);
        if (!wall.found) {
            FoundShapes line;
            FoundObjects_constructOnLine(&line, (u128 &)viewFrom, (u128 &)viewTarget, this, 4);
            for (s32 i = 0; i < line.count; i++) {
                if (isPlayer(line.entries[i].object))
                    seesPlayer = true;
            }
            FoundShapes around;
            FoundObjects_constructInSphere(&around, (u128 &)viewTarget, findRadius, this, 4);
            for (s32 i = 0; i < around.count; i++) {
                if (isPlayer(around.entries[i].object))
                    isPlayerNear = true;
            }
        }
    }
}

/* Hits come from the player and, handed on, from the keys. b_DamageReactTbl.exdb says for each power how many seconds the head
 * stands still and which of three motions it plays. The robot's own shots do nothing. */
s32 boss_GoliacHead::onHit(Entity *source, s32 part, const Hit *hit)
{
    if (!boss_isPlayerAlive())
        return 0;
    if (!isAlive(this))
        return 0;
    if (source == left || source == right) {
        boss_Puppet_play(model, "Damage3");
        boss_Attachment_start(&bodyHit);
        boss_Attachment_start(&headHit);
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 1.0f, 2.0f);
        boss_bossBase_setState((boss_bossBase *)source, WEAK_STORED, true);
        if (left->bossState == WEAK_STORED && right->bossState == WEAK_STORED)
            boss_bossBase_setState(this, GOLIAC_HEAD_DEMO2, true);
        cameras_shake(2.0f, 2.0f, 1.0f, 0.0f);
        return 1;
    }

    Octaword shot;
    writeName(&shot, "goli_cannon");
    if (hasName(source, shot))
        return 1;
    if (bossState == GOLIAC_HEAD_WEAK && part == 0) {
        boss_Attachment_start(&cockpitHit);
        boss_bossBase_setState(this, GOLIAC_HEAD_DEMO, true);
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 1.0f, 2.0f);
        return 2;
    }
    if (!canBeHit(this))
        return 0;
    boss_HitHistory *history = &hits;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    addHit(history, hit);
    hits.next = hits.next == 7 ? 0 : hits.next + 1;

    if (bossState == GOLIAC_HEAD_FOUND || bossState == GOLIAC_HEAD_STOPPED) {
        f32 power = hit->power;
        s32 table = configPool_findTable("b_DamageReactTbl.exdb", Exdbboss_float_tbl_getTypeName());
        f32 seconds = boss_FloatTable_lookUp(table, 0, 1, power);
        s32 reaction = (s32)boss_FloatTable_lookUp(table, 2, 3, power);
        switch (reaction) {
        case 0:
            break;
        case 1:
            boss_Puppet_play(model, "Damage1");
            break;
        case 2:
            boss_Puppet_play(model, "Damage2");
            break;
        case 3:
            boss_Puppet_play(model, "Damage3");
            break;
        }
        if (reaction != 0) {
            boss_bossBase_setState(this, GOLIAC_HEAD_STOPPED, true);
            boss_Attachment_start(&bodyHit);
            boss_Attachment_start(&headHit);
        }
        stopTime += seconds;
        cameras_shake(1.0f, 1.0f, 4.0f, 0.0f);
    }
    return 1;
}

/* The cockpit was hit: it closes, explosions at random places, the turtle comes, and when its speech has begun the head flies away. It
 * is gone (50000 units high) when the turtle is there. */
extern "C" void boss_GoliacHead_stateDemo(boss_GoliacHead *self)
{
    switch (self->activeStep()) {
    case 0:
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, GOLIAC_HEAD_IDLE, true);
            return;
        }
        self->turtle = 0;
        boss_Puppet_play(self->model, "OpenDamage");
        boss_Attachment_start(&self->voiceScream);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_holdPlayer();
        break;
    case 1:     /* for one second: in one of four frames an explosion */
        if (!Random_int(gameRandom, 0, 4)) {
            boss_Attachment_start(&self->explosions);
            Vec cockpit = add(add(self->origin, times(self->direction, 120.0f)), (Vec)vector(0.0f, 40.0f, 0.0f, 0.0f));
            boss_Effect_setPosition(&self->explosions, bitsOf(add(cockpit, times((Vec)randomDirectionInSpace(), 20.0f))));
        }
        if (boss_bossBase_getTime(self, BOSS_STEP) >= 1.0f)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        self->turtle = new boss_FTDEMO;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 3:     /* both demos have the same clock, the speech */
        if ((u8)boss_Stream_hasStarted(&self->turtle->speech)) {
            f32 delay = 5.3f;
            boss_Puppet_play(self->model, "Eject");
            boss_bossBase_setState(self->cannon[0], CANNON_IDLE, true);
            boss_bossBase_setState(self->cannon[1], CANNON_IDLE, true);
            boss_bossBase_advance(self, BOSS_STEP);
            boss_Attachment_startAfter(&self->burner, delay);
            boss_Attachment_startAfter(&self->burnerSmoke, delay);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 4:
        break;
    }
    if (self->turtle && self->turtle->hasArrived) {
        (u128 &)self->origin = vector(0.0f, 50000.0f, 0.0f, 0.0f);
        boss_Effect_kill(&self->burnerSmoke);
        boss_Effect_kill(&self->burner);
    }
}

/* Both keys are in: the head turns to the front and opens the cockpit, seen by a camera of its own. */
extern "C" void boss_GoliacHead_stateDemo2(boss_GoliacHead *self)
{
    s32 step = self->activeStep();
    switch (step) {
    case 0: {
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, GOLIAC_HEAD_IDLE, true);
            return;
        }
        boss_bossBase_advance(self, BOSS_STEP);
        boss_holdPlayer();
        self->camera = new boss_Util_MotionCamera(boss_GoliacHead_demoCameras, 3, "sp1_b_d011cam");
        boss_Util_MotionCamera_setUsesZoom(self->camera, 1);
        boss_Puppet_play(self->model, "Demo");
        boss_Puppet_play(self->specter, "Demo");
        boss_Puppet_play(self->chair, "Demo");
        (u128 &)self->direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
        stageCommand_beginModelEvent(&self->event);
        s32 shots;
        EntityKinds_constructFromFour(&shots, ENTITY_SHOT, 0, 0, 0);
        entities_killKinds(shots);
        boss_Attachment_start(&self->stopSmoke[0]);
        boss_Attachment_start(&self->stopSmoke[1]);
        boss_Attachment_start(&self->stopSmoke[2]);
        boss_Attachment_startAfter(&self->demoSound, 1.5f);
        break;
    }
    case 1:     /* waits for the end of the motion */
        boss_switchCamera("CtrlCam", 0.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitsMotion = step;      /* the step is 1: true */
        self->awaitedMotion = 0;
        break;
    case 2:
        boss_Attachment_start(&self->voiceTrouble);
        boss_DemoEvent_end(&self->event);
        boss_Util_MotionCamera_remove(self->camera);
        boss_bossBase_setState(self, GOLIAC_HEAD_WEAK, true);
        boss_switchCamera("LaneCamera1", 0.0f);
        screenFade_fromBlack(0.2f);
        break;
    }
    if (boss_isSkipPressed()) {
        boss_Effect_kill(&self->stopSmoke[0]);
        boss_Effect_kill(&self->stopSmoke[1]);
        boss_Effect_kill(&self->stopSmoke[2]);
        boss_Attachment_stop(&self->demoSound);
        boss_DemoEvent_end(&self->event);
        boss_Util_MotionCamera_remove(self->camera);
        boss_bossBase_setState(self, GOLIAC_HEAD_WEAK, true);
        boss_switchCamera("LaneCamera1", 0.0f);
        boss_Puppet_setTime(self->model, 0, Puppet_getMotionLength(self->model, 0, 0));
        boss_Puppet_setTime(self->specter, 0, Puppet_getMotionLength(self->model, 0, 0));
        boss_Puppet_setTime(self->chair, 0, Puppet_getMotionLength(self->model, 0, 0));
        screenFade_fromBlack(0.2f);
    }
}

static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    /* matching device: max.s with the result in a register of its own. */
    asm("max.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b));
    return r;
}

/* Turns to the player, always level, and shoots with both guns while the player is near the point it looks at. While the player is
 * near, reload runs down twice in each frame, so the shots come after half of shotWait. */
extern "C" void boss_GoliacHead_stateFound(boss_GoliacHead *self)
{
    switch (self->activeStep()) {
    case 0:
        self->unknown_1170 = 0;
        self->unknown_1174 = 1.0f;
        if (self->previousState != GOLIAC_HEAD_STOPPED) {
            boss_Puppet_play(self->model, "Taiki");
            boss_bossBase_advance(self, BOSS_STEP);
        } else {
            boss_Puppet_play(self->model, "Reboot");
            boss_Attachment_start(&self->keyHit);
            boss_bossBase_advance(self, BOSS_STEP);
            self->awaitsMotion = true;
            self->awaitedMotion = 0;
        }
        break;
    case 1:     /* both turn it the same way: at a constant speed, and by a share of the rest */
        (u128 &)self->direction = boss_rotateTowardAndStop((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), self->turnSpeed);
        (u128 &)self->direction = boss_slerpDirection((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), self->turnShare);
        break;
    case 2:
        break;
    }
    if (self->reload != 0.0f)
        self->reload = larger(self->reload - self->frameTime, 0.0f);
    if (self->isPlayerNear == true) {
        if (self->reload == 0.0f) {
            WorldMatrix right = boss_getBoneMatrixByName(boss_Puppet_getModel(self->model), "jnt_head_gunR");
            u128 aim = bits(normalize(subtract((Vec)boss_getPlayerPosition(), (Vec)right.row[3].q)));
            u128 muzzle = bits(add((Vec)right.row[3].q, times((Vec)(u128 &)self->direction, 20.0f)));
            Bullet_create(Octaword_fromText("goli_cannon"), "goli_cannon2", muzzle, aim, self);
            WorldMatrix left = boss_getBoneMatrixByName(boss_Puppet_getModel(self->model), "jnt_head_gunL");
            aim = bits(normalize(subtract((Vec)boss_getPlayerPosition(), (Vec)left.row[3].q)));
            muzzle = bits(add((Vec)left.row[3].q, times((Vec)(u128 &)self->direction, 20.0f)));
            Bullet_create(Octaword_fromText("goli_cannon"), "goli_cannon2", muzzle, aim, self);
            self->reload = self->shotWait;
            if (!self->hasShot)
                self->hasShot = true;
        } else {
            self->reload = self->reload - self->frameTime;
        }
    } else {
        self->reload = self->shotWait;
    }
}

bool boss_GoliacHead::isViewOn()
{
    return true;
}

u128 boss_GoliacHead::getViewPosition()
{
    return (u128 &)viewFrom;
}

/* The picture is 256 by 256. */
bool boss_GoliacHead::setView(I3dRender *render)
{
    SceneCamera_setSize(render, 256, 256);
    Vec zero;
    zero = __builtin_mips5900_vsub(15, vuUnitW, vuUnitW, zero);
    Vec up = (Vec)vectorUpperFirst(0.0f, 1.0f, 0.0f, 0.0f);
    Vec down;
    down = __builtin_mips5900_vsub(15, zero, up, down);
    u128 to = (u128 &)viewTarget;
    u128 from = (u128 &)viewFrom;
    SceneCamera_lookAt(render, from, to, (u128)down, 0.0f);
    SceneCamera_setAngle(render, viewAngle);
    SceneCamera_update(render);
    return true;
}

bool boss_GoliacHead::getViewSize(s32 *size)
{
    size[0] = 256;
    size[1] = 256;
    return true;
}

/* ---- The body --------------------------------------------------------------------------------------------------------- */

const char *boss_Goliac::getStateName(s32 number)
{
    if (number < 1)
        return boss_Goliac_stateNames[number];
    return 0;
}

void boss_Goliac::onKill()
{
    boss_bossBase_removeScenery(this, rightArm);
    boss_bossBase_removeScenery(this, leftArm);
}

void boss_Goliac::doUpdate()
{
    boss_PaletteFade_update(&lights[0]);
    boss_PaletteFade_update(&lights[1]);
    boss_PaletteFade_update(&lights[2]);
}

void boss_Goliac::doPreDraw()
{
    Model_setMatrix(rightArm, getWorldMatrix());
    Model_setMatrix(leftArm, getWorldMatrix());
    ModelCollision_submit(Model_getCollision(rightArm), this);
    ModelCollision_submit(Model_getCollision(leftArm), this);
}

/* ---- The turtle: constructor ------------------------------------------------------------------------------------------ */

inline boss_FTDEMO::boss_FTDEMO() : boss_bossBase(nameOf(Octaword_fromText("FTDEMO")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    model = new boss_Puppet(this, Octaword_fromText("vhc_fts"), boss_FTDEMO_motions, 2);
    Puppet_addShapes(model, Octaword_fromText("vhc_fts"));
    Puppet_addCollision(model, Octaword_fromText("vhc_fts"));
    u128 position = vector(0.0f, 0.0f, 0.0f, 0.0f);
    Puppet_setPosition(model, &position);
    Puppet_setDirection(model, vector(0.0f, 0.0f, 1.0f, 0.0f));
    boss_Puppet_play(model, "Demo");
    unknown_79 = true;
    entersShapes = true;
    Puppet_show(model, 0);
    boss_FTDEMO_initEffects(this);
    hero = boss_bossBase_createScenery(this, "default", boss_getHeroVehicle());
    boss_bossBase_setState(this, TURTLE_ENTRANCE, true);
    hasArrived = false;
}

/* ---- The keys --------------------------------------------------------------------------------------------------------- */

const char *boss_Weak::getStateName(s32 number)
{
    if (number < 3)
        return boss_Weak_stateNames[number];
    return 0;
}

/* Plays the motion of a state, then waits for half a second. */
static inline void playState(boss_Weak *self, const char *motion)
{
    switch (self->activeStep()) {
    case 0:
        boss_Puppet_play(self->model, motion);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        break;
    case 2:
        break;
    }
}

void boss_Weak::doUpdate()
{
    switch (bossState) {
    case WEAK_OPEN:
        playState(this, "Open");
        break;
    case WEAK_STORED:
        playState(this, "Close");
        break;
    }
    boss_PaletteFade_update(&lights);
    Pulse_update(&spinner);
    boss_PaletteFade_setPosition(&lights, spinner.pulse);
    (u128 &)origin = boss_getPointMatrix(boss_Puppet_getModel(head->model), node).row[3].q;
}

/* While it is out, it can be hit in a box of 40 by 25 by 25. */
void boss_Weak::doPreDraw()
{
    if (bossState == WEAK_OPEN) {
        WorldMatrix matrix = getWorldMatrix();
        WorldMatrix rotation = matrix;
        rotation.row[3].q = vector(0.0f, 0.0f, 0.0f, 1.0f);
        collision_addBox(4, matrix.row[3].q, &rotation, vector(40.0f, 25.0f, 25.0f, 0.0f), this, 0);
    }
}

WorldMatrix boss_Weak::getWorldMatrix()
{
    return boss_getPointMatrix(boss_Puppet_getModel(head->model), node) * rotationAboutX(spinner.angle)
        * uniformScale(spinner.scale);
}

/* A hit with more than 4 of power knocks the key in: its model disappears, and the head gets the hit, too. */
s32 boss_Weak::onHit(Entity *source, s32, const Hit *hit)
{
    if (!isAlive(this))
        return 0;
    if (hasName(source, Octaword_fromText("goli_cannon")))
        return 0;
    boss_HitHistory *history = &hits;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    addHit(history, hit);
    hits.next = hits.next == 7 ? 0 : hits.next + 1;
    if (hit->power <= 4.0f || bossState == WEAK_STORED)
        return 0;
    Pulse_onHit(&spinner);
    Puppet_show(model, 0);
    boss_Attachment_start(&struck);
    boss_Attachment_start(&struckSound);
    u128 towards = (u128 &)hit->direction;
    playWeakPointHit(getWorldMatrix().row[3].q, towards, 3.0f, 3.0f);
    return head->onHit(this, 0, hit);
}

/* ---- The cannons ------------------------------------------------------------------------------------------------------ */

const char *boss_Cannon::getStateName(s32 number)
{
    if (number < 2)
        return boss_Cannon_stateNames[number];
    return 0;
}

void boss_Cannon::doUpdate()
{
    if (bossState == CANNON_SHOOT)
        boss_Cannon_stateShoot(this);
    ((IndexedVector &)origin)[1] = height.value;
    boss_PaletteFade_update(&lights);
}

/* One round: comes up, waits a second, shoots twice, goes down, and begins again after wait seconds. It turns to the player from
 * the moment it is up until the second shot. */
extern "C" void boss_Cannon_stateShoot(boss_Cannon *self)
{
    switch (self->activeStep()) {
    case 0:     /* comes up in 0.4 seconds */
        boss_Puppet_play(self->model, "Open");
        boss_Attachment_start(&self->upSound);
        self->height.target = 0.0f;
        self->height.time = 0.4f;
        self->height.speed = -self->height.value / self->height.time;
        boss_bossBase_advance(self, BOSS_STEP);
        awaitAnyMotion(self);
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 1.0f;
        break;
    case 2:     /* two shots */
    case 3: {
        boss_Puppet_play(self->model, "Shot");
        boss_Attachment_start(&self->shotSound);
        Vec muzzle = add(add(self->origin, times(self->direction, 20.0f)), (Vec)vector(0.0f, 15.5f, 0.0f, 0.0f));
        Bullet_create(Octaword_fromText("goli_cannon"), "goli_cannon", bits(muzzle), (u128 &)self->direction, self);
        awaitAnyMotion(self);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.8f;
        break;
    }
    case 4:     /* goes down in 0.6 seconds */
        boss_Puppet_play(self->model, "Close");
        boss_Attachment_start(&self->downSound);
        self->height.target = -10.0f;
        self->height.time = 0.6f;
        self->height.speed = (self->height.target - self->height.value) / self->height.time;
        boss_bossBase_advance(self, BOSS_STEP);
        awaitAnyMotion(self);
        break;
    case 5:
        boss_bossBase_setStep(self, 0);
        self->stepDelay = self->wait;
        break;
    case 6:
        break;
    }
    s32 step = self->step;
    if (step >= 2) {
        if (step < 4)
            (u128 &)self->direction = boss_slerpDirection((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), self->turnShare);
    }
}

/* ---- The turtle ------------------------------------------------------------------------------------------------------- */

extern "C" void boss_FTDEMO_initEffects(boss_FTDEMO *self)
{
    for (s32 i = 0; i < 4; i++) {
        boss_Effect_init(&self->burner[i], self, "fx_sp1_Tburner1_m", 8, 8);
        boss_Effect_init(&self->redLight[i], self, "fx_sp1_Tredlight1_m", 8, 8);
    }
    boss_Attachment_setNode(&self->burner[0], "mark_legL1");
    boss_Attachment_setNode(&self->burner[1], "mark_legR1");
    boss_Attachment_setNode(&self->burner[2], "mark_legL2");
    boss_Attachment_setNode(&self->burner[3], "mark_legR2");
    boss_Attachment_setNode(&self->redLight[0], "mark_light1");
    boss_Attachment_setNode(&self->redLight[1], "mark_light2");
    boss_Attachment_setNode(&self->redLight[2], "mark_light3");
    boss_Attachment_setNode(&self->redLight[3], "mark_light4");
    boss_Sound_init(&self->engine, self, "gol_a_turtle_LP", 0);
    boss_Sound_init(&self->entrance1, self, "gol_a_turtle_d012_1", 0);
    boss_Sound_init(&self->entrance2, self, "gol_a_turtle_d012_2", 0);
    boss_Sound_init(&self->entrance3, self, "gol_a_turtle_d012_3", 0);
    boss_Sound_init(&self->entrance4, self, "gol_a_turtle_d012_4", 0);
    boss_Sound_init(&self->entrance5, self, "gol_a_turtle_d012_5", 0);
    boss_Sound_init(&self->engine2, self, "gol_a_turtle_LP2", 0);
    boss_Sound_init(&self->escape1, self, "gol_a_turtle_d013_1", 0);
    boss_Sound_init(&self->escape2, self, "gol_a_turtle_d013_2", 0);
    boss_Sound_init(&self->escape3, self, "gol_a_turtle_d013_3", 0);
    boss_Sound_init(&self->escape4, self, "gol_a_turtle_d013_4", 0);
    /* equally loud everywhere */
    self->engine.atOwner = false;
    self->entrance1.atOwner = false;
    self->entrance2.atOwner = false;
    self->entrance3.atOwner = false;
    self->entrance4.atOwner = false;
    self->entrance5.atOwner = false;
    self->engine2.atOwner = false;
    self->escape1.atOwner = false;
    self->escape2.atOwner = false;
    self->escape3.atOwner = false;
    self->escape4.atOwner = false;
}

const char *boss_FTDEMO::getStateName(s32 number)
{
    if (number < 3)
        return boss_FTDEMO_stateNames[number];
    return 0;
}

boss_FTDEMO::~boss_FTDEMO() throw()
{
    boss_bossBase_removeScenery(this, hero);
}

void boss_FTDEMO::doUpdate()
{
    switch (bossState) {
    case TURTLE_ENTRANCE:
        boss_FTDEMO_stateEntrance(this);
        break;
    case TURTLE_ESCAPE:
        boss_FTDEMO_stateEscape(this);
        break;
    }
    Model_setMatrix(hero, boss_getPointMatrix(boss_Puppet_getModel(model), "mark_player"));
}

/* The step from which on the button ends the demo: two steps earlier in the Japanese version. */
#ifdef VERSION_SCPS_15096
enum { FIRST_SKIP_STEP = 3 };
#else
enum { FIRST_SKIP_STEP = 5 };
#endif

static inline void showMotion(boss_FTDEMO *self, const char *motion)
{
    Puppet_show(self->model, 1);
    boss_Puppet_play(self->model, motion);
}

struct SpeechNames {
    const char *file[2];
};

/* The turtle comes, with the speech of the player. The game stands still meanwhile. */
extern "C" void boss_FTDEMO_stateEntrance(boss_FTDEMO *self)
{
    SpeechNames speech = {{"D_S012_SATORU", "D_S012_SAYAKA"}};

    switch (self->activeStep()) {
    case 0:     /* the picture becomes white */
        boss_holdPlayer();
        stageCommand_beginModelEvent(&self->event);
        screenFade_toWhite(0.5f);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.6f;
        break;
    case 1:
        boss_Stream_play(&self->speech, speech.file[boss_getHero()]);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        if (boss_Stream_hasStarted(&self->speech))
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 3: {
        f32 now = 0.0f;
        s32 shots;
        EntityKinds_constructFromFour(&shots, ENTITY_SHOT, 0, 0, 0);
        entities_killKinds(shots);
        self->camera = new boss_Util_MotionCamera(boss_FTDEMO_demoCameras, 3, "sp1_a_demo2CAM");
        boss_Util_MotionCamera_rewind(self->camera);
        boss_switchCamera("CtrlCam", now);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_startAfter(&self->entrance1, now);
        boss_Attachment_startAfter(&self->entrance2, 3.0f);
        boss_Attachment_startAfter(&self->entrance3, 3.9f);
        boss_Attachment_startAfter(&self->entrance4, 8.5f);
        boss_Attachment_startAfter(&self->entrance5, 10.5f);
        break;
    }
    case 4:     /* waits for the end of the motion */
        screenFade_fromWhite(0.5f);
        showMotion(self, "Demo");
        for (s32 i = 0; i < 4; i++) {
            boss_Attachment_stop(&self->burner[i]);
            boss_Attachment_stop(&self->redLight[i]);
        }
        for (s32 i = 0; i < 4; i++) {
            boss_Attachment_start(&self->burner[i]);
            boss_Attachment_start(&self->redLight[i]);
        }
        boss_bossBase_advance(self, BOSS_STEP);
        awaitAnyMotion(self);
        break;
    case 5:
        boss_DemoEvent_end(&self->event);
        screenFade_hideBars();
        boss_switchCamera("LaneCamera2", 3.0f);
        boss_Util_MotionCamera_remove(self->camera);
        self->hasArrived = true;
        boss_bossBase_advance(self, BOSS_STEP);
        boss_createItems();
        boss_Attachment_start(&self->engine2);
        boss_bossBase_setState(self, TURTLE_IDLE, true);
        break;
    case 6:
        break;
    }
    /* the results are not used */
    boss_bossBase_getTime(self, BOSS_STEP);
    Random_int(gameRandom, 0, 80);
    if (boss_isSkipPressed() && self->step >= FIRST_SKIP_STEP) {
        boss_Attachment_stop(&self->entrance1);
        boss_Attachment_stop(&self->entrance2);
        boss_Attachment_stop(&self->entrance3);
        boss_Attachment_stop(&self->entrance4);
        boss_Attachment_stop(&self->entrance5);
        boss_Puppet_setTime(self->model, 0, Puppet_getMotionLength(self->model, 0, 0));
        boss_DemoEvent_end(&self->event);
        boss_switchCamera("LaneCamera2", 0.0f);
        screenFade_fromBlack(0.2f);
        if (self->camera)
            boss_Util_MotionCamera_remove(self->camera);
        self->hasArrived = true;
        boss_bossBase_advance(self, BOSS_STEP);
        boss_createItems();
        boss_Attachment_start(&self->engine2);
        boss_bossBase_setState(self, TURTLE_IDLE, true);
        boss_Stream_stop(&self->speech);
    }
}

/* The turtle flies away with the player on it. After 5.5 seconds, or with the button, the stage specter1_c follows. */
extern "C" void boss_FTDEMO_stateEscape(boss_FTDEMO *self)
{
    Octaword start, stage;

    switch (self->activeStep()) {
    case 0:
        boss_holdPlayer();
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        self->camera = new boss_Util_MotionCamera("dem_sp1b_cam3_c1_m", "sp1_a_demo3CAM");
        stageCommand_beginModelEvent(&self->event);
        boss_Puppet_play(self->model, "Demo2");
        boss_switchCamera("CtrlCam", 0.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_startAfter(&self->escape1, 0.0f);
        boss_Attachment_startAfter(&self->escape2, 3.0f);
        boss_Attachment_startAfter(&self->escape3, 3.9f);
        boss_Attachment_startAfter(&self->escape4, 4.0f);
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 5.5f;
        break;
    case 3:
        writeName(&stage, "specter1_c");
        writeName(&start, "player_default");
        stageCommand_changeArea(&stage, &start);
        break;
    }
    WorldMatrix seat = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_player2");
    boss_placePlayer(&seat, 0);
    if (boss_isSkipPressed()) {
        writeName(&stage, "specter1_c");
        writeName(&start, "player_default");
        stageCommand_changeArea(&stage, &start);
    }
}
