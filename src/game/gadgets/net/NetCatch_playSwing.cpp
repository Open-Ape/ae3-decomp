/* matching device: -fforce-addr. Without it the addresses of decideFrame and caughtFrame are not calculated ahead when the player
 * lies. */
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/net.h"

/* Starts the motion for a kind of catch and draws the numbers for it: when it is in slow motion, when it is decided, from where
 * and how far away the player reaches the monkey. CATCH_16 and CATCH_17 have their motion already. */
void NetCatch::playSwing(s32 kind)
{
    PlainMotionClip clip;
    PlainMotionPart part;
    this->scene.leanDegrees = 0.0f;
    CatchScene &scene = this->scene;
    PlayerBody *player = this->body;
    s32 side = Random_int(&gameRandom, 0, 2);
    f32 &turn = this->scene.cameraTurn;
    turn = side ? 1.0f : -1.0f;
    const char *motion = NULL;
    s32 isBoy = player_getCharacter() == 0; /* probably: "b" in the names of files */
    if (kind == CATCH_16) {
        scene.motionRate = 1.0f;
        scene.slowFrom = 19.0f;
        scene.slowTo = 21.0f;
        scene.slowRate = 0.3f;
        f32 frame = randomBetween(28.0f, 30.0f);
        scene.standDegrees = 0.0f;
        scene.caughtFrame = frame;
        scene.decideFrame = frame - 2.0f;
        scene.standDistance = 15.0f;
        scene.standOffset = makeVec(scene.standDegrees, 5.0f, scene.standDegrees, scene.standDegrees);
    } else if (kind == CATCH_17) {
        scene.slowRate = scene.motionRate = 1.0f;
        scene.slowFrom = 21.0f;
        scene.slowTo = 28.99f;
        scene.decideFrame = scene.caughtFrame = randomBetween(28.0f, 29.0f);
        scene.standDistance = 15.0f;
        scene.standDegrees = 0.0f;
    } else if (inAir) {
        f32 zero = 0.0f;
        scene.standOffset = makeVec(zero, randomBetween(2.0f, 6.0f), zero, zero);
        scene.slowRate = randomRange(0.25f, 0.3f);
        scene.standDistance = 10.0f;
        if (isBoy)
            scene.caughtFrame = randomBetween(15.5f, 18.0f);
        else
            scene.caughtFrame = randomBetween(15.5f, 19.0f);
        scene.decideFrame = 13.0f;
        scene.leanDegrees = randomBetween(-60.0f, 60.0f);
        if (kind == CATCH_AIR) {
            scene.slowFrom = scene.motionRate = 1.0f;
            scene.slowTo = 7.0f;
            scene.standDegrees = 0.0f;
            motion = "jp1_s_net";
        } else if (kind == CATCH_AIR_LEFT) {
            motion = "jp1_s_lnet";
            scene.motionRate = 0.75f;
            scene.slowFrom = 1.0f;
            scene.slowTo = 7.0f;
            scene.standDegrees = randomBetween(70.0f, 110.0f);
        } else {
            motion = "jp1_s_rnet";
            if (isBoy) {
                scene.slowFrom = scene.motionRate = 1.0f;
                scene.slowTo = 7.0f;
                scene.slowRate *= 0.35f;
            } else {
                scene.motionRate = 0.85f;
                scene.slowFrom = 1.0f;
                scene.slowTo = 6.0f;
                scene.slowRate *= 0.35f;
            }
            scene.standDegrees = randomBetween(-70.0f, -110.0f);
        }
    } else if (lying) {
        scene.motionRate = 1.0f;
        scene.slowFrom = 2.0f;
        scene.slowTo = 7.0f;
        scene.slowRate = 0.4f;
        scene.decideFrame = scene.caughtFrame = isBoy ? 11.0f : 12.0f;
        motion = "clb_s_lie";
        scene.standDistance = 23.0f;
        scene.standDegrees = -5.0f;
    } else {
        if ((u32)kind - CATCH_BEHIND_4 < 4) {
            Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
            Heading_set(&player->mover.facing, asBits(subtract(zero, (Vector)player->mover.facing)));
        }
        scene.standDegrees = randomBetween(-45.0f, 45.0f);
        scene.leanDegrees = randomBetween(-30.0f, 30.0f);
        scene.standDistance = randomBetween(10.0f, 15.0f);
        if (kind == CATCH_LEFT_UP || kind == CATCH_BEHIND_7) {
            scene.motionRate = 1.5f;
            scene.slowFrom = 4.0f;
            scene.slowTo = 12.0f;
            scene.slowRate = randomRange(0.4f, 0.7f);
            f32 frame = randomBetween(31.5f, 34.0f);
            scene.decideFrame = lesser(frame - 1.0f, 31.0f);
            scene.caughtFrame = frame;
            motion = "net_s_lup";
        } else if (kind == CATCH_LEFT_DOWN || kind == CATCH_BEHIND_6) {
            scene.motionRate = 1.0f;
            scene.slowFrom = 2.0f;
            scene.slowTo = 10.0f;
            scene.slowRate = randomRange(0.3f, 0.5f);
            f32 frame = randomBetween(19.0f, 22.5f);
            scene.decideFrame = lesser(frame - 2.0f, 19.0f);
            scene.caughtFrame = frame;
            motion = "net_s_ldown";
        } else if (kind == CATCH_RIGHT_DOWN || kind == CATCH_BEHIND_4) {
            scene.motionRate = 1.0f;
            scene.slowFrom = 2.0f;
            scene.slowTo = 10.0f;
            scene.slowRate = randomRange(0.3f, 0.5f);
            f32 frame = randomBetween(17.5f, 22.0f);
            scene.decideFrame = lesser(frame - 1.0f, 20.0f);
            scene.caughtFrame = frame;
            motion = "net_s_rdown";
        } else if (kind == CATCH_RIGHT_UP || kind == CATCH_BEHIND_5) {
            scene.motionRate = 1.5f;
            scene.slowFrom = 8.0f;
            scene.slowTo = 15.0f;
            scene.slowRate = randomRange(0.4f, 0.7f);
            f32 frame = randomBetween(35.5f, 38.0f);
            scene.decideFrame = lesser(frame - 1.0f, 35.0f);
            scene.caughtFrame = frame;
            motion = "net_s_rup";
        } else {
            if (getRank() == RANK_LAST || getRank() == RANK_ESCAPES) {
                /* The picture is darker. */
                scene.motionRate = 0.8f;
                scene.slowFrom = 1.0f;
                scene.slowTo = 7.0f;
                scene.slowRate = randomRange(0.2f, 0.25f);
                scene.decideFrame = 10.0f;
                HOLD_TWEEN(scene.light, 90.0f);
            } else {
                scene.motionRate = 0.9f;
                scene.slowFrom = 2.0f;
                scene.slowTo = 6.5f;
                scene.slowRate = randomRange(0.15f, 0.3f);
                scene.decideFrame = 12.5f;
            }
            scene.caughtFrame = randomBetween(13.4f, 14.0f);
            if (kind == CATCH_SWING_3) {
                scene.decideFrame -= 0.5f;
                scene.caughtFrame -= 0.5f;
            }
            scene.standDistance = randomBetween(10.0f, 18.0f);
            scene.standDegrees = 0.0f;
            scene.leanDegrees = 0.0f;
            motion = "net_s_swing";
            PlayerBody_holdChain(player, 0, 1);
        }
    }
    if (motion) {
        s32 blend = blendFrames;
        s32 again = 0;
        if (sinceCatch(player) < 1.5f) {
            blend = Random_int(&gameRandom, 8, 10);
            f32 since = sinceCatch(player);
            again = since <= randomBetween(0.0f, 1.0f);
        }
        s32 line = 4;
        if (again)
            line = 12;
        PlayerEffects_say(&player->effects, line);
        PlayerEffects_playSoundAtBody(&player->effects, NET_SOUND);
        f32 rate = scene.motionRate;
        MotionPart_constructFromFrame(&part, 1.0f, 1.0f);
        playerMotion_make(&clip, motion, &part);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, blend, rate)->newest->tracks[0].once = 1;
        (PlayerSide &)player->stepPhase = SIDE_0;
        player->lookParts = 3;
        if (!inAir)
            PlayerBody_startSlide(player, -117.0f);
        if (hasTarget)
            theNet->startSmoke(1);
        CatchAction_leanRandomly(this);
    }
}
