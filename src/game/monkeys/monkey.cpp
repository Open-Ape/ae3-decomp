/*
 * The monkey as an object of the game world. It joins a body (model.cpp: model, senses, health) and a process (process.h:
 * what it does now) and passes on to them what the game asks of every object. It also has the part "monkey", through which
 * the player, the net and the radar deal with it, and the processes with which it gets out of a blow.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/monkey.h"
#include "game/monkeys/parry.h"
#include "game/monkeys/world.h"

using namespace simd;

namespace monkey {

extern "C" {

PathSequence *monkeyPath_find(const char *occasion, const Octaword &monkeyName, const char *name)
{
    char text[32];

    if (!name) {
        snprintf(text, sizeof(text), "%s_%s", &monkeyName, occasion);
        return ActionSequences_find(D_00696C80, Octaword_fromText(text));
    }
    if (*name == '\0')
        return 0;
    return ActionSequences_find(D_00696C80, Octaword_fromText(name));
}

MonkeyEntity *MonkeyEntity_create(const Octaword &name, Vector position, Vector direction, s32 mesh, const char *init,
                                  const char *idle, const char *escape)
{
    if (monkey_isFree(monkeyProfile_find(name)->index)) {
        Octaword none;
        return new MonkeyEntity(name, clearName(none), position, direction, mesh, init, idle, escape);
    }
    return 0;
}

MonkeyEntity *MonkeyEntity_createWithProcess(const Octaword &name, const Octaword &process, Vector position,
                                             Vector direction, s32 mesh, const char *init, const char *idle,
                                             const char *escape)
{
    if (monkey_isFree(monkeyProfile_find(name)->index))
        return new MonkeyEntity(name, process, position, direction, mesh, init, idle, escape);
    return 0;
}

void monkeyParry_check(Parry *)
{
}

Process *monkeyProcess_createParry(Body *body, Parry *parry)
{
    return new ParryProcess(body, parry);
}

}

}

using namespace monkey;

MonkeyEntity::MonkeyEntity(const Octaword &name, const Octaword &process, Vector position, Vector direction, s32 mesh,
                           const char *init, const char *idle, const char *escape)
    : Entity("Monkey", sizeof(MonkeyEntity), name, ENTITY_MONKEY), part(this),
      hitTable(findDamageReceiver(Octaword_fromText("monkey")))
{
    this->position = position;

    const Profile *profile = monkeyProfile_find(this->name);
    /* matching device: the registers of the original. */
    register const MotionConfig *motions asm("s2") = monkeyMotion_find(profile->config);
    register Body *newBody asm("s3") = new Body(this, position, direction, profile, motions, navGraphs[mesh]);
    asm("" : "+r"(newBody));
    body = newBody;
    PathSequence *first = monkeyPath_find("init", name, init);
    PathSequence *second = monkeyPath_find("idle", name, idle);
    this->process = monkeyProcess_createBase(process, profile, body, first, second, monkeyPath_find("esc", name, escape));
}

namespace monkey {

/* The part "monkey". */

const Profile *MonkeyPart::getProfile()
{
    return owner->body->profile;
}

s32 MonkeyPart::getMood()
{
    return owner->body->mood;
}

f32 MonkeyPart::getSightDistance()
{
    return senses_getSightDistance(owner->body->senses);
}

f32 MonkeyPart::getSightAngle()
{
    return senses_getSightAngle(owner->body->senses);
}

void MonkeyPart::setHold(u128 name, const Matrix *matrix)
{
    monkeyBody_setHold(owner->body, name, matrix);
}

void MonkeyPart::threaten()
{
    owner->body->threatened = true;
}

Parry *MonkeyPart::startParry(s32 gadget)
{
    Process *process = owner->process;
    Parry undecided;
    undecided.magic = monkey_parryMagic;
    undecided.open = true;
    undecided.way = 0;
    Parry *parry = process->startParry(gadget, &undecided);
    monkeyParry_check(&undecided);
    return parry == &undecided ? 0 : parry;
}

void MonkeyPart::hold()
{
    delete owner->process;
    MonkeyEntity *monkey = owner;
    monkey->process = monkeyProcess_createHeld(monkey->body);
}

void MonkeyPart::capture(s32 way, const Matrix *place)
{
    delete owner->process;
    MonkeyEntity *monkey = owner;
    monkey->process = monkeyProcess_createCaptured(monkey->body, way, place);
}

}

/* Ends the process first, then the body that it works with. */
inline void MonkeyEntity::free()
{
    delete process;
    delete body;
}

void *MonkeyEntity::query(u128 part)
{
    static const KeyText monkey = {"monkey"};
    return body && EQ128(part, monkey) ? &this->part : 0;
}

void MonkeyEntity::preDraw()
{
    if (body->gone) {
        Entity_kill(this);
        free();
        process = 0;
        body = 0;
    } else {
        monkeyBody_preDraw(body);
        (u128 &)position = (u128 &)body->model->position;
    }
}

void MonkeyEntity::interact()
{
    process->interact();
    monkeyBody_interact(body);
}

void MonkeyEntity::update()
{
    monkeyBody_beginUpdate(body);
    if (!monkeyProcess_update(process, StopWish(false, false))) {
        monkeyBody_update(body);
    } else {
        /* The first process has ended: the monkey has nothing left to do. */
        Entity_kill(this);
        free();
        process = 0;
        body = 0;
    }
}

/* "target0": where shots aim at, the nose. "root": between the feet. */
bool MonkeyEntity::getMatrix(u128 point, Matrix *out)
{
    static const KeyText target = {"target0"}, root = {"root"};
    Body *body = this->body;
    Model *model;

    if (!body)
        goto gone;
    /* matching device: keeps the pointer in its register behind the test. */
    asm("" : "+r"(body));
    model = body->model;
    if (EQ128(point, target)) {
        if (Puppet_isOnScreen(model, false)) {
            Octaword nose = NAME("mark_nose");
            Puppet_getMarkMatrixByName(model, &nose, out);
            return true;
        }
        Vector middle = add(model->position, scale(up(), 4.0f));
        matrix_fromPositionAndDirection((u128)middle, *(u128 *)&model->direction, out);
        return true;
    }
    if (EQ128(point, root)) {
        /* matching device: loads the position before the direction. */
        register u128 position asm("a0") = *(u128 *)&model->position;
        u128 direction;
        asm("lq %0,%1" : "=r"(direction) : "m"(model->direction), "r"(position));
        matrix_fromPositionAndDirection(position, direction, out);
        return true;
    }
    return false;
gone:
    /* matching device: keeps this return apart from the one above. */
    asm volatile("" ::: "memory");
    return false;
}

/*
 * A hit lowers stamina, mentality or both by its power. What is not from another monkey or an enemy lowers the mentality,
 * or makes a monkey that is mad already stay so for longer. It costs stamina only if the process takes the hit.
 * Bullets have three times their power in the stages of Mesal Gear; while the monkey attacks, everything else has one and a
 * half times.
 */
s32 MonkeyEntity::onHit(Entity *source, s32 shape, const Hit *hit)
{
    static EntityKinds friends(ENTITY_MONKEY, ENTITY_ENEMY, 0, 0);
    static const KeyText ignore = {"ignore"}, bullet = {"bullet"};

    if (!process || !boss_HitHistory_isNew(&hits, hit))
        return 0;
    s128 zero = 0;
    if (sameKey(DamageReceiver_getReaction(hitTable, hit)->effect, ignore, zero))
        return 0;

    /* Notes the hit in the list. */
    Hits *last = &hits;
    s32 next = hits.next;
    s32 slot = last->next;
    hits.next = next == 7 ? 0 : next + 1;
    Hit taken;
    copyHit(&taken, hit);
    /* matching device: adds the offset in bytes before the address of the list. */
    copyHit((Hit *)(slot * sizeof(Hit) + (u32)last), &taken);

    if (stage_isSnakeGame()) {
        if (sameKey(taken.kind, bullet, zero) && shape == 1)
            taken.power *= 3.0f;
    } else if (body->attacks) {
        taken.power *= 1.5f;
    }
    f32 power = taken.power;
    if (!friends.has(source->kind)) {
        if (body->madness > 0.0f)
            monkeyBody_addMadness(body, power);
        else
            body->mentality -= power;
    }
    if (body->options & OPTION_HARD)
        return 3;
    s32 answer = process->onHit(source, &taken);
    if (answer == HIT_TAKEN) {
        body->stamina -= taken.power;
        return taken.power == 0.0f ? 2 : 1;
    }
    return answer == HIT_THROWN_BACK ? 3 : 2;
}

MonkeyEntity::~MonkeyEntity() throw()
{
    if (body)
        free();
}

namespace monkey {

/* The two wishes to stop. */
StopWish::StopWish(bool soon, bool now)
{
    bits = 0;
    if (soon)
        bits = 1;
    if (now)
        bits |= 2;
}

/* The end of a parry in which the monkey strikes back; ParryProcess::dodge starts it. */

s32 CounterProcess::update(StopWish stop)
{
    return updateStep<CounterProcess>(step, this, task, stop);
}

s32 CounterProcess::spin(StopWish stop)
{
    Body *body = this->body;
    if (!task.process) {
        const NameText guard = {"spin"};
        task.start(monkeyProcess_createSpinGuard(body, monkeyGuard_find(guard)));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&CounterProcess::strike);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 CounterProcess::strike(StopWish stop)
{
    Body *body = this->body;
    if (!task.process) {
        Process *next;
        if (way == PARRY_COUNTER_MAD) {
            next = monkeyProcess_createBerserk(body, monkeyAttack_find(NAME("berserk_counter")), true);
        } else {
            next = monkeyProcess_createMelee(body, monkeyAttack_find(NAME("melee_counter")), true);
        }
        task.start(next);
    }
    return monkeyProcess_update(task.process, stop);
}

/* A parry begins. */

ParryProcess::ParryProcess(Body *body, Parry *parry)
    : StepProcess<ParryProcess>(body)
{
    begin(&ParryProcess::beginTurn);
    this->parry = parry;
    turning.model = 0;
}

/* Looks for the place where the monkey lands and turns towards it. */
s32 ParryProcess::beginTurn(StopWish stop)
{
    Body *body = this->body;
    Model *model = body->model;
    Vector start = model->position;
    Ground ground;

    target = navTriangle_followLine(body->triangle, start, parry->target, &triangle);
    target = MonkeyGround_findOnTriangle(&ground, target, triangle);
    startAngle = Puppet_getAngle(model);
    endAngle = angleOfDirection(sub(target, start));
    f32 angle = shortestTurn(startAngle, endAngle);
    endAngle = startAngle + angle;
    MotionPlayer *player = &turning;
    const MotionConfig *motions = body->motions;
    *player = MonkeyMotion_construct(model, angle > 0.0f ? motions->runturn_r_anim : motions->runturn_l_anim, 0.33f);
    Puppet_setContext(model, 11);
    change(&ParryProcess::turn);
    return monkeyProcess_update(this, stop);
}

/* Turns, slowly at first and at the end, until the player has answered. */
s32 ParryProcess::turn(StopWish stop)
{
    s32 answer = parry->way;
    parry->way = 0;
    way = (ParryWay)answer;
    if (answer) {
        Puppet_clearContext(body->model);
        change(&ParryProcess::dodge);
        return monkeyProcess_update(this, stop);
    }

    f32 t = MonkeyMotion_getTime(&turning) / MonkeyMotion_getLength(&turning);
    f32 from = startAngle;
    t = t <? 1.0f;
    f32 to;
    /* matching device: loads the end after the limit and before the next constant. */
    asm("lwc1 %0,%1" : "=f"(to) : "m"(endAngle), "f"(t) : "$f0");
    Puppet_setAngle(body->model, ease(from, to, t));
    if (MonkeyMotion_isOver(&turning))
        body->model->unknown_11D = true;
    return PROCESS_RUNS;
}

/* Moves in the way that the player has chosen. */
s32 ParryProcess::dodge(StopWish stop)
{
    Body *body = this->body;
    Model *model = body->model;

    if (!task.process) {
        Process *next;
        if (way == PARRY_COUNTER || way == PARRY_COUNTER_MAD) {
            next = new CounterProcess(body, way);
        } else if (way == PARRY_LEAPFROG) {
            next = monkeyProcess_createJump(body, target, monkeyJump_find(NAME("parry_leapfrog")));
        } else if (way == PARRY_BACKFLIP) {
            next = monkeyProcess_createJump(body, target, monkeyJump_find(NAME("parry_bakuchu")));
        } else if (way == PARRY_SLIP) {
            Puppet_setDirection(model, sub(target, model->position));
            next = monkeyProcess_createStumble(body, NAME("ape_nrm_slipparry_b"));
        } else if (way == PARRY_STUMBLE) {
            Puppet_setDirection(model, sub(target, model->position));
            next = monkeyProcess_createStumble(body, NAME("ape_nrm_tumazuki_b"));
        } else if (way == PARRY_MISSILE) {
            next = monkeyProcess_createMotion(body, NAME("ape_nrm_missile_b"), 2.0f, 0.0f);
        } else if (way == PARRY_SPIN) {
            next = monkeyProcess_createSpinGuard(body, monkeyGuard_find(NAME("spin")));
        } else {
            next = monkeyProcess_createJump(body, target, monkeyJump_find(NAME("parry_jump")));
        }
        task.start(next);
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        monkeyBody_findTriangle(body, triangle);
        /* matching device: three words among the constants, so that the number 2 above ends at the end of a line of 16 bytes; in
         * the original another number stands behind it. */
        static const s32 filler[3] = {0, 0, 0};
        asm("" : : "i"(filler));
        if (parry->open) {
            change(&ParryProcess::beginTurn);
            return monkeyProcess_update(this, stop);
        }
        return PROCESS_DONE;
    }
    return PROCESS_RUNS;
}

}
