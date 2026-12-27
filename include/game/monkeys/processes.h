#ifndef GAME_MONKEYS_PROCESSES_H
#define GAME_MONKEYS_PROCESSES_H

#include "game/monkeys/monkey.h"

struct Curve;

/*
 * All processes of the monkeys (process.h says what a process is), by the source files that define them. The classes stand in
 * these files; everybody else makes the processes with the functions here.
 *
 * init, idle and escape are path sequences for the three occasions, 0 for none.
 */
namespace monkey {

struct Route;

extern "C" {

/* actions.cpp: small things that others are made of */

/* Plays a motion once. rate 1 is as it was made; the first start seconds are left out. */
Process *monkeyProcess_createMotion(Body *body, const simd::Octaword &motion, f32 rate, f32 start);
/* Stops from a run (brake_anim). */
Process *monkeyProcess_createBrake(Body *body);
/* Turns to a direction; runs: with the motions for turning in a run. */
Process *monkeyProcess_createTurn(Body *body, simd::Vector direction, u8 runs);
/* Jumps to a place, as the row of monkeyjump.exdb says. */
Process *monkeyProcess_createJump(Body *body, simd::Vector target, const JumpConfig *config);
/* Goes to a place: straight on, along a curve, or over a gap to another triangle of the mesh. */
Process *monkeyProcess_createStraight(Body *body, simd::Vector target, u8 runs);
Process *monkeyProcess_createCurve(Body *body, const Curve *curve, u8 goesOn, u8 runs);
Process *monkeyProcess_createHop(Body *body, simd::Vector target, u16 **triangle, u8 runs);
/* Falls over: "ape_nrm_tumazuki_b", or with another motion after a parry. */
Process *monkeyProcess_createSlip(Body *body);
Process *monkeyProcess_createStumble(Body *body, const simd::Octaword &motion);

/* actions.cpp: blows, each with a row of monkeyattack.exdb; counter: it answers a blow of the player */
Process *monkeyProcess_createMelee(Body *body, const AttackConfig *config, bool counter);
Process *monkeyProcess_createBlow(Body *body, const AttackConfig *config);
Process *monkeyProcess_createNet(Body *body, const AttackConfig *config);
Process *monkeyProcess_createSpinAttack(Body *body, const AttackConfig *config);
Process *monkeyProcess_createBerserk(Body *body, const AttackConfig *config, bool counter);
/* Leaps about, with a row of monkeyjump.exdb. */
Process *monkeyProcess_createLeap(Body *body, const JumpConfig *config);

/* actions.cpp: first processes */

/* How the normal process begins. */
enum NormalStart {
    NORMAL_WAITS = 0,       /* with the sequence init, then it waits */
    NORMAL_FLEES = 1,
    NORMAL_FLEES_AT_ONCE = 2,
    NORMAL_SURPRISED = 3,
    NORMAL_HURT = 4
};
Process *monkeyProcess_createNormal(Body *body, PathSequence *init, PathSequence *idle, PathSequence *escape, s32 start);
/* Does nothing at all; also for a name that the game does not know. */
Process *monkeyProcess_createNothing(Body *body);
Process *monkeyProcess_createBlowup(Body *body, PathSequence *idle, PathSequence *escape, bool stunned);
/* Hides in something: cover is the text behind "covered" in the name. */
Process *monkeyProcess_createCovered(Body *body, const simd::Octaword &cover, PathSequence *init, PathSequence *idle,
                                     PathSequence *escape);
Process *monkeyProcess_createTrigger(Body *body, PathSequence *init, PathSequence *idle, PathSequence *escape);
Process *monkeyProcess_createCity(Body *body, PathSequence *init, PathSequence *idle, PathSequence *escape);
Process *monkeyProcess_createBailout(Body *body, PathSequence *init, PathSequence *idle, PathSequence *escape, bool flees);
Process *monkeyProcess_createCursed(Body *body, PathSequence *init);
Process *monkeyProcess_createSanta(Body *body, PathSequence *init, PathSequence *idle, PathSequence *escape);
Process *monkeyProcess_createCaptain(Body *body);
Process *monkeyProcess_createRope(Body *body, bool second, PathSequence *init, PathSequence *idle, PathSequence *escape);
Process *monkeyProcess_createMonster(Body *body, PathSequence *idle);

/* dance_walk.cpp */
Process *monkeyProcess_createDanceWait(Body *body, PathSequence *init, PathSequence *escape);

/* model.cpp: flies round the player with a jet and fires; model is "cyborg", "ratchet" or "pepotron" */
Process *monkeyProcess_createHover(Body *body, const simd::Octaword &model, const simd::Octaword &weapon);

/* attack.cpp */
Process *monkeyProcess_createFlame(Body *body, const WeaponConfig *config);

/* look_at.cpp */
Process *monkeyProcess_createFlying(Body *body, PathSequence *init, PathSequence *idle, PathSequence *escape);

/* guard.cpp */
Process *monkeyProcess_createSpinGuard(Body *body, const GuardConfig *config);
/* type is "shield" or "spinparry". */
Process *monkeyProcess_createGuard(Body *body, const simd::Octaword &type, const GuardConfig *config);
Process *monkeyProcess_createOutlaw(Body *body, PathSequence *init, PathSequence *idle);
Process *monkeyProcess_createSticker(Body *body, PathSequence *init, PathSequence *escape);
Process *monkeyProcess_createHanger(Body *body, PathSequence *init, PathSequence *escape);
Process *monkeyProcess_createAirborne(Body *body, PathSequence *init);

/* steal_gadget.cpp: the monkeys of Mesal Gear Solid */
Process *monkeyProcess_createMgs(Body *body, PathSequence *idle);
Process *monkeyProcess_createMgsSupport(Body *body);
Process *monkeyProcess_createMgsRider(Body *body, PathSequence *idle, PathSequence *escape);
Process *monkeyProcess_createMgsBlowup(Body *body, PathSequence *idle);
Process *monkeyProcess_createMgsOcelot(Body *body, PathSequence *init);

/* senses.cpp: follows a path sequence until a trigger is set (byTrigger) or it is hit; then it lives on as a normal monkey,
 * or is blown away (blowup) */
Process *monkeyProcess_createPathSequence(Body *body, s32 byTrigger, bool blowup, PathSequence *init, PathSequence *idle,
                                          PathSequence *escape);

/* ride_and_hide.cpp */
Process *monkeyProcess_createShovel(Body *body, PathSequence *idle, PathSequence *escape);

/* profile.cpp: along a route over the mesh; see walk.h */
Process *monkeyProcess_createWalk(Body *body, Route *route, u8 runs);
Process *monkeyProcess_createWalkTo(Body *body, Route *route, simd::Vector goal, u8 runs);

/* profile.cpp: weapons, each with a row of monkeyweapon.exdb */
Process *monkeyProcess_createShoot(Body *body, const WeaponConfig *config);
Process *monkeyProcess_createParalyzer(Body *body, const WeaponConfig *config);
Process *monkeyProcess_createMachineGun(Body *body, const WeaponConfig *config);
Process *monkeyProcess_createGrenade(Body *body, const WeaponConfig *config);
Process *monkeyProcess_createStone(Body *body, const WeaponConfig *config);
Process *monkeyProcess_createMissile(Body *body, const WeaponConfig *config);
Process *monkeyProcess_createBanana(Body *body, const WeaponConfig *config);

}

}

#endif
