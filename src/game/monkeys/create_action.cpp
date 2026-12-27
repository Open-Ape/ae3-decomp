/*
 * Makes the processes of a monkey by their names in the tables: the first process (column base_process of monkeyprofile.exdb)
 * and what it does for an event (column event_type of monkeyevent.exdb). Also the process of a monkey that has fallen for the
 * girl among the two players.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/charmed.h"
#include "game/monkeys/monkey.h"
#include "game/monkeys/world.h"

using namespace simd;

namespace monkey {

/* A copy of a name, for the comparisons: the game hands the second name over by value. */
struct Name : Octaword {
    Name() {}
    Name(const Octaword &name) { __builtin_memcpy(this, &name, sizeof(Name)); }
    Name(const Name &name) { __builtin_memcpy(this, &name, sizeof(Name)); }
};

/* Two names are equal if both halves of 16 bytes are. */
static inline bool operator==(const Octaword &name, Name other)
{
    return equalHalf(name.lo, other.lo) && equalHalf(name.hi, other.hi);
}

static inline bool isEmpty(const Octaword &name) { return equalHalf(name.lo, 0) && equalHalf(name.hi, 0); }

/* The same as ==; the game has compiled it in two ways. */
static inline bool matches(const Octaword &name, Name other)
{
    /* matching device: keeps the test of a byte behind both comparisons. */
    s32 same;
    bool first = equalFirstHalf(name.lo, other.lo);
    same = 0;
    if (first)
        same = equalHalf(name.hi, other.hi);
    asm("" : "+r"(same));
    return (u8)same;
}

/* The letters of the other name are the first ones of this name. */
static inline bool startsWith(const Octaword &name, Name other)
{
    return beginsLike(name.lo, other.lo) && simd_matchesPattern(name.hi, other.hi);
}

/* What this file compares with. */
struct NameConstant {
    char text[32];
    operator const Name &() const { return *(const Name *)text; }
} __attribute__((aligned(16)));

static const NameConstant
    DEFAULT = {"default"}, AIRBORNE = {"airborne"}, BAILOUT = {"bailout"}, BAILOUT_ESC = {"bailout_esc"},
    BLOWUP = {"blowup"}, BLOWUP_STUN = {"blowup_stun"}, CAPTAIN = {"captain"}, CITY = {"city"}, COVERED = {"covered"},
    CURSED = {"cursed"}, DAMAGE = {"damage"}, DANCEWAIT = {"dancewait"}, FLYING = {"flying"}, HANGER = {"hanger"},
    MGS = {"mgs"}, MGS_BLOWUP = {"mgs_blowup"}, MGS_OCELOT = {"mgs_ocelot"}, MGS_RIDER = {"mgs_rider"},
    MGS_SUPPORT = {"mgs_support"}, MONSTER = {"monster"}, OUTLAW = {"outlaw"}, PATHSEQ_DAMAGE = {"pathseq_damage"},
    PATHSEQ_DAMAGE_BLOWUP = {"pathseq_damage_blowup"}, PATHSEQ_TRIGGER = {"pathseq_trigger"},
    PATHSEQ_TRIGGER_BLOWUP = {"pathseq_trigger_blowup"}, ROPE1 = {"rope1"}, ROPE2 = {"rope2"}, SANTA = {"santa"},
    SHOVEL = {"shovel"}, STICKER = {"sticker"}, SURPRISE = {"surprise"}, TRIGGER = {"trigger"};

static const NameConstant
    BANANA = {"banana"}, BERSERK = {"berserk"}, BLOW = {"blow"}, CYHOVER = {"cyhover"},
    FLAME = {"flame"}, GRENADE = {"grenade"}, LEAP = {"leap"}, MELEE = {"melee"}, MGUN = {"mgun"}, MISSILE = {"missile"},
    NET = {"net"}, PARALYZER = {"paralyzer"}, RATHOVER = {"rathover"}, SHIELD = {"shield"},
    SPINPARRY = {"spinparry"}, SHOOT = {"shoot"}, SLIP = {"slip"}, SLIPPARRY = {"slipparry"}, SPIN = {"spin"},
    STONE = {"stone"}, TRONHOVER = {"tronhover"};

extern "C" {

Process *monkeyProcess_createBase(const Octaword &wanted, const Profile *profile, Body *body, PathSequence *init,
                                  PathSequence *idle, PathSequence *escape)
{
    Name name = isEmpty(wanted) ? profile->base_process : wanted;

    if (isEmpty(name) || name == DEFAULT)
        return monkeyProcess_createNormal(body, init, idle, escape, NORMAL_WAITS);
    if (name == AIRBORNE)
        return monkeyProcess_createAirborne(body, init);
    if (name == BAILOUT)
        return monkeyProcess_createBailout(body, init, idle, escape, false);
    if (name == BAILOUT_ESC)
        return monkeyProcess_createBailout(body, init, idle, escape, true);
    if (name == BLOWUP)
        return monkeyProcess_createBlowup(body, idle, escape, false);
    if (matches(name, BLOWUP_STUN))
        return monkeyProcess_createBlowup(body, idle, escape, true);
    if (name == CAPTAIN)
        return monkeyProcess_createCaptain(body);
    if (name == CITY)
        return monkeyProcess_createCity(body, init, idle, escape);
    if (startsWith(name, COVERED)) {
        /* What it hides in follows behind "covered_". */
        return monkeyProcess_createCovered(body, Octaword_fromText((const char *)&name + 8), init, idle, escape);
    }
    if (matches(name, CURSED))
        return monkeyProcess_createCursed(body, init);
    if (name == DAMAGE)
        return monkeyProcess_createNormal(body, init, idle, escape, NORMAL_HURT);
    if (name == DANCEWAIT)
        return monkeyProcess_createDanceWait(body, init, escape);
    if (name == FLYING)
        return monkeyProcess_createFlying(body, init, idle, escape);
    if (name == HANGER)
        return monkeyProcess_createHanger(body, init, escape);
    if (name == MGS)
        return monkeyProcess_createMgs(body, idle);
    if (name == MGS_BLOWUP)
        return monkeyProcess_createMgsBlowup(body, idle);
    if (name == MGS_OCELOT)
        return monkeyProcess_createMgsOcelot(body, init);
    if (name == MGS_RIDER)
        return monkeyProcess_createMgsRider(body, idle, escape);
    if (name == MGS_SUPPORT)
        return monkeyProcess_createMgsSupport(body);
    if (name == MONSTER)
        return monkeyProcess_createMonster(body, idle);
    if (name == OUTLAW)
        return monkeyProcess_createOutlaw(body, init, idle);
    if (name == PATHSEQ_DAMAGE)
        return monkeyProcess_createPathSequence(body, false, false, init, idle, escape);
    if (name == PATHSEQ_DAMAGE_BLOWUP)
        return monkeyProcess_createPathSequence(body, false, true, init, idle, escape);
    if (name == PATHSEQ_TRIGGER)
        return monkeyProcess_createPathSequence(body, true, false, init, idle, escape);
    if (name == PATHSEQ_TRIGGER_BLOWUP)
        return monkeyProcess_createPathSequence(body, true, true, init, idle, escape);
    if (name == ROPE1)
        return monkeyProcess_createRope(body, false, init, idle, escape);
    if (name == ROPE2)
        return monkeyProcess_createRope(body, true, init, idle, escape);
    if (name == SANTA)
        return monkeyProcess_createSanta(body, init, idle, escape);
    if (name == SHOVEL)
        return monkeyProcess_createShovel(body, idle, escape);
    if (name == STICKER)
        return monkeyProcess_createSticker(body, init, escape);
    if (name == SURPRISE)
        return monkeyProcess_createNormal(body, init, idle, escape, NORMAL_SURPRISED);
    if (name == TRIGGER)
        return monkeyProcess_createTrigger(body, init, idle, escape);
    return monkeyProcess_createNothing(body);
}

Process *monkeyProcess_createEvent(Body *body, Event *event)
{
    const Octaword &type = *monkeyEvent_getType(event);
    return monkeyProcess_createAction(body, type, *monkeyEvent_getConfig(event));
}

Process *monkeyProcess_createAction(Body *body, const Octaword &type, const Octaword &config)
{
    if (matches(type, BANANA))
        return monkeyProcess_createBanana(body, monkeyWeapon_find(config));
    if (type == BERSERK)
        return monkeyProcess_createBerserk(body, monkeyAttack_find(config), false);
    if (type == BLOW)
        return monkeyProcess_createBlow(body, monkeyAttack_find(config));
    if (type == CYHOVER)
        return monkeyProcess_createHover(body, NAME("cyborg"), config);
    if (type == FLAME)
        return monkeyProcess_createFlame(body, monkeyWeapon_find(config));
    if (type == GRENADE)
        return monkeyProcess_createGrenade(body, monkeyWeapon_find(config));
    if (type == LEAP)
        return monkeyProcess_createLeap(body, monkeyJump_find(config));
    if (type == MELEE)
        return monkeyProcess_createMelee(body, monkeyAttack_find(config), false);
    if (type == MGUN)
        return monkeyProcess_createMachineGun(body, monkeyWeapon_find(config));
    if (type == MISSILE)
        return monkeyProcess_createMissile(body, monkeyWeapon_find(config));
    if (type == NET)
        return monkeyProcess_createNet(body, monkeyAttack_find(config));
    if (type == PARALYZER)
        return monkeyProcess_createParalyzer(body, monkeyWeapon_find(config));
    if (type == RATHOVER)
        return monkeyProcess_createHover(body, NAME("ratchet"), config);
    if (type == SHIELD || type == SPINPARRY)
        return monkeyProcess_createGuard(body, type, monkeyGuard_find(config));
    if (matches(type, SHOOT))
        return monkeyProcess_createShoot(body, monkeyWeapon_find(config));
    if (type == SLIP)
        return monkeyProcess_createSlip(body);
    if (type == SLIPPARRY)
        return monkeyProcess_createStumble(body, NAME("ape_nrm_slipparry_b"));
    if (type == SPIN)
        return monkeyProcess_createSpinAttack(body, monkeyAttack_find(config));
    if (type == STONE)
        return monkeyProcess_createStone(body, monkeyWeapon_find(config));
    if (type == TRONHOVER)
        return monkeyProcess_createHover(body, NAME("pepotron"), config);
    return monkeyProcess_createMotion(body, NAME("ape_nrm_std_b"), 1.0f, 0.0f);
}

}

/* CharmedProcess::update is in create_action/CharmedProcess_update.cpp. */

extern "C" Process *monkeyProcess_createCharmed(Body *body)
{
    return new CharmedProcess(body);
}

s32 CharmedProcess::onHit(Entity *source, const Hit *hit)
{
    return task.onHit(source, hit);
}

s32 CharmedProcess::fallInLove(StopWish stop)
{
    Task *task = &this->task;
    Body *body = this->body;

    if (!this->task.process) {
        Senses *senses = body->senses;
        Model *model = body->model;
        Entity *girl = senses_getGirl(senses);
        if (girl)
            Puppet_setDirection(model, sub(girl->position, model->position));
        const Profile *profile = body->profile;
        const Octaword *eyes = &profile->parts_eye;
        model = body->model;
        if (!(u8)isEmptyName(eyes->lo, profile->parts_eye.hi))
            Puppet_detachModel(model, eyes);
        Puppet_attachModel(model, NAME("ape_nrm_eyeheart_b"));
        monkeyBody_showEmotionWithSound(body, NAME("fx_ape_emotion_sayaka"), NAME("SaruV0010"));
        this->task.start(monkeyProcess_createMotion(body, NAME("ape_nrm_bbo_fnd_b"), 1.0f, 0.0f));
    }
    if (monkeyTask_update(task, stop, false, false)) {
        change(&CharmedProcess::reel);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 CharmedProcess::reel(StopWish stop)
{
    Body *body = this->body;

    if (!task.process) {
        const NameText motion = {"ape_nrm_dmgpiyo_b"};
        task.start(monkeyProcess_createMotion(body, motion, 1.0f, 0.0f));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&CharmedProcess::sway);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 CharmedProcess::sway(StopWish stop)
{
    Body *body = this->body;

    if (!task.process) {
        monkeyBody_showEmotion(body, NAME("fx_ape_reaction_sayaka"));
        task.start(monkeyProcess_createMotion(body, NAME("ape_nrm_piyo1_b"), 1.0f, 0.0f));
    }
    if (monkeyTask_update(&task, stop, false, false))
        return monkeyProcess_update(this, stop);
    return PROCESS_RUNS;
}

}
