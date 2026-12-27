/*
 * The Sky Flyer. The gadget itself and what makes its objects: include/game/gadgets/flyer.h has the classes and the functions
 * that the original had inside them, among them the whole flight. docs/game/gadgets/flyer.md describes the flight.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/flyer.h"
#include "m2c_ee_packed.h"

/* The flyer is taken into the hand: the propeller is small and turns with 30 degrees per frame until it runs down. */
void Flyer::onSelect()
{
    PlayerBody *owner = player;
    turn = 30.0f * DEGREE;
    size = 0.2f;
    wantedSize = 0.2f;
    angle = 0.0f;
    PlayerBody_setHold(owner, 0);
}

/* The flyer is put away: its sound ends. */
void Flyer::onDeselect()
{
    PlayerEffects_stopLoop(&player->effects, 0);
}

static const Name32 PROPELLER = {"jnt_prop2"};

/* Puts the flyer into the hand and gives the propeller its angle and size, before it is drawn. Notes where the propeller is in
 * the world, for its effect. */
void Flyer::attach()
{
    /* matching device: keep one live across the calls that look for the bone. */
    register f32 one asm("$f23") = 1.0f;
    PlayerBody *owner = player;
    PlayerBody_putOnJoint(owner, model, JOINT_RIGHT_HAND);
    Animator *animator = model->object->animator;
    const VectorWords *name = (const VectorWords *)PROPELLER.text;
    /* matching device: the name goes through these two registers, and is stored after the argument of the next call is set. */
    register VectorWords low asm("t7") = name[0];
    register VectorWords high asm("t5") = name[1];
    register Animator *argument asm("a0") = animator;
    simd::Octaword bone;
    asm("" : "=m"(bone) : "r"(argument));
    bone.lo = (u128)low;
    bone.hi = (u128)high;
    Matrix *local = Animator_getLocalMtxArray(argument);
    s32 index = Animator_findNode(animator, &bone);

    Vector factors = (Vector)m2c_ee_vec4_bits(0.7f, one, one, 0.0f);
    Vector stretch = scale(factors, size);
    Matrix turned = rotationY(-angle) * scaling((s128)stretch);
    Matrix *joint = (Matrix *)((u32)local + ((u32)index << 6));
    turned.row[3] = joint->row[3];
    *joint = turned;
    Animator_onLocalMtxChanged(animator);

    Matrix hand = *(Matrix *)&owner->joints[JOINT_RIGHT_HAND];
    Matrix *joints = Animator_getModelMtxArray(animator);
    Matrix world = hand * *(Matrix *)((u32)joints + ((u32)index << 6));
    position = world.row[3];
    direction = world.row[0];
    Vector effectFactors = (Vector)m2c_ee_vec4_bits(1.0f, 1.95f, 1.0f, 0.0f);
    effectSize = scale(effectFactors, size);
}

/* Turns the propeller: 2 degrees per frame faster while a state of the player spins it and the stick is held, else 0.8 slower.
 * Its size goes to wantedSize by a fifth of the way per frame. */
void Flyer::onUpdate()
{
    PlayerBody *owner = player;
    f32 change;
    if (spins && PlayerBody_getRightLength(owner) > 0.0f)
        change = 2.0f * DEGREE;
    else
        change = -0.8f * DEGREE;
    f32 now = lesser(greater(turn + change, 0.0f), flyerFastestTurn);
    f32 next = angle + now;
    turn = now;
    angle = next - wholePart(next / (2.0f * PI)) * (2.0f * PI);
    if (!spins)
        wantedSize = 0.2f;
    f32 current = size;
    spins = false;
    size = current + (wantedSize - current) * 0.2f;
}

/* start is a FlyerStart. */
FlyerRising *FlyerRising_create(PlayerBody *player, s32 start)
{
    return new FlyerRising(player, start);
}

FlyerFalling *FlyerFalling_create(PlayerBody *player, s32 start)
{
    return new FlyerFalling(player, start);
}

/* Keeps the player within about 180 units of the take-off, along the ground (the setting is called flyerHeight2, but it is a
 * distance): in the last eighth of the way the speed is multiplied by less and less in each frame, by 0.3 at the end and beyond
 * it. Also turns the player to where the left stick points, by up to 240 degrees per second. Called in every frame of
 * FlyerRising and FlyerFalling. */
void flyer_stayInRange(PlayerBody *player)
{
    u128 place = placeOf(player);
    Vector way = subtract((Vector)place, (Vector)player->takeOffPosition);
    u128 flat = withY((u128)way, 0.0f);
    f32 distance = length((Vector)flat);
    f32 range = playerSettings->flyerHeight2;
    if (range * 0.75f < distance) {
        f32 left = (range - distance) / (range * 0.25f) * 2.0f;
        PlayerBody_slowDown(player, lesser(greater(left, 0.3f), 1.0f));
    }
    PlayerBody_turnToLeft(player, 240.0f * DEGREE);
    playerCamera_findInterface()->virtual_1C(0);
}

/* The player's clothes make their flyer. */
Flyer *Flyer_create(PlayerBody *player)
{
    return new Flyer(player);
}

/* What the player does when the flyer is in the hand: on the ground the flight begins as soon as the right stick is moved far
 * enough, in the air after three turns of it. Else nothing (0). Not while the player lies. */
PlayerState *flyer_createAction(const PlayerState *state)
{
    PlayerBody *player = state->body;
    PlayerState *flight = 0;
    if (!player->lying) {
        bool wanted;
        if (PlayerBody_isInAir(player))
            wanted = rightTurns(player->sticks) >= 3;
        else
            wanted = PlayerBody_getRightLength(player) > 0.7f;
        if (wanted)
            flight = new FlyerAction(player);
    }
    return flight;
}

/* The compiler makes two such functions for the variables of a file that need code to get their first value. Written out by
 * hand here: what our compiler makes of flyerFastestTurn differs in the test at the start. */
void flyer_initializeVariables(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0)
        flyerFastestTurn = 30.0f * DEGREE;
}

void flyer_initialize()
{
    flyer_initializeVariables(1, 0xFFFF);
}
