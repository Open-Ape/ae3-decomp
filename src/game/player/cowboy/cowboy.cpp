/*
 * The costume of the cowboy: where the guns are, what the pistols aim at and when they fire, and what makes the attacks. The
 * attacks themselves are in the header, because the original had them inside the classes.
 *
 * This folder is compiled with -fno-regmove (build.flags), which the constructor of CowboyPowerShoot needs. Three small parts need other
 * options and are in cowboy_draw, cowboy_aim and cowboy_rifle.
 *
 * include/game/player/cowboy.h begins with a list of everything that the cowboy can do.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/cowboy.h"

struct StepColor {
    u128 value;                     /* red, green, blue and how strong, 0 to 1 */

    StepColor(f32 r, f32 g, f32 b, f32 strength) : value(makeVec(r, g, b, strength)) {}
};

struct ColorStep {
    StepColor color;
    s32 updates;                    /* how long; -1: this is the last one */
};

/* matching device: give the guard byte of the static table its address name. */
asm("D_00741B10 = _ZGVZ19getCowboyShotColorsE6colors");

/* Dark blue, light blue, then the normal colors: for two frames each. */
extern "C" const ColorStep *getCowboyShotColors()
{
    /* matching device: the label gives the table its address name. */
    static const ColorStep colors[3] asm("D_00741B20") = {
        {StepColor(0.0f, 0.0f, 0.2f, 0.3f), 2},
        {StepColor(0.0f, 0.5f, 1.0f, 0.2f), 2},
        {StepColor(1.0f, 1.0f, 1.0f, 0.0f), -1},
    };
    return colors;
}

/* A turn around the z axis and one around the x axis, as matrices. */
static inline Matrix rotationZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, s, 0.0f, 0.0f), y = simd_Vector_make(-s, c, 0.0f, 0.0f), z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

static inline Matrix rotationX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f), z = simd_Vector_make(0.0f, -s, c, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* matching device: the player is read before the model is handed on. */
static inline void putInHand(PlayerBody *player, GadgetModel *model, s32 joint)
{
    PlayerBody_putOnJoint(player, model, joint);
}

/* A point of a model in the world. */
static inline u128 pointOf(const Matrix &m, const u128 &point)
{
    Vector v = (Vector)point;
    Vector x = (Vector)m.row[0];
    Vector y = (Vector)m.row[1];
    Vector z = (Vector)m.row[2];
    Vector place = (Vector)m.row[3];
    Vector r = __builtin_mips5900_vmulbc(15, x, v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, y, v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, z, v, 4, r);
    return (u128)__builtin_mips5900_vmaddbc(15, r, place, v, 8, r);
}

/* The boy has a pistol in each hand and the rifle across his back, or the rifle in the right hand; the girl has a pistol in the right
 * hand and the rifle in the left one. Then the ends of the barrels: 4.5 units in front of the hand, with the rifle 7. */
void CowboyGuns::attach()
{
    PlayerBody *player = this->player;
    if (!player_getCharacter()) {
        if (!rifleInHand) {
            GadgetModel *pistol = model;
            putInHand(this->player, pistol, JOINT_RIGHT_HAND);
            putInHand(this->player, &leftPistol, JOINT_LEFT_HAND);
            Matrix turn = rotationZ(208.0f * DEGREE) * rotationX(90.0f * DEGREE);
            turn.row[3] = makeVec(-0.5f, -1.9f, 1.7f, 1.0f);
            Matrix onBack = *(const Matrix *)&player->joints[JOINT_BACK] * turn;
            ModelNode_setMatrix(&rifle, &onBack);
        } else {
            putInHand(this->player, &rifle, JOINT_RIGHT_HAND);
        }
    } else {
        GadgetModel *pistol = model;
        putInHand(this->player, pistol, JOINT_RIGHT_HAND);
        putInHand(this->player, &rifle, JOINT_LEFT_HAND);
    }
    GadgetModel *pistol = model;
    u128 end = makeVec(-4.5f, 0.0f, 1.0f, 1.0f);
    muzzles[MUZZLE_RIGHT].position = pointOf(*ModelNode_getMatrix(pistol), end);
    muzzles[MUZZLE_LEFT].position = pointOf(*ModelNode_getMatrix(&leftPistol), end);
    u128 rifleEnd = makeVec(-7.0f, 0.0f, 2.2f, 1.0f);
    muzzles[MUZZLE_RIFLE].position = pointOf(*ModelNode_getMatrix(&rifle), rifleEnd);
    ModelNode_preDraw(&leftPistol);
    ModelNode_preDraw(&rifle);
}

/* What the character has now. A gun that appears or disappears flashes. */
void CowboyGuns::setModelVisible(bool visible)
{
    /* matching device: the byte is extended once, into the register that is kept. */
    register s32 show asm("s4");
    asm("andi %0,$5,0xff" : "=r"(show));
    u8 used[3];
    s32 i;
    if (player_getCharacter() == 0) {
        if (rifleInHand) {
            used[0] = true;
            used[1] = false;
            used[2] = false;
        } else {
            used[0] = true;
            used[1] = true;
            used[2] = true;
        }
    } else {
        used[0] = true;
        used[1] = true;
        used[2] = false;
    }
    {
        GadgetModel *guns[3];
        GadgetModel *list[3] = {&rifle, model, &leftPistol};
        __builtin_memcpy(guns, list, sizeof(guns));
        for (i = 0; i < 3; i++) {
            GadgetModel *gun = guns[i];
            bool on = used[i] ? show != 0 : 0;
            if (ModelNode_isShown(gun) != on) {
                ModelNode_setShown(gun, on);
                gadget_playPopSound(gun);
            }
        }
    }
}

/* While a scene controls the player no shot is fired (not in the Japanese version). A hat that has fallen off is moved on. */
void CowboyCostume::update()
{
    AimList_update(&targets);
    updatesToRifle--;
#ifndef VERSION_SCPS_15096
    if (player->controlled)
        stopShooting();
#endif
    if (player_getCharacter() != 1)
        return;
    CowboyHat *hat = models.hat;
    if (hat->body)
        ModelHolder_runUpdate(hat);
}

extern const Name16 LYING_SHOOT = {"LyingShoot"};

extern "C" PlayerState *CowboyLyingShoot_create(CowboyCostume *cowboy)
{
    return new CowboyLyingShoot(cowboy);
}

/* toCatch: the shot catches a monkey. */
extern "C" PlayerState *CowboyPowerShoot_create(CowboyCostume *cowboy, u8 toCatch)
{
    return new CowboyPowerShoot(cowboy, toCatch);
}

/* The direction from one point to another, length 1. */
static inline u128 directionTo(u128 to, u128 from)
{
    Vector d, r;
    d = __builtin_mips5900_vsub(15, (Vector)to, (Vector)from, d);
    r = __builtin_mips5900_vmul(15, d, d, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 1));
    d = __builtin_mips5900_vmulf(15, d, inverse, d);
    return (u128)d;
}

/* As long as the right stick is pushed a shot is fired every 8.5 frames, by the boy from both hands in turn. It flies to one of up to
 * two enemies within 300 units, chosen at random, and the player looks there; without an enemy it flies straight on. */
void CowboyAction::updateShots()
{
    PlayerBody *player = this->body;
    if ((!(player->stateFlags & STATE_NO_GADGET) || sameNameAsWord(inner->name, LYING_SHOOT.name))
        && PlayerBody_hasInput(player, INPUT_AIM)) {
        CowboyCostume *cowboy = this->cowboy;
        if (--cowboy->updatesToShot == 0) {
            if (player_getCharacter() == 0 && cowboy->usesBothHands)
                cowboy->hand ^= 1;
            this->cowboy->findTargets(&this->cowboy->targets, SEARCH_SHOOTABLE, 2, true, 95.0f, 300.0f);
            u128 direction = this->cowboy->direction;
            const u128 *muzzle = &theCowboyGuns->muzzles[this->cowboy->hand].position;
            u128 from = *muzzle;
            AimList *list = &this->cowboy->targets;
            s32 count = this->cowboy->targets.count;
            if (count > 0) {
                Target *target = AimList_choose(list, 1);
                if (target) {
                    u128 to = target->aimPoint;
                    direction = directionTo(to, from);
                    PlayerBody_lookAt(player, to);
                    player->lookParts = 3;
                    player->lookHoldTime = PlayerBody_isInAir(player) ? 2.0f : 0.7f;
                }
            }
            fire(muzzle, direction);
            void *colors = this->body->model->node->color;
            boss_ColorFlash_start(colors, getCowboyShotColors(), 1.0f, 1.0f);
            this->cowboy->updatesToShot = updatesOf(8.499998f);
        }
    } else {
        this->cowboy->stopShooting();
        KEEP_LAST_CALL();
    }
}

extern "C" CostumeAction *CowboyCostume_create(PlayerBody *player)
{
    return new CowboyAction(player, new CowboyCostume(player));
}
