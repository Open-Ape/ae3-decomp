/*
 * The costume of the ninja: the sword, the two children that fight beside the player, the piece of wood, the cloth for gliding.
 * include/game/player/ninja.h says what the ninja can do and has the attacks.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/ninja.h"

/* A color for the model: red, green, blue, and how much of it is mixed in. */
struct StepColor {
    u128 value;

    StepColor(f32 r, f32 g, f32 b, f32 strength) { value = (u128)makeVec(r, g, b, strength); }
};

/* One step of a series of colors. */
struct ColorStep {
    StepColor color;
    s32 updates;                    /* how long; -1: this is the last one */
};

/* A child flashes white and blue when it starts to fly. */
static const ColorStep FLIGHT_COLORS[5] asm("D_00741DA0") = {
    {StepColor(1.0f, 1.0f, 1.0f, 0.5f), 10},
    {StepColor(0.3f, 0.2f, 1.0f, 0.6f), 30},
    {StepColor(0.4f, 0.2f, 1.0f, 0.4f), 30},
    {StepColor(0.1f, 0.05f, 1.0f, 0.3f), 15},
    {StepColor(1.0f, 1.0f, 1.0f, 0.0f), -1},
};

/* Names of bones and actions. */
extern const Name32 GRIP = {"jnt_grip"};
extern const Name32 SWORD_END = {"jnt_nmecha4"};
extern const Name32 RIGHT_HAND = {"jnt_handR"};
extern const Name32 SIGNAL = {"jnt_signal*"};
extern const Name16 LIE_SWING = {"LieSwing"};
extern const Name16 JUMP_SWING = {"JumpSwing"};
extern const Name16 BUSTER = {"Buster"};
extern const Name16 STAND_SWING = {"StandSwing"};
extern const Name16 WALL_RUNNING = {"WallRunning"};
extern const Name16 GLIDE = {"Glide"};
extern const Name16 FLYER_RISING = {"FlyerRising"};
extern const Name16 FLYER_FALLING = {"FlyerFalling"};

/* A vector as a position: its fourth number becomes 1. */
static inline u128 asPosition(const Vector &v)
{
    f32 one = 1.0f;
    VectorWords high;
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(one), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)v);
}

/* The same for 128 bits. */
static inline u128 withW(u128 v)
{
    VectorWords high;
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)v);
}

/* The matrix of a model. */
static inline void copyPlace(MatrixRows &to, const Animator *animator)
{
    /* matching device: row by row. */
    to.row[0] = (const u128 &)animator->matrix.row[0];
    to.row[1] = (const u128 &)animator->matrix.row[1];
    to.row[2] = (const u128 &)animator->matrix.row[2];
    to.row[3] = (const u128 &)animator->matrix.row[3];
}

/* The place of a bone, relative to the model. */
static inline u128 boneOffset(const Matrix *bones, s32 index)
{
    /* matching device: the base of the table is the first operand of the sum. */
    return ((const Matrix *)((u32)bones + ((u32)index << 6)))->row[3];
}

void NinjaSword::attach()
{
    GadgetModel *held = model;
    PlayerBody_putOnJoint(player, held, JOINT_RIGHT_HAND);
    placeBlade();
}

/* The two ends of the blade in the world. Each sphere has a radius of 9 units. */
void NinjaSword::placeBlade()
{
    Animator *animator = model->object->animator;
    Matrix *bones = Animator_getModelMtxArray(animator);
    MatrixRows world;
    copyPlace(world, animator);
    simd::Octaword name = GRIP.name;
    u128 grip = boneOffset(bones, Animator_findNode(animator, &name));
    name = SWORD_END.name;
    u128 end = boneOffset(bones, Animator_findNode(animator, &name));
    HitSphere *first = blade.spheres[0];
    first->center = asPosition(transform((const Matrix &)world, (Vector)grip));
    first->radius = 9.0f;
    HitSphere *second = blade.spheres[1];
    second->center = asPosition(transform((const Matrix &)world, (Vector)end));
    second->radius = 9.0f;
}

/* (0, 1, 0), the fourth number is 0. */
static inline u128 upVector()
{
    /* matching device: one operand of each step is read through a copy of vf0. */
    Vector base = vf0;
    Vector up;
    up = __builtin_mips5900_vsub(13, base, vf0, up);
    up = __builtin_mips5900_vaddbc(2, base, vf0, 8, up);
    return (u128)up;
}

/* matching device: the setup is filled in one place and copied to another before it is handed over. */
static inline ChainSetup makeChain(s32 count, const ChainLink *bones, const char *prefix, const char *root, u128 offset,
                                   u128 up, f32 maxAngle, f32 minWeight)
{
    ChainSetup setup;
    setup.count = count;
    setup.links = bones;
    setup.prefix = prefix;
    setup.root = root;
    setup.offset = offset;
    setup.up = up;
    setup.gain = maxAngle;
    setup.stretch = minWeight;
    ChainSetup result = setup;
    return result;
}

/* The muffler of the boy, or the ends of the girl's sash and her hair, begin to swing. */
void NinjaCostume::attachCloth()
{
    if (player_getCharacter() == 0) {
        const ChainLink bones[] = {
            {"1", -1, 1.0f, 0.95f, 1.0f, 0, 0.0f},
            {"2", 0, 0.3f, 0.85f, 1.0f, 0, 0.0f},
            {"3", 1, 0.2f, 0.8f, 1.05f, 0, 0.0f},
            {"4", 2, 0.15f, 0.925f, 1.05f, 0, 0.0f},
            {"5", 3, 0.1f, 0.95f, 1.1f, 0, 0.0f},
            {"6", 4, 0.07f, 0.0f, 0.0f, 0, 0.0f},
        };
        ModelParts *parts = (ModelParts *)player->model->chains;
        ModelChains_add(parts, 0, makeChain(6, bones, "jnt_muffler", "jnt_spin1", (u128)makeVec(0.0f, 3.0f, 6.0f, 0.0f),
                                          upVector(), 0.3490658f, 0.4f), 0);
    } else {
        const ChainLink bones[] = {
            {"L11", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
            {"L12", 0, 0.3f, 1.0f, 1.0f, 0, 0.0f},
            {"L13", 1, 0.25f, 0.9f, 1.1f, 0, 0.0f},
            {"L14", 2, 0.2f, 0.9f, 1.1f, 0, 0.0f},
            {"L0", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
            {"L1", 4, 0.5f, 0.9f, 1.2f, 0, 0.0f},
            {"R11", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
            {"R12", 6, 0.35f, 1.0f, 1.0f, 0, 0.0f},
            {"R13", 7, 0.2f, 0.9f, 1.1f, 0, 0.0f},
            {"R14", 8, 0.15f, 0.9f, 1.1f, 0, 0.0f},
            {"R0", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
            {"R1", 10, 0.6f, 0.9f, 1.2f, 0, 0.0f},
        };
        ModelParts *parts = (ModelParts *)player->model->chains;
        ModelChains_add(parts, 0, makeChain(12, bones, "jnt_obi", "jnt_spin1", (u128)makeVec(0.0f, -3.0f, 1.0f, 0.0f),
                                          upVector(), 2.0943947f, 0.0f), 0);
        PlayerCostume_addGirlsHair(this, 1);
    }
}

/* matching device: the compiler makes two copies of a constructor. In retail the first one has the code of the constructor of the
 * models inside, the second one calls it. That cannot be written as one constructor, so both copies are functions here, as with
 * Costume (costume_change.cpp). Nobody calls the first one. */
inline NinjaCostume::NinjaCostume(PlayerBody *owner, ListIsInside how)
    : Costume(owner, 1), models(how), disguised(false), childrenSent(false), swinging(false), wallUpdates(0)
{
}

inline NinjaCostume::NinjaCostume(PlayerBody *owner, ListIsCalled)
    : Costume(owner, 1), disguised(false), childrenSent(false), swinging(false), wallUpdates(0)
{
}

/* The rest of both: loads the model and makes the sword, the piece of wood and the cloth. The children are made later
 * (restoreChildren). matching device: a macro, because an inline function would keep the compiler from putting the constructors of
 * the three into it; `unused` stands for 32 bytes on the stack that nothing uses. */
#define MAKE_MODELS(costume, owner) \
    simd::Octaword file = NAME_FILE(COSTUME_NINJA, 0); \
    simd::Octaword copy = file; \
    (costume)->models.items[0] = (costume)->loadModel(&copy); \
    PlayerBody_setHold(owner, 0); \
    (costume)->gadgets.items[0] = new NinjaSword(owner); \
    simd::Octaword unused; \
    *((costume)->children + 0) = 0; \
    *((costume)->children + 1) = 0; \
    (costume)->models.items[1] = new NinjaLog(costume); \
    (costume)->models.items[2] = new NinjaCloth(costume); \
    (costume)->glideWait = 0.0f

extern "C" void NinjaCostume_construct_base(NinjaCostume *costume, PlayerBody *owner)
{
    new (costume) NinjaCostume(owner, ListIsInside());
    MAKE_MODELS(costume, owner);
}

extern "C" void NinjaCostume_construct(NinjaCostume *costume, PlayerBody *owner)
{
    new (costume) NinjaCostume(owner, ListIsCalled());
    MAKE_MODELS(costume, owner);
}

/* Takes a child away at once. */
inline void NinjaCostume::removeChild(s32 index)
{
    NinjaChildEntity *child = *(children + index);
    if (child) {
        if (child->model) {
            delete child->model;
            child->model = 0;
        }
        Entity_kill(child);
        *(children + index) = 0;
    }
}

/* Which children there are is kept in the saved state, for the next time the costume is put on. */
NinjaCostume::~NinjaCostume()
{
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        player_setChildAlive(1 << i, *(children + i) != 0);
        removeChild(i);
    }
}

/* Makes a child where the player is, unless it is there already. `follows`: without blinking first. `temporary`: for Buster, it
 * goes away afterwards. */
void NinjaCostume::createChild(s32 index, u8 follows, u8 temporary)
{
    u128 place = placeOf(player);
    if (!*(children + index)) {
        NinjaChildEntity *made = new NinjaChildEntity(this, index, place, follows);
        if (temporary)
            made->temporary = true;
        *(children + index) = made;
    }
}

/* Two numbers. matching device: the pair is made as a temporary and then copied. */
struct FloatPair {
    f32 value[2];
    FloatPair(f32 first, f32 second) { value[0] = first; value[1] = second; }
};

/* The place of a child: `distance` times 18 units away from the player, 45 degrees to the side (0 or 1) of where the player
 * looks. */
u128 NinjaCostume::getChildPlace(s32 side, f32 distance)
{
    FloatPair angles = ({ FloatPair made(-45.0f * DEGREE, 45.0f * DEGREE); made; });
    PlayerBody *player = this->player;
    f32 way = distance * 18.0f;
    Matrix turn = rotationY(angles.value[side]);
    Vector place = transformBy(turn.row[0], turn.row[1], turn.row[2], turn.row[3], (Vector)makeVec(0.0f, 0.0f, way, 1.0f));
    place = transformBy(player->mover.matrix.x, player->mover.matrix.y, player->mover.matrix.z, player->mover.matrix.position, place);
    return asPosition(place);
}

/* Both children start at the monkey that the search of Buster has found. Without one they fly 80 units ahead, or to the wall that is
 * in the way. A child that is missing is made for this one flight. */
void NinjaCostume::sendChildren()
{
    PlayerBody *player = this->player;
    for (s32 i = 0; i < NINJA_CHILDREN; i++)
        createChild(i, true, true);
    Vector from = (Vector)placeOf(player);
    Vector goal = add(from, scale((Vector)player->mover.facing, 80.0f));
    CatchList *targets = targetsOf(player);
    /* matching device: the goal gets its register before the start is calculated. */
    asm("" : "+j"(goal));
    Vector start = add(from, (Vector)makeVec(0.0f, 12.0f, 0.0f, 0.0f));
    (u8 &)childrenSent = true;
    LineHit hit((u128)start, (u128)goal, 0, 0, 0);
    if (hit.found)
        goal = (Vector)hit.point;
    if (targets->count) {
        Target *target = targets->items[targets->current];
        if (target) {
            AimTarget_refresh(target);
            goal = (Vector)target->position;
        }
    }
    sendPoint = (u128)goal;
}

/* The children come back. */
void NinjaCostume::recallChildren()
{
    childrenSent = false;
}

/* The monkey is caught: the children stay with it for 50.5 frames. */
void NinjaCostume::holdChildren()
{
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        if (*(children + i)) {
            Model_setContext((*(children + i))->model->model->object, 13);
            (*(children + i))->flightUpdates = updatesOf(50.499996f);
        }
    }
}

/* The point between the two children, while both of them fly to the monkey. Returns false otherwise. */
s32 NinjaCostume::getChildrenMiddle(u128 *point)
{
    u128 sum = 0;
    s32 count = 0;
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        NinjaChildEntity *child = *(children + i);
        if (child && child->mode == CHILD_FLIES) {
            f32 height = child->place.position.height.value;
            Vector place = (Vector)Vector_withHeight(child->place.position.flat.value, height);
            sum = (u128)__builtin_mips5900_vadd(15, (Vector)sum, place, place);
            count++;
        }
    }
    if (count >= NINJA_CHILDREN) {
        Vector middle = scale((Vector)sum, 0.5f);
        *point = asPosition(middle);
        return true;
    }
    return false;
}

/* The sword of a child is a line of 7 units from its right hand to the side. Each sphere has a radius of 5 units. */
/* rotationY and transform. matching device: with rows that are vectors, so that they can stay in registers. */
struct VectorRows {
    Vector row[4];
};
static inline VectorRows rotationOfVectors(f32 angle)
{
    VectorRows m;
    Matrix_construct((Matrix *)&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = makeVec(c, 0.0f, -s, 0.0f);
    s128 y = (s128)simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = (s128)simd_Vector_make(s, 0.0f, c, 0.0f);
    s128 w = (s128)simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = (Vector)x;
    m.row[1] = (Vector)y;
    m.row[2] = (Vector)z;
    m.row[3] = (Vector)w;
    VectorRows result;
    result.row[0] = m.row[0];
    result.row[1] = m.row[1];
    result.row[2] = m.row[2];
    result.row[3] = m.row[3];
    return result;
}
static inline Vector turnedBy(const VectorRows &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m.row[3], v, 8, r);
}

void NinjaChildEntity::placeBlade()
{
    Animator *animator = model->model->object->animator;
    Matrix *bones = Animator_getModelMtxArray(animator);
    MatrixRows world;
    copyPlace(world, animator);
    simd::Octaword name = RIGHT_HAND.name;
    u128 offset = boneOffset(bones, Animator_findNode(animator, &name));
    u128 hand = asPosition(transform((const Matrix &)world, (Vector)offset));
    f32 height = place.position.height.value;
    u128 middle = Vector_withHeight(place.position.flat.value, height);
    Vector away = subtract((Vector)hand, (Vector)middle);
    away = asVector(withY((u128)away, 0.0f));
    away = normalize(away);
    VectorRows turn = rotationOfVectors(-90.0f * DEGREE);
    f32 radius = 5.0f;
    away = scale(away, 7.0f);
    Vector end = add((Vector)hand, turnedBy(turn, away));
    HitSphere *first = blade.spheres[0];
    first->center = hand;
    first->radius = radius;
    blade.spheres[1]->center = (u128)end;
    blade.spheres[1]->radius = radius;
}

/* A matrix that makes something smaller or larger. */
static inline Matrix scaling(f32 factor)
{
    Matrix m;
    Vector v = (Vector)simd_Vector_make(factor, factor, factor, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)vf0;
    return Matrix(m);
}

/* The angle of another object, at once. matching device: a macro with this order of the fields; three of them are written through a
 * union, so that the compiler does not move the next read in front of them. */
#define COPY_TURN(track, other) \
    do { \
        f32 angle = (other).value; \
        ((Word &)(track).value).number = angle; \
        ((Word &)(track).duration).number = 0.0f; \
        (track).end = angle; \
        (track).start = angle; \
        ((Word &)(track).time).number = 0.0f; \
    } while (0)

/* Puts the model where the child is. It leans to the side as the player does. The lights for lost lives have the size 0. */
void NinjaChildEntity::preDraw()
{
    PlayerBody *player = costume->player;
    GadgetModel *body = model->model;
    if (!player->visible) {
        ModelNode_setShown(body, false);
#ifndef VERSION_SCPS_15096
        boss_ColorFlash_stop(model->model->colors);
#endif
        return;
    }
    bool visible = true;
    if (mode == CHILD_APPEARS)
        visible = (blinks + index) & 1;
    if (wait > 0)
        visible = false;
    ModelNode_setShown(body, visible);
    ModelNode_preDraw(body);
    Animator *animator = body->object->animator;
    Matrix *bones = Animator_getModelMtxArray(animator);
    bool changed = false;
    for (s32 i = 0; i < 3; ++i) {
        if (i < lives)
            continue;
        simd::Octaword name = SIGNAL.name;
        ((char *)&name)[10] = '1' + i;
        s32 bone = Animator_findNode(animator, &name);
        if (bone) {
            changed = true;
            bones[bone] = scaling(0.0f);
        }
    }
    if (changed)
        Animator_onModelMtxChanged(animator);
    COPY_TURN(place.tilt, player->mover.tilt);
    COPY_TURN(place.lean, player->mover.lean);
    Mover_makeMatrix(&place, 0);
    ModelNode_setMatrix(body, (const Matrix *)&place.matrix);
    placeBlade();
    (u128 &)position = where();
    Vector here = (Vector)Vector_withHeight(place.position.flat.value, place.position.height.value);
    Vector now = asVector(withY(place.position.flat.value, place.position.height.value));
    Vector way = asVector(withY(place.velocity.flat.value, place.velocity.height.value));
    middle = add(here, (Vector)makeVec(0.0f, 8.0f, 0.0f, 0.0f));
    Vector target = add(add(now, way), (Vector)makeVec(0.0f, 9.0f, 0.0f, 0.0f));
    collision_addSphere(4, (u128)target, 4.0f, this, index);
}

/* What is left of a number after whole periods are taken away. */
static inline f32 remainder(f32 x, f32 period) { return x - wholePart(x / period) * period; }

/* matching device: the zero is a named value, so that it stays the first operand of the maximum. */
static inline f32 notNegative(f32 value)
{
    f32 zero = 0.0f;
    return zero >? value;
}

/* The two children sway up and down by one unit, one up while the other one is down. */
void NinjaChildEntity::update()
{
    if (wait > 0) {
        --wait;
        return;
    }
    if (safeTime > 0.0f)
        safeTime = notNegative(safeTime - game_pictureTime);
    ModelNode_update(model->model);
    place.shift = (u128)makeVec(0.0f, fastSin(remainder(time + index, 2.0f) * PI), 0.0f, 0.0f);
    if (mode == CHILD_APPEARS) {
        if (blinks > 0 && --blinks == 0) {
            cameras_shake(0.2f, 1.0f, game_pictureTime * 12.0f, 0.0f);
            mode = CHILD_FOLLOWS;
        }
        followPlayer();
        copyMotion(false);
    }
    if (mode == CHILD_FOLLOWS) {
        if (costume->childrenSent) {
            /* It starts after 1 to 6 frames, 40 degrees to its side. */
            PlainMotionClip motion;
            PlainMotionPart part;
            MotionPart_constructBetweenFrames(&part, 1.0f, 18.0f, 18.0f);
            playerMotion_make(&motion, "run_s_01", &part);
            MotionPlayer_queueMotion(MotionPlayer_clearQueue(((ModelMotion *)model->model->entries)->layers), &motion, 5, 1.0f);
            boss_ColorFlash_start(model->model->colors, FLIGHT_COLORS, 1.0f, 1.0f);
            flightUpdates = roundedUpdates(Random_int(&gameRandom, 0, 6) + 1);
            Matrix turn = rotationY((index * 2 - 1) * (40.0f * DEGREE));
            u128 way = bits(transformBy(turn.row[0], turn.row[1], turn.row[2], turn.row[3], scale((Vector)costume->player->mover.facing, 2.0f)));
            way = withY(way, randomUpTo(2.0f));
            u128 flat = withY(way, 0.0f);
            f32 up = yOf(way);
            HOLD_TWEEN(place.velocity.flat, flat);
            HOLD_TWEEN(place.velocity.height, up);
            EffectNumber blur;
            simd::Octaword effect = Octaword_fromText("fx_pl_nin_blur2");
            u128 here = Vector_withHeight(place.position.flat.value, place.position.height.value);
            effects_playScaled(&blur, &effect, (VectorWords)here, (VectorWords)makeVec(3.0f, 3.0f, 3.0f, 0.0f));
            EffectAnchor *anchor = EffectHandle_following(&blur);
            anchor->unknown_04 = 0;
            anchor->frames = -1;
            EffectAnchor *again = EffectHandle_following(&blur);
            /* matching device: two empty statements keep the address before the state and the last store after it. */
            asm("" : "+r"(again));
            const u128 *point = (u128 *)&middle;
            asm("" : "+r"(again));
            mode = CHILD_FLIES;
            again->position = point;
        } else {
            followPlayer();
            copyMotion(false);
        }
    }
    s32 now = mode;
    if (now == CHILD_ATTACKS)
        attack();
    else if (now == CHILD_FLIES)
        fly();
    else if (now == CHILD_RETURNS)
        flyBack();
    Mover_update(&place);
    u128 step = withY(place.velocity.flat.value, place.velocity.height.value);
    place.position.flat.value = bits(add((Vector)place.position.flat.value, asVector(withY(step, 0.0f))));
    u128 ground = Vector_withHeight(place.position.flat.value, 0.0f);
    HOLD_TWEEN(place.position.flat, ground);
    f32 height = place.position.height.value + simd_getY(step);
    HOLD_TWEEN(place.position.height, height);
    time += game_pictureTime;
}

/* Gets 0.3 of the way nearer to its place beside the player in each update, so it lags behind a little. */
void NinjaChildEntity::followPlayer()
{
    /* matching device: the number is read after the distance is known. */
    NinjaCostume *owner = costume;
    register const s32 *number asm("a1") = &index;
    f32 distance = 1.2f;
    if (blinks <= 0)
        distance = 1.0f;
    asm("" : "+r"(number) : : "memory");
    u128 goal = owner->getChildPlace(*number, distance);
    u128 here = where();
    u128 next = bits(add((Vector)here, scale(subtract((Vector)goal, (Vector)here), 0.3f)));
    u128 flat = withY(next, 0.0f);
    HOLD_TWEEN(place.position.flat, flat);
    f32 height = simd_getY(next);
    HOLD_TWEEN(place.position.height, height);
    u128 none = withY(0, 0.0f);
    HOLD_TWEEN(place.velocity.flat, none);
    f32 up = simd_getY(0);
    HOLD_TWEEN(place.velocity.height, up);
    Heading_turnTo(&place.facing, (u128 &)costume->player->mover.facing, 600.0f * DEGREE);
}

/* Plays the motion of the player: when that one has just begun (`atOnce`: in any case). */
void NinjaChildEntity::copyMotion(u8 atOnce)
{
    ModelMotion *source = costume->player->model->node->motion;
    if (atOnce || motionFrames(source->layers->current->time) < 2.0f) {
        MotionTrack *played = source->layers->current;
        f32 rate = played->speed;
        s32 blendFrames = played->blendTotal;
        MotionPlayer_queueMotion(MotionPlayer_clearQueue(((ModelMotion *)model->model->entries)->layers), (PlainMotionClip *)played, blendFrames, rate);
        s32 repeats = source->layers->current->once;
        if (repeats > 0)
            ((MotionPlayer *)((ModelMotion *)model->model->entries)->layers)->newest->tracks[0].once = repeats;
    }
}

/* The player begins a swing: the child looks for an enemy up to 30 units away, on all sides. Without one it flies 22 units into the
 * direction of the swing, and farther if the player runs. */
void NinjaChildEntity::beginAttack(u128 direction)
{
    f32 range = 30.0f;
    f32 height = place.position.height.value;
    u128 here = Vector_withHeight(place.position.flat.value, height);
    SearchCone cone;
    cone.tip = here;
    cone.direction = direction;
    cone.range = range;
    cone.angle = 180.0f * DEGREE;
    cone.height = range;
    cone.kinds = SEARCH_SHOOTABLE;
    AimList_findTargets(&targets, &cone, 1, 1);
    Target *target = AimList_choose(&targets, 0);
    if (target) {
        goal = (Vector)target->position;
    } else {
        PlayerBody *player = costume->player;
        u128 velocity = withY(player->mover.velocity.flat.value, player->mover.velocity.height.value);
        f32 height = place.position.height.value;
        Vector start = (Vector)Vector_withHeight(place.position.flat.value, height);
        goal = add(add(start, scale((Vector)direction, 22.0f)), scale(scale((Vector)velocity, player->frameTime), 8.0f));
    }
    Vector way = asVector(withY(bits(subtract(goal, (Vector)here)), 0.0f));
    way = normalize(way);
    Heading_turnTo(&place.facing, (u128)way, 600.0f * DEGREE);
    mode = CHILD_ATTACKS;
}

/* Until the swing of the player is over. It stays 10 units away from its goal and at most 40 units from the player. */
void NinjaChildEntity::attack()
{
    if (!costume->swinging) {
        mode = CHILD_FOLLOWS;
    } else {
        Mover_steerTo(&place, (u128 &)goal, 0.8f, 0.5f);
        PointTween_keepAway(&place, (u128 &)goal, 10.0f);
        PointTween_keepWithin(&place, placeOf(costume->player), valueOf(40.0f));
    }
}

void NinjaChildEntity::fly()
{
    if (!costume->childrenSent) {
        mode = CHILD_RETURNS;
        return;
    }
    if (--flightUpdates == 0)
        cameras_shake(0.3f, 2.0f, 0.4f, 0.0f);
    else if (flightUpdates <= 0)
        flyToMonkey(0.92f, 1.0f);
}

/* 1 / sqrt(x) of a vector, and v * factor calculated in the register of `reused`.
 * matching device: the length and the direction share the register of the squared length. */
static inline f32 rootOf(Vector squared)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(squared));
    return __builtin_sqrtf(x);
}
static inline f32 inverseRoot(Vector squared) { return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, squared, 1)); }
static inline Vector scaleInto(Vector v, f32 factor, Vector reused) { return __builtin_mips5900_vmulf(15, v, factor, reused); }

/* Steers to the monkey, but not farther than 35 units away from the point to which it was sent. The two numbers: how much of its
 * velocity it keeps, and how much it gets towards the goal, units per update. */
void NinjaChildEntity::flyToMonkey(f32 keep, f32 push)
{
    CatchList *targets = targetsOf(costume->player);
    u128 start = costume->sendPoint;
    if (targets->count > 0) {
        Target *target = targets->items[targets->current];
        goal = add((Vector)target->position, (Vector)makeVec(0.0f, -3.0f, 0.0f, 0.0f));
        Vector way = subtract(goal, (Vector)start);
        register Vector squared asm("vf2") = dotVec(way, way);
        __asm__("" : "+j"(squared));
        f32 limit = 35.0f;
        if (rootOf(squared) > limit) {
            squared = scaleInto(way, inverseRoot(squared), squared);
            __asm__("" : "+j"(squared));
            register Vector step asm("vf1") = scale(squared, limit);
            __asm__("" : "+j"(step));
            goal = add((Vector)start, step);
        }
    } else {
        (u128 &)goal = start;
    }
    Mover_steerTo(&place, (u128 &)goal, keep, valueOf(push));
}

/* Back to the player. A child that was made for Buster goes away; the others follow the player again when they are nearer than 8
 * units. */
void NinjaChildEntity::flyBack()
{
    if (--flightUpdates > 0) {
        flyToMonkey(valueOf(0.95f), 0.9f);
    } else if (temporary) {
        costume->removeChild(index);
    } else {
        u128 goal = costume->getChildPlace(index, 1.0f);
        Mover_steerTo(&place, goal, 0.95f, 0.95f);
        Model_setContext(model->model->object, 10);
        if (length(subtract((Vector)goal, (Vector)where())) < 8.0f)
            mode = CHILD_FOLLOWS;
    }
}

/* Something hits the child. The third hit is its end; after the others it blinks and is safe for 1.5 seconds. While it flies to a
 * monkey nothing can hurt it. */
s32 NinjaChildEntity::onHit(Entity *source, s32, const Hit *hit)
{
    if (!source || source == this || source->kind == ENTITY_PLAYER || mode == CHILD_FLIES || safeTime > 0.0f
        || hit->power == 0.0f)
        return 0;
    EffectNumber effect;
    u128 head = bits(add((Vector)where(), (Vector)makeVec(0.0f, 10.0f, 0.0f, 0.0f)));
    u128 between = bits(scale(add((Vector)head, (const Vector &)source->position), 0.5f));
    u128 direction = bits(normalize(subtract((Vector)head, (Vector)between)));
    f32 size = randomRange(1.0f, 1.2f);
    {
        simd::Octaword name = Octaword_fromText("fx_pl_com_Damage1");
        startEffect(&effect, &name, between, makeVec(size, size, size, 0.0f), direction);
    }
    PlayerEffects_playSoundAtBody(&costume->player->effects, "COM2_Damage_PC_S");
    if (--lives <= 0) {
        costume->removeChild(index);
        PlayerEffects_playSoundAtBody(&costume->player->effects, "COM3_MJ_Damage");
        simd::Octaword name = Octaword_fromText("fx_pl_nin_smoke1");
        effects_playAt(&effect, &name, bits(add((Vector)Vector_withHeight(place.position.flat.value, place.position.height.value),
                                                (Vector)makeVec(0.0f, 10.0f, 0.0f, 0.0f))));
        return 1;
    }
    safeTime = 1.5f;
    GadgetModel *body = model->model;
    void *colors = body->colors;
    body->blinkTime = 1.5f;
    body->blinkOn = 2.0f;
    body->blinkPeriod = 4.0f;
    boss_ColorFlash_start(colors, colorFlash_getDamageKeys(), 1.0f, 1.0f);
    return 1;
}

/* Draws the cloth, and the piece of wood in place of the player. */
void NinjaCostume::preDraw()
{
    PlayerBody *player = this->player;
    cloth()->draw();
    if (disguised) {
        ModelHolder_runPreDraw(log());
        ModelHolder_setShown((ModelHolder *)player->model, false);
    }
}

void NinjaCostume::update()
{
    cloth()->animate();
    updateDisguise();
    if (disguised) {
        NinjaLog *wood = log();
        ModelHolder_runUpdate(wood);
        FallingBody_shift(wood->body, player->carriedBy);
    }
}

/* A hiding ninja looks like a piece of wood: when the player begins to hide, the wood jumps out of a cloud of smoke. */
void NinjaCostume::updateDisguise()
{
    PlayerBody *player = this->player;
    if (player->action == ACTION_HIDE && !player->controlled) {
        if (!disguised) {
            ModelHolder_setShown((ModelHolder *)player->model, false);
            NinjaLog *wood = log();
            ModelHolder_setShown(wood, true);
            ModelHolder_addMover(wood);
#ifdef VERSION_SCPS_15096
            costumeOf(player)->showWeapon(false);
#else
            PlayerBody_hideGadget(player);
#endif
            BodyPlace *place = FallingBody_getPath(wood->body);
            u128 point = withY(place->ground, place->height);
            EffectNumber smoke;
            simd::Octaword name = Octaword_fromText("fx_pl_nin_smoke1");
            effects_playAt(&smoke, &name, withW(point));
            cameras_shake(0.25f, 2.0f, 0.65f, 0.0f);
            PlayerEffects_playSound(&player->effects, "COM3_MJ_Damage");
            disguised = true;
        }
    } else if (disguised) {
        NinjaLog *wood = log();
        ModelHolder_removeMover(wood);
        ModelHolder_setShown(wood, false);
        ModelHolder_setShown(models.items[0], true);
#ifdef VERSION_SCPS_15096
        costumeOf(player)->showWeapon(true);
#else
        PlayerBody_showGadget(player);
#endif
        PlayerEffects_playSound(&player->effects, "COM3_Split_Lost");
        disguised = false;
    }
}

static inline s32 isWallForNinja(const LineHit *hit) { return hit->found && (WallHit_getFlags(hit) & WALL_FOR_NINJA) != 0; }

/* A wall that the ninja can run along: up to 9 units ahead of the player's waist. Once there is one, only that it is still there is
 * tested. */
void NinjaCostume::findWall()
{
    PlayerBody *player = this->player;
    LineHit ahead;
    Vector point, normal;
    s32 found;
    if (wallUpdates <= 0) {
        Vector direction = PlayerBody_getFlatDirection(player);
        Vector from = add((Vector)player->joints[JOINT_WAIST].position, scale(direction, 3.0f));
        Vector to = add(from, scale(direction, 6.0f));
        LineHit_constructThick(&ahead, (u128)from, (u128)to, 0, 0, 0, 6.0f);
        found = isWallForNinja(&ahead);
        point = (Vector &)ahead.point;
        normal = (Vector &)ahead.normal;
    } else {
        LineHit beside;
        Vector here = (Vector)placeOf(player);
        LineHit_construct(&beside, bits(add(here, scale((Vector)wallNormal, 8.0f))), bits(subtract(here, scale((Vector)wallNormal, 7.0f))),
                      0, 0, 0);
        found = isWallForNinja(&beside);
        point = (Vector &)beside.point;
        normal = (Vector &)beside.normal;
    }
    if (found) {
        wallNormal = (u128)normal;
        wallPoint = bits(add(point, scale(normal, 2.0f)));
        wallUpdates = updatesOf(2.4999988f);
    } else {
        wallUpdates--;
    }
}

/* A new swing begins: what the children hit now counts as a new blow, each of them its own. */
void NinjaCostume::beginChildHits()
{
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        NinjaChildEntity *child = *(children + i);
        if (child) {
            s64 serial = D_006A2F28++;
            child->serial = serial;
        }
    }
}

namespace {

/* The blow of a child. It does not stop the motion of the player. */
struct NinjaChildHit : GadgetHit {
    NinjaChildHit(PlayerBody *player, s64 serial, f32 power, const FrameRange *span, HitSphere *from, HitSphere *to)
        : GadgetHit(player, serial, power, span, from, to)
    {
    }
    virtual void onHit(s32 result) { PlayerBody_startHitStop(player, 0); }
    virtual void hitBack(u128 point, u128 normal, s32 surface) {}
};

}

/* The children hit with damage_sp3 while the motion of the player is between two frames. */
void NinjaCostume::hitWithChildren(f32 from, f32 to)
{
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        NinjaChildEntity *child = *(children + i);
        if (child) {
            FrameRange span;
            FrameRange_construct(&span, from, to);
            HitList_add(D_00697CF8, new NinjaChildHit(child->costume->player, child->serial,
                                                       costumeRow()->damageSpecial[2], &span, child->blade.spheres[0],
                                                       child->blade.spheres[1]));
        }
    }
}

PlayerState *NinjaStandSwing_create(NinjaCostume *ninja)
{
    return new NinjaStandSwing(ninja);
}

PlayerState *NinjaLieSwing_create(NinjaCostume *ninja)
{
    return new NinjaLieSwing(ninja);
}

PlayerState *NinjaJumpSwing_create(NinjaCostume *ninja)
{
    return new NinjaJumpSwing(ninja);
}

PlayerState *NinjaWallRun_create(NinjaCostume *ninja)
{
    return new NinjaWallRun(ninja);
}

/* A matrix that stretches along the three axes. matching device: the rows are made in this order, the first one from a copy. */
static inline Matrix scaling(u128 size)
{
    Matrix m;
    Vector v = (Vector)size;
    Vector z = __builtin_mips5900_vsub(11, v, v, v);
    Vector x = __builtin_mips5900_vmove(15, v, v);
    x = __builtin_mips5900_vsub(14, v, v, x);
    m.row[0] = (u128)x;
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)z;
    m.row[3] = (u128)vf0;
    return Matrix(m);
}

/* withY and asPosition. matching device: the register t5 stays free, and `keep` gets one more use. */
static inline u128 withYFree(u128 v, f32 y)
{
    VectorWords low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v) : "$13");
    VectorHalves high = __builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)v);
    return (u128)__builtin_mips5900_pcpyld(high, (VectorHalves)low);
}
static inline u128 asPositionFree(u128 v, f32 one, u128 keep)
{
    VectorWords high;
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(one), "r"(v), "j"(keep) : "$13");
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)v);
}

/* Puts the cloth above the player, if it has a size. */
void NinjaCloth::draw()
{
    u128 size = withY(place.scale.flat.value, place.scale.height.value);
    bool visible = length((Vector)size) > 0.0f;
    if (visible) {
        ModelNode_setShown(model, visible);
        Matrix local = scaling(withY(place.scale.flat.value, place.scale.height.value));
        local.row[3] = asPositionFree(withYFree(place.offset.flat.value, place.offset.height.value), 1.0f, local.row[2]);
        /* matching device: the third row is stored first. */
        asm("" : "=m"(local.row[2]) : "m"(local.row[2]));
        Matrix world = product((&costume->player->mover)->matrix, local);
        ModelNode_setMatrix(model, &world);
        ModelNode_preDraw(model);
    }
}

void NinjaCloth::animate()
{
    ModelNode_update(model);
    Mover_update(&place);
}

PlayerState *NinjaBuster_create(NinjaCostume *ninja)
{
    return new NinjaBuster(ninja);
}

s32 countNinjaChildren(MainPlayerInterface *link)
{
    if (player_getCostume() != COSTUME_NINJA)
        return 0;
    return countChildren((NinjaCostume *)costumeOf(link->player->body));
}

/* A point 10 units above the child with this number, counted among those that are there. 0 without one. */
u128 getNinjaChildPoint(MainPlayerInterface *link, s32 number)
{
    if (player_getCostume() == COSTUME_NINJA) {
        NinjaCostume *ninja = (NinjaCostume *)costumeOf(link->player->body);
        NinjaChildEntity **next = ninja->children;
        for (s32 i = 0; i < NINJA_CHILDREN; i++) {
            NinjaChildEntity *child = *next++;
            if (child) {
                if (number != 0) {
                    --number;
                    continue;
                }
                return bits(add((Vector)child->where(), (Vector)makeVecHighFirst(0.0f, 10.0f, 0.0f, 0.0f)));
            }
        }
    }
    return 0;
}

static inline f32 distanceTo(NinjaChildEntity *child, u128 point)
{
    return length(subtract((Vector)child->where(), (Vector)point));
}

/* The child that is nearest to `point`: `found` becomes a point 10 units above it. Returns false without a child. */
s32 findNinjaChild(MainPlayerInterface *link, u128 point, u128 *result)
{
    s32 worn = player_getCostume();
    /* matching device: register pins, and three empty asm statements that keep the order of the first loads and of the loop. */
    register s32 found asm("t3") = false;
    if (worn == COSTUME_NINJA) {
        Player *part = link->player;
        register s32 i asm("t2") = 0;
        register s32 none asm("t4") = -1;
        asm("" : "+r"(none) : "r"(part));
        s32 best = none;
        asm("" : "+r"(part) : "r"(i), "r"(best));
        NinjaCostume *ninja = (NinjaCostume *)part->body.p->costume;
        NinjaChildEntity **next = ninja->children;
        do {
            NinjaChildEntity *child = *next;
            if (child && (best < 0 || distanceTo(child, point) < distanceTo(ninja->children[best], point)))
                best = i;
            i++;
            asm("" : "+r"(next) : "r"(i));
            next++;
        } while (i < NINJA_CHILDREN);
        found = false;
        if (best >= 0) {
            found = true;
            *result = bits(add((Vector)ninja->children[best]->where(), (Vector)makeVec(0.0f, 10.0f, 0.0f, 0.0f)));
        }
    }
    return found;
}

CostumeAction *NinjaCostume_create(PlayerBody *player)
{
    return new NinjaAction(player, new NinjaCostume(player));
}
