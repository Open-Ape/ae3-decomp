/*
 * The costume Fantasy Knight: the sword in the hand, the chains of the cloak, the shield, and what makes the attacks. The
 * attacks themselves are in the header, because the original had them inside the classes.
 *
 * include/game/player/knight.h begins with a list of everything that the knight can do.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/chains.h"
#include "game/player/knight.h"

/* Names of joints and actions. */
extern const Name32 BLADE_ROOT = {"jnt_sword1"};
extern const Name32 BLADE_HILT = {"jnt_sword1"};
extern const Name32 BLADE_TIP_BOY = {"jnt_sword4"};
extern const Name32 BLADE_TIP_GIRL = {"jnt_sword3"};
extern const Name16 TORNADO = {"Tornado"};
extern const Name16 STAND_SWING = {"StandSwing"};
extern const Name32 EXPLOSION = {"knt_exp"};

/* Stretches along the three axes. */
static inline MatrixRows scaling(u128 factors)
{
    MatrixRows m;
    Matrix_construct((Matrix *)&m);
    Vector v = (Vector)factors;
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)vf0;
    return MatrixRows(m);
}

/* The blade grows (growth) and the sword goes into the hand. */
void KnightSword::attach()
{
    Animator *animator = model->object->animator;
    Matrix *bones = Animator_getLocalMtxArray(animator);
    simd::Octaword name = BLADE_ROOT.name;
    Matrix *blade = bones + Animator_findNode(animator, &name);
    u128 place = blade->row[3];
    f32 width = growth * 0.4f + 1.0f;
    f32 length = growth * 1.5f + 1.0f;
    u128 factors = (u128)makeVec(width, width, length, 0.0f);
    MatrixRows shape = scaling(factors);
    blade->row[0] = shape.row[0];
    blade->row[1] = shape.row[1];
    blade->row[2] = shape.row[2];
    blade->row[3] = place;
    Animator_onLocalMtxChanged(animator);
    if (!leftBehind) {
        GadgetModel *sword = model;
        PlayerBody_putOnJoint(player, sword, JOINT_RIGHT_HAND);
    }
    placeHitPoints();
}

static inline Vector between(Vector a, Vector b, f32 part)
{
    return add(scale(a, 1.0f - part), scale(b, part));
}

/* The place of a bone. */
static inline u128 placeOfBone(const Matrix *bones, s32 number)
{
    /* matching device: the address of the matrices is the first number of the sum. */
    return ((const Matrix *)((u32)bones + ((u32)number << 6)))->row[3];
}

/* A point, moved by a matrix. */
static inline Vector movedPoint(const MatrixRows &m, u128 point)
{
    Vector v = (Vector)point;
    Vector r = v;
    r = __builtin_mips5900_vmulbc(15, (Vector)m.row[0], v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[2], v, 4, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[3], v, 8, r);
    return r;
}

/* The part of an Animator that is used here. */
struct AnimatorPlace {
    u8 unknown_00[0x80];
    MatrixRows world;               /* 0x80: from the model to the world */
};

/* Where the sword hits, from its hilt to its tip, and the line of its trail. The trail goes from 0.8 to 1.8 times the
 * length of the blade. */
void KnightSword::placeHitPoints()
{
    Animator *animator = model->object->animator;
    const AnimatorPlace *place = (const AnimatorPlace *)animator;
    Matrix *bones = Animator_getModelMtxArray(animator);
    MatrixRows world;
    simd::Octaword name;
    /* matching device: the rows are copied one by one, and before the name. */
    world.row[0] = place->world.row[0];
    world.row[1] = place->world.row[1];
    world.row[2] = place->world.row[2];
    world.row[3] = place->world.row[3];
    name = BLADE_HILT.name;
    u128 hilt = placeOfBone(bones, Animator_findNode(animator, &name));
    if (!player_getCharacter())
        name = BLADE_TIP_BOY.name;
    else
        name = BLADE_TIP_GIRL.name;
    u128 tip = placeOfBone(bones, Animator_findNode(animator, &name));
    Vector from = movedPoint(world, hilt);
    from = (Vector)withW((u128)from, 1.0f);
    from = add(from, (Vector)hiltOffset);
    Vector to = movedPoint(world, tip);
    to = (Vector)withW((u128)to, 1.0f);
    to = add(to, (Vector)tipOffset);
    Vector beyond = between(from, to, 1.8f);
    trail[1].position = (u128)beyond;
    Vector inside = between(from, to, 0.8f);
    trail[0].position = (u128)inside;
    if (!spheresPlaced) {
        /* matching device: copies in fixed registers, which an empty asm keeps, and stores of the type Vector. */
        register Vector start asm("vf5");
        register Vector end asm("vf4");
        start = from;
        end = to;
        asm volatile("" : : "j"(start), "j"(end));
        HitSphere *first = spheres.spheres[0];
        HitSphere *second = spheres.spheres[1];
        first->radius = hitRadius;
        (Vector &)first->center = start;
        second->radius = hitRadius;
        (Vector &)second->center = end;
    }
}

void KnightSword::onInteract() {}

/* The sword gets smaller again, and the effect follows its tip. */
void KnightSword::onUpdate()
{
    u128 *place = &effectPlace;
    u128 tip = spheres.spheres[1]->center;
    PlayerBody *player = this->player;
    growth *= 0.9f;
    *place = effectOnGround
                 ? withY(tip, getY((Vector)withY(player->mover.position.flat.value, player->mover.position.height.value)))
                 : tip;
}

/* The cloth of the boy hangs in front of him and behind him; the girl has a skirt of five parts and hair. */
void KnightCostume::setUpChains()
{
    if (player_getCharacter() == 0) {
        {
            const ChainLink links[] = {
                {"FL1", -1, 1.0f, 0.6f, 0.6f, 0, 0.0f},
                {"FL2", 0, 0.9f, 1.0f, 1.0f, "jnt_legL2", 3.2f},
                {"FL3", 1, 0.8f, 0.0f, 0.0f, "jnt_legL2", 2.0f},
                {"FR1", -1, 1.0f, 0.6f, 0.6f, 0, 0.0f},
                {"FR2", 3, 1.0f, 1.0f, 1.0f, "jnt_legR2", 3.5f},
                {"FR3", 4, 0.8f, 0.0f, 0.0f, "jnt_legR2", 3.0f},
            };
            void *chains = player->model->chains;
            ModelChains_add(chains, 0,
                          chain(6, links, "jnt_mantle", "jnt_root", (u128)makeVec(0.0f, 0.0f, -10.0f, 0.0f), chainUp(),
                                20.0f * DEGREE, 0.0f), 0);
        }
        {
            const ChainLink links[] = {
                {"BL1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"BL2", 0, 0.8f, 0.8f, 0.8f, "jnt_spin2", 2.0f},
                {"BL3", 1, 0.5f, 0.8f, 1.0f, "jnt_pelvis", 2.5f},
                {"BL4", 2, 0.3f, 0.0f, 0.0f, 0, 0.0f},
                {"BR1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"BR2", 4, 0.8f, 0.8f, 0.8f, "jnt_spin2", 2.0f},
                {"BR3", 5, 0.5f, 0.8f, 1.0f, "jnt_pelvis", 2.5f},
                {"BR4", 6, 0.3f, 0.0f, 0.0f, 0, 0.0f},
            };
            void *chains = player->model->chains;
            ModelChains_add(chains, 1,
                          chain(8, links, "jnt_mantle", "jnt_spin2", (u128)makeVec(0.0f, 0.0f, 10.0f, 0.0f), chainUp(),
                                20.0f * DEGREE, 0.0f), 0);
        }
    } else {
        {
            const ChainLink links[] = {
                {"L1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"L2", 0, 0.6f, 1.0f, 1.0f, "jnt_pelvis", 1.7f},
                {"L3", 1, 0.5f, 0.0f, 0.0f, "jnt_legL2", 2.0f},
                {"LF1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"LF2", 3, 0.8f, 1.0f, 1.0f, "jnt_legL1", 1.7f},
                {"LF3", 4, 0.3f, 0.0f, 0.0f, "jnt_legL2", 1.5f},
                {"B1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"B2", 6, 0.8f, 1.0f, 1.0f, "jnt_pelvis", 2.0f},
                {"B3", 7, 0.4f, 0.0f, 0.0f, "jnt_pelvis", 3.0f},
                {"R1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"R2", 9, 0.6f, 1.0f, 1.0f, "jnt_pelvis", 2.0f},
                {"R3", 10, 0.4f, 0.0f, 0.0f, "jnt_legR2", 2.0f},
                {"RF1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"RF2", 12, 0.8f, 1.0f, 1.0f, "jnt_legR1", 2.0f},
                {"RF3", 13, 0.3f, 0.0f, 0.0f, "jnt_legR2", 1.5f},
            };
            void *chains = player->model->chains;
            ModelChains_add(chains, 0,
                          chain(15, links, "jnt_mant", "jnt_spin1", (u128)makeVec(0.0f, -1.0f, 0.0f, 0.0f), chainUp(),
                                20.0f * DEGREE, 0.0f), 0);
        }
        {
            const ChainLink links[] = {
                {"L1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"L2", 0, 0.4f, 0.8f, 1.05f, 0, 0.0f},
                {"L3", 1, 0.2f, 0.0f, 0.0f, 0, 0.0f},
                {"R1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
                {"R2", 3, 0.4f, 0.6f, 1.0f, 0, 0.0f},
                {"R3", 4, 0.2f, 0.0f, 0.0f, 0, 0.0f},
            };
            void *chains = player->model->chains;
            ModelChains_add(chains, 1,
                          chain(6, links, "jnt_hair", "jnt_head", (u128)makeVec(0.0f, 2.0f, 0.0f, 0.0f), chainUp(),
                                15.0f * DEGREE, 0.0f), 0);
        }
    }
}

static inline Matrix rotationX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = (u128)makeVec(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = (u128)simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = (u128)simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 w = (u128)simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* scaling with its three factors apart; the constructor comes first. */
static inline Matrix scaling(f32 x, f32 y, f32 z)
{
    Matrix m;
    Vector v = (Vector)simd_Vector_make(x, y, z, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)vf0;
    return Matrix(m);
}

/* Puts the shield in front of the girl. Its size and its light pulse. */
void KnightShield::preDraw()
{
    GadgetModel *model = this->model;
    f32 width = size.value + fastSin(time * PI) * 0.1f;
    if (!knight->player->visible)
        width = 0.0f;
    Matrix turn = product(product(scaling(width, width, width), rotationX(-90.0f * DEGREE)), rotationY(-90.0f * DEGREE));
    Matrix place = product(*PlayerBody_getModelMatrix(knight->player), turn);
    place.row[3] = shieldPlace(knight->player);
    ModelNode_setMatrix(model, &place);
    f32 light = fastSin(time * 4.712389f) * 0.5f + 0.7f;
    Model_setTint(model->object, (u128)makeVec(1.0f, 1.0f, 1.0f, light), 0.5f);
}

inline KnightTornado::KnightTornado(KnightCostume *worn)
    : PlayerState(TORNADO.name, worn->player), knight(worn), step(&KnightTornado::begin), lastTurn(-1), time(0.0f)
{
}

PlayerState *KnightTornado_create(KnightCostume *knight)
{
    return new KnightTornado(knight);
}

/* It hits from frame 22 to 31, and from frame 34 on something else can follow. */
inline KnightSwing::KnightSwing(KnightCostume *worn) : SwingAction(STAND_SWING.name, worn->player), knight(worn)
{
    swing.brake = 0.6f;
    swing.power = costumeRow()->damageStand[0];
    swing.hitFrom = 22.0f;
    swing.hitTo = 31.0f;
    swing.hitPoints = theKnightSword->spheres.spheres;
    swing.voice = VOICE_LINE(45);
    swing.sound = 0;
    setTrail("fx_pl_knt_magic1", 17.0f, 22.0f, 0.2f);
    swing.nextAction = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
    swing.cancelFrame = 34.0f;
    swing.trailLine = &theKnightSword->trail[0].position;
    swing.noticeReach = 1;
}

/* Nobody calls this one. */
PlayerState *KnightSwing_create(KnightCostume *knight)
{
    return new KnightSwing(knight);
}

/* The first swing on the ground. The boy and the girl have different ones. */
PlayerState *KnightAction_createSwing(KnightCostume *knight)
{
    if (player_getCharacter() == 0)
        return new KnightSwing(knight);
    return new KnightGirlSwing(knight);
}

PlayerState *KnightSecondSwing_create(KnightCostume *knight)
{
    return new KnightSecondSwing(knight);
}

/* It hits from frame 9 to 24. */
inline KnightJumpSwing::KnightJumpSwing(KnightCostume *worn) : SwingAction(JUMP_SWING.name, worn->player), knight(worn)
{
    swing.power = costumeRow()->damageJump;
    swing.hitFrom = 9.0f;
    swing.hitTo = 24.0f;
    swing.hitPoints = theKnightSword->spheres.spheres;
    swing.voice = VOICE_LINE(45);
    swing.sound = "COM3_KF_Spilit_Release";
    setTrail("fx_pl_knt_magic1", 4.0f, 20.0f, 0.25f);
    swing.trailLine = &theKnightSword->trail[0].position;
    swing.noticeReach = 2;
}

PlayerState *KnightJumpSwing_create(KnightCostume *knight)
{
    return new KnightJumpSwing(knight);
}

/* It hits from frame 11 to 16. The player lies down again after it. */
inline KnightLyingSwing::KnightLyingSwing(KnightCostume *worn) : SwingAction(LYING_SWING.name, worn->player)
{
    KnightSword *sword = theKnightSword;
    swing.brake = 2.0f;
    swing.power = costumeRow()->damageCrouch;
    swing.hitFrom = 11.0f;
    swing.hitTo = 16.0f;
    swing.hitPoints = sword->spheres.spheres;
    swing.voice = VOICE_LINE(45);
    swing.sound = "COM3_KF_Spilit_Release";
    setTrail("fx_pl_knt_magic1", 10.0f, 13.0f, 0.17f);
    swing.flags = 1;
    swing.trailLine = &sword->trail[0].position;
    swing.noticeReach = 3;
}

PlayerState *KnightLyingSwing_create(KnightCostume *knight)
{
    return new KnightLyingSwing(knight);
}

/* The shield covers 135 degrees to each side of where the player looks. This is the cosine of that. A strong hit makes no
 * difference. */
f32 KnightCostume::getGuardLimit(s32 strong)
{
    return fastCos(135.0f * DEGREE);
}

/* The shield is up while the player stands, goes, runs, jumps, falls, lies or crawls, but not during an attack. */
u8 KnightCostume::isGuarding()
{
    s32 action = player->action;
    return action == ACTION_STAND || action == ACTION_SNEAK || action == ACTION_START_RUN || action == ACTION_RUN
        || action == ACTION_LIE || action == ACTION_CRAWL || action == ACTION_HIDE || action == ACTION_JUMP;
}

/* Does the shield stop this hit? It has to come from the front. While the player looks around it always does; `always`: the
 * player is blocking already. In the Japanese version looking around makes no difference. */
s32 KnightCostume::blocks(s32 strong, const Hit *hit, s32 always)
{
    u8 blocksAlready = always;
    PlayerBody *player = this->player;
    if (hit->power <= 0.0f)
        return false;
    Vector direction = (Vector)hit->direction;
    if (length(direction) > 0.0f) {
        Vector facing = (Vector)player->mover.facing;
        Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
        Vector against = subtract(zero, direction);
        against = normalize((Vector)withY((u128)against, 0.0f));
        f32 cosine = getX(dotVec(facing, against));
        if (cosine < getGuardLimit(strong))
            return false;
    }
    if (blocksAlready)
        return true;
#ifndef VERSION_SCPS_15096
    if (cameras_getCurrent() == scopeCamera_find())
        return true;
#endif
    if (player->stateFlags & STATE_NO_GADGET)
        return false;
    return isGuarding();
}

PlayerState *KnightGuard_create(KnightCostume *knight, s32 strong, u128 direction)
{
    return new KnightGuard(knight, strong, direction);
}

/* matching device: this one is not in the class, so that the table of the class KnightCatch and its other functions are in this
 * file and not in knight/catch.cpp. */
void KnightCatch::beginStrike()
{
    if (unknown_199)
        unknown_199 = false;
}

CostumeAction *KnightCostume_create(PlayerBody *player)
{
    return new KnightAction(player, new KnightCostume(player));
}
