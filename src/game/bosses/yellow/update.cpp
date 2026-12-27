/*
 * What the yellow boss does in every frame; a part of ../yellow.cpp.
 *
 * matching device: --param max-pending-list-length=2 in build.flags of this folder. With it the compiler puts the numbers of
 * the two axes behind the comparisons with the height and the x of the player.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/yellow_local.h"

/* Moves him after a hit, runs the function of his state and changes the camera when the player is down on the floor
 * again after the attack janet. */
void boss_Yellow::doUpdate()
{
    if (ball)
        boss_Puppet_update(ball);
    boss_HitReaction_report(&reaction, this);
    boss_PlayerEnergy_watch(&playerEnergy, this);
    janetTime += frameTime;
    if (boss_Yellow_isInArena(this)) {
        Vec place = floats(bits(origin));
        bits(origin) = asBits(add(place, floats(push.step)));
    }
    if (showsPalm) {
        /* the palm: a ball 10 units before him, 15 units high */
        Vec before = floats(bits(direction));
        f32 distance;
        /* matching device: one register holds the number for the multiplication and for the call */
        asm("" : "=r"(distance) : "0"(10.0f));
        before = __builtin_mips5900_vmulbc(15, before, __builtin_mips5900_vpromotef(distance), 1, before);
        Vec place = add(floats(bits(origin)), before);
        s128 xy = m2c_ee_ppacw_bits(15.0f, 0.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
        boss_ShapeList_addSphere(&shapes, 4, asBits(add(place, floats((u128)m2c_ee_ppacw(zw, xy)))), this, -1, distance);
    }
    switch (bossState) {
    case YELLOW_PREPARING:
        break;
    case YELLOW_CHOOSE:
        if (activeStep() == 0)
            boss_Yellow_chooseNextState(this);
        break;
    case YELLOW_WAIT: boss_Yellow_stateWait(this); break;
    case YELLOW_MOVE: boss_Yellow_stateMove(this); break;
    case YELLOW_JUMP: boss_Yellow_stateJump(this); break;
    case YELLOW_KABUKI_STEP: boss_Yellow_stateKabukiStep(this); break;
    case YELLOW_HARITE: boss_Yellow_stateHarite(this); break;
    case YELLOW_JANET: boss_Yellow_stateJanet(this); break;
    case YELLOW_DAMAGE: boss_Yellow_stateDamage(this); break;
    case YELLOW_DAMAGE1: boss_Yellow_stateDamage1(this); break;
    case YELLOW_JANET_DAMAGE: boss_Yellow_stateJanetDamage(this); break;
    case YELLOW_DOWN_DAMAGE: boss_Yellow_stateDownDamage(this); break;
    case YELLOW_DEFEATED: boss_Yellow_stateDefeated(this); break;
    case YELLOW_JANET_DEFEATED: boss_Yellow_stateJanetDefeated(this); break;
    case YELLOW_DEMO: boss_Yellow_stateDemo(this); break;
    case YELLOW_JANET_TEST:
        bits(origin) = vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f);
        boss_bossBase_setState(this, YELLOW_JANET, true);
        break;
    case YELLOW_WEAK_POINT_HIT: boss_Yellow_stateWeakPointHit(this); break;
    case YELLOW_CAUGHT: boss_Yellow_stateCaught(this); break;
    }

    if (!hasBattleCamera) {
        if (bossState != YELLOW_JANET && playerPosition()[1] < 10.0f) {
            boss_switchCamera("battle", 1.0f);
            hasBattleCamera = true;
        }
        if (playerPosition()[0] < -180.0f && boss_getCameraName() == Octaword_fromText("Janet3"))
            boss_resetPlayCamera(3.0f);
    }
    if (placeOf(this)[1] != 0.0f && bossState != YELLOW_JUMP && bossState != YELLOW_JANET)
        placeOf(this)[1] = 0.0f;
    boss_ColorFlash_update(&flash);
    Puppet_draw(model);
    boss_Lamp_setEnergy(&lamp, energy.energy / energy.full);
    boss_DizzyStars_update(&stars);
}
