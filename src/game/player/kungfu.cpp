/*
 * The kung-fu costume: the bowls and the net, the braid and the ribbon, the hits, and what makes the attacks. The attacks
 * themselves are in the header, because the original had them inside the classes.
 *
 * include/game/player/kungfu.h begins with a list of everything that the fighter can do.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/kungfu.h"

/* Models and a sound. */
extern const char BOWLS_MODEL[] = "kfu_bwl";
extern const char NET_MODEL[] = "kfu_net";
extern const char KICK_HIT_SOUND[] = "COM2_Enemy_Damage_L";

/* The same size in all directions. */
static inline Matrix scaling(f32 size)
{
    Matrix m;
    m.row[3] = (u128)vf0;
    /* matching device: one register for the three rows. */
    register Vector v asm("vf1") = (Vector)makeVec(size, size, size, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    return Matrix(m);
}

/* The bowls go into both hands. The net goes into the right hand; its bag is 2 times as large as the model, 3 times with a monkey,
 * and netEnd follows it, at most 20 units away from the hand. */
void KungfuWeapon::attach()
{
    PlayerBody *player = this->player;
    s32 number = ((GadgetModel *)player->model->node)->unknown_24;
    if (netShown) {
        PlayerBody_putOnJoint(player, &net, JOINT_RIGHT_HAND);
        ModelNode_preDraw(&net);
        ModelNode_setMaterial(&net, number);
        if (!netMoved || netStops)
            return;
        Animator *animator = net.object->animator;
        Matrix *bones = Animator_getModelMtxArray(animator);
        simd::Octaword name = Octaword_fromText("prg_spring_5_chain");
        s32 index = Animator_findNode(animator, &name);
        Matrix bag = bones[index];
        f32 size = caught ? 3.0f : 2.0f;
        Matrix result = bag * scaling(size);
        bones[index] = result;
        u128 offset = makeVec(0.0f, 0.0f, -5.0f, 1.0f);
        Vector point = transformPoint(bag, (Vector)offset);
        result.row[3] = (u128)point;
        Matrix place = animator->matrix * result;
        netEnd.row[0] = place.row[0];
        netEnd.row[1] = place.row[1];
        netEnd.row[2] = place.row[2];
        Vector end = (Vector)place.row[3];
        netEnd.row[3] = (u128)end;
        Vector hand = (Vector)jointPlace(player, JOINT_RIGHT_HAND);
        Vector way = __builtin_mips5900_vsub(15, end, hand, hand);
        f32 distance = length(way);
        /* matching device: the length is calculated once more for the direction. */
        asm("" : "+j"(way));
        if (distance > 20.0f) {
            Vector step = scale(normalize(way), 20.0f);
            step = add(hand, step);
            netEnd.row[3] = withW((u128)step, 1.0f);
        }
        netMoved = false;
    } else {
        PlayerBody_putOnJoint(player, model, JOINT_RIGHT_HAND);
        PlayerBody_putOnJoint(player, &leftBowl, JOINT_LEFT_HAND);
        ModelNode_preDraw(&leftBowl);
        ModelNode_setMaterial(&leftBowl, number);
    }
}

/* Changes the bowls into the net or back, with a flash. Smoke and a light follow the end of the net for 90 frames. */
void KungfuWeapon::showNet(u8 on, u8 powered)
{
    if (on) {
        moveFollowers(net);
        ModelNode_update(&net);
        netMoved = false;
        gadget_playPopSound(&net);
        for (s32 i = 0; i < 2; i++) {
            EffectHandle effect;
            const char *text = "fx_com_SmokeTrail";
            if (i != 0)
                text = powered ? "fx_pl_kfu_powatk3" : "fx_pl_com_whiteblur";
            const u128 *place = &netEnd.row[3];
            EffectNumber started;
            simd::Octaword name = Octaword_fromText(text);
            effects_playAt(&started, &name, *place);
            (EffectNumber &)effect = started;
            EffectAnchor *anchor = EffectHandle_following(&effect);
            anchor->unknown_04 = 0;
            anchor->frames = 90;
            EffectHandle_following(&effect)->position = place;
        }
    } else {
        gadget_playPopSound(model);
        gadget_playPopSound(&leftBowl);
    }
    (u8 &)netShown = on;            /* matching device: `on` is stored as it is, not made 0 or 1 again */
    ModelHolder_setShown(this, true);
}

/* The boy has a braid, the girl a ribbon with two ends, which divide once more. */
void KungfuCostume::setUpChains()
{
    if (!player_getCharacter()) {
        const ChainLink links[] = {
            {"1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
            {"2", 0, 0.4f, 1.0f, 1.0f, 0, 0.0f},
            {"3", 1, 0.3f, 0.9f, 1.1f, 0, 0.0f},
            {"4", 2, 0.2f, 0.8f, 1.2f, 0, 0.0f},
        };
        void *chains = player->model->chains;
        ModelChains_add(chains, 0,
                      chain(4, links, "jnt_braid", "jnt_neck", (u128)makeVec(0.0f, 4.0f, 4.0f, 0.0f), chainUp(), 150.0f * DEGREE,
                            0.0f), 0);
    } else {
        const ChainLink links[] = {
            {"l1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
            {"l2", 0, 0.3f, 1.0f, 1.0f, 0, 0.0f},
            {"l3", 1, 0.1f, 0.9f, 1.1f, 0, 0.0f},
            {"l4", 0, 0.4f, 0.9f, 1.1f, 0, 0.0f},
            {"l5", 3, 0.1f, 0.9f, 1.1f, 0, 0.0f},
            {"r1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f},
            {"r2", 5, 0.5f, 1.0f, 1.0f, 0, 0.0f},
            {"r3", 6, 0.1f, 0.9f, 1.1f, 0, 0.0f},
            {"r4", 5, 0.3f, 0.9f, 1.1f, 0, 0.0f},
            {"r5", 8, 0.1f, 0.9f, 1.1f, 0, 0.0f},
        };
        void *chains = player->model->chains;
        ModelChains_add(chains, 0,
                      chain(10, links, "jnt_ribon_", "jnt_neck", (u128)makeVec(0.0f, 4.0f, 4.0f, 0.0f), chainUp(),
                            150.0f * DEGREE, 0.0f), 0);
    }
}

/* The joint of a KungfuLimb. */
s32 KungfuCostume::getJoint(s32 which)
{
    s32 joint = JOINT_LEFT_HAND;
    if (which == LIMB_RIGHT_HAND)
        joint = JOINT_RIGHT_HAND;
    else if (which == LIMB_LEFT_FOOT)
        joint = JOINT_LEFT_FOOT;
    else if (which == LIMB_RIGHT_FOOT)
        joint = JOINT_RIGHT_FOOT;
    else if (which == LIMB_LYING)
        joint = player_getCharacter() == 0 ? JOINT_RIGHT_FOOT : JOINT_LEFT_FOOT;
    return joint;
}

/* A trail behind the hand or foot that strikes; fire if the player has the power. */
void KungfuCostume::startEffect()
{
    /* matching device: the number stays in one register from the start. */
    register f32 size asm("s1") = 1.0f;
    PlayerBody *player = this->player;
    const char *text;
    if (hasPower()) {
        cameras_shake(0.2f, 2.0f, 0.3f, 0.0f);
        PlayerEffects_playSoundAtBody(&player->effects, "COM2_PC_Damage_Fire");
        text = PlayerBody_isInAir(player) ? "fx_pl_kfu_powatk2" : "fx_pl_kfu_powatk3";
    } else {
        text = "fx_pl_kfu_blur1";
    }
    if (text) {
        EffectNumber started;
        simd::Octaword name = Octaword_fromText(text);
        effects_playScaled(&started, &name, (VectorWords)(u128)0, (VectorWords)makeVec(size, size, size, 0.0f));
        EffectAnchor *anchor = EffectHandle_following(&started);
        const AxisMatrix *joint = &player->joints[getJoint(limb)];
        anchor->position = &joint->position;
        anchor->direction = &joint->z;
        anchor->frames = -1;
        anchor->unknown_04 = 1;
    }
}

/* In every frame of an attack: what is between the two spheres is hit, if the motion is between these frames. */
void KungfuCostume::addHit(s64 serial, f32 from, f32 to, f32 power)
{
    FrameRange range;
    FrameRange_construct(&range, from, to);
    KungfuHit *hit = new KungfuHit(player, serial, power, &range, spheres.spheres[0], spheres.spheres[1]);
    hit->kungfu = this;
    HitList *hits = D_00697CF8;
    HitList_add(hits, hit);
}

inline KungfuCombo::KungfuCombo(KungfuCostume *worn)
    : PlayerState(COMBO, worn->player), kungfu(worn), step(&KungfuCombo::begin), move(-1), lying(worn->player->lying)
{
}

PlayerState *KungfuCombo_create(KungfuCostume *kungfu)
{
    return new KungfuCombo(kungfu);
}

inline KungfuJumpKick::KungfuJumpKick(KungfuCostume *worn)
    : PlayerState(JUMP_KICK, worn->player), kungfu(worn), step(&KungfuJumpKick::begin)
{
    CLEAR_TWEEN(rise);
}

PlayerState *KungfuJumpKick_create(KungfuCostume *kungfu)
{
    return new KungfuJumpKick(kungfu);
}

PlayerState *KungfuPowerCharge_create(KungfuCostume *kungfu)
{
    return new KungfuPowerCharge(kungfu);
}

/* matching device: this one is not in the class, so that the table of the class KungfuCatch and its other functions are in this
 * file and not in kungfu/kungfu_catch.cpp. */
void KungfuCatch::beginStrike()
{
    if (unknown_198)
        unknown_198 = false;
}

CostumeAction *KungfuCostume_create(PlayerBody *player)
{
    return new KungfuAction(player, new KungfuCostume(player));
}

/* matching device: an entry of the table is made in place, as the initializer of a global array does it. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* Fills the table of the colors before the game starts. The two numbers are those that the compiler gives such a function. */
void kungfuPowerColors_construct(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
#ifdef VERSION_SCPS_15096
        /* matching device: one expression per table, as below. The older code has other colors and a second table. */
        new (&kungfuPowerColors[0]) ColorStep((const ColorStep){ Color(0.0f, 0.0f, 0.0f, 1.0f), 2 }),
        new (&kungfuPowerColors[1]) ColorStep((const ColorStep){ Color(1.0f, 1.0f, 1.0f, 1.0f), 4 }),
        new (&kungfuPowerColors[2]) ColorStep((const ColorStep){ Color(0.0f, 0.0f, 0.0f, 0.9f), 6 }),
        new (&kungfuPowerColors[3]) ColorStep((const ColorStep){ Color(1.0f, 0.2f, 0.1f, 0.3f), 20 }),
        new (&kungfuPowerColors[4]) ColorStep((const ColorStep){ Color(1.0f, 0.4f, 0.1f, 0.5f), 20 }),
        new (&kungfuPowerColors[5]) ColorStep((const ColorStep){ Color(1.0f, 0.2f, 0.1f, 0.3f), 20 }),
        new (&kungfuPowerColors[6]) ColorStep((const ColorStep){ Color(1.0f, 1.0f, 1.0f, 0.0f), 8 }),
        new (&kungfuPowerColors[7]) ColorStep((const ColorStep){ Color(0), -1 });
        new (&D_JP_0071E920[0]) ColorStep((const ColorStep){ Color(1.0f, 0.2f, 0.1f, 0.4f), 10 }),
        new (&D_JP_0071E920[1]) ColorStep((const ColorStep){ Color(1.0f, 0.4f, 0.1f, 0.5f), 10 }),
        new (&D_JP_0071E920[2]) ColorStep((const ColorStep){ Color(1.0f, 0.2f, 0.1f, 0.3f), 10 }),
        new (&D_JP_0071E920[3]) ColorStep((const ColorStep){ Color(0), -1 });
#else
        /* matching device: one expression, so that every entry keeps its own temporary. The temporaries are const because the
         * table is: without it the compiler orders the copies differently. */
        new (&kungfuPowerColors[0]) ColorStep((const ColorStep){ Color(1.0f, 0.2f, 0.1f, 0.3f), 4 }),
        new (&kungfuPowerColors[1]) ColorStep((const ColorStep){ Color(1.0f, 0.3f, 0.1f, 0.4f), 5 }),
        new (&kungfuPowerColors[2]) ColorStep((const ColorStep){ Color(1.0f, 0.4f, 0.1f, 0.5f), 8 }),
        new (&kungfuPowerColors[3]) ColorStep((const ColorStep){ Color(1.0f, 0.3f, 0.1f, 0.4f), 5 }),
        new (&kungfuPowerColors[4]) ColorStep((const ColorStep){ Color(1.0f, 0.2f, 0.1f, 0.3f), 4 }),
        new (&kungfuPowerColors[5]) ColorStep((const ColorStep){ Color(1.0f, 0.2f, 0.1f, 0.3f), -1 });
#endif
    }
}


/* Called once at the start of the program. */
void kungfuPowerColors_constructAtStart()
{
    kungfuPowerColors_construct(1, 0xFFFF);
}
