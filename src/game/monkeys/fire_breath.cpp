/*
 * A monkey that breathes fire (fire_breath.h).
 *
 * Three functions of this class are still in small sources of their own in src/m2c and src/vu0, because they do not match yet when they
 * are written with the classes of this file: the constructor of FlameProcess, its first step FlameProcess::turn, and FlameProcess::burn,
 * which hits everything in the flame.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/fire_breath.h"

using namespace simd;

extern "C" {
monkey::EffectHandle effects_playAlong(const Octaword &effect, u128 position, s128 scale, u128 direction);     /* starts an effect */
s32 EffectHandle_isAlive(const monkey::EffectHandle *effect);      /* it still goes on */
void EffectHandle_stop(monkey::EffectHandle *effect, s32 a);    /* ends it */
Matrix *EffectHandle_placement(const monkey::EffectHandle *effect);  /* its matrix */

u128 multiplyMatrixVector(const Matrix *m, u128 point);            /* a point of the model in the coordinates of the stage */
void Matrix_fromYAxis(Matrix *out, u128 direction, u128 position);
void Hit_construct(Hit *out, u128 kind, u128 direction, u128 position, f32 power, s64 serial);
s32 SHandle_isAlive(s32 sound);               /* the sound still plays; only the low byte counts */
void sound_stop(s32 sound, s32 a);       /* ends it */
}

extern s64 D_006A2F28;          /* the serial number for the next blow */

/* Makes an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

namespace monkey {

extern "C" {

Process *monkeyProcess_createFlame(Body *body, const WeaponConfig *config)
{
    return new FlameProcess(body, config);
}

}

static inline f32 absolute(f32 x)
{
    f32 result;
    asm("abs.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

s32 FlameProcess::takeBreath(StopWish stop)
{
    /* matching device: puts the next step behind it at the end of its line. In the original the constants of turn stood here. */
    static const s32 filler[2] = {0, 0};
    Body *body = this->body;
    if (!task.process) {
        /* matching device: the register of the original. */
        register s32 attacks asm("t6") = 1;
        const WeaponConfig *config = this->config;
        f32 rate = config->anim_rate;
        *(u8 *)&body->attacks = attacks;
        task.start(monkeyProcess_createMotion(body, config->anim_begin, rate, 0.0f));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&FlameProcess::breathe);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

/* (0, 0, 1, 0) */
static inline Vector forwards()
{
    Vector v;
    /* matching device: takes a register for the vector. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, vf0, vf0, v);
    return __builtin_mips5900_vaddbc(4, vf0, vf0, 8, v);
}

/* A name as a value of its own. A union, because then the compiler reads other things only after the name is written. */
union CopiedName {
    s128 halves[2];
    char text[32];

    CopiedName() {}
    CopiedName &operator=(const CopiedName &name)
    {
        const s128 *from = (const s128 *)&name;
        halves[0] = from[0];
        halves[1] = from[1];
        return *this;
    }
};

struct StepCopy {
    FlameProcess::Step step;
};

s32 FlameProcess::breathe(StopWish stop)
{
    static const KeyText FLAME = {"flame"};
    static const NameText EFFECT = {"fx_ape_Flame"}, SOUND = {"Saru_FireBreath_start"};
    Body *body = this->body;
    Matrix mouth;
    Hit made;
    EffectHandle flame;
    CopiedName name, copy;
    if (time == 0.0f) {
        new (&mouth) Matrix(Puppet_markMatrixByName(body->model, config->weapon_mark));
        u128 position = multiplyMatrixVector(&mouth, (u128)vf0);
        Vector axis = forwards();
        u128 direction = multiplyMatrixVector(&mouth, (u128)axis);
        Hit_construct(&made, FLAME, direction, position, 10.0f, D_006A2F28++);
        hit = made;
        f32 spread = config->shoot_spread;
        copy = (const CopiedName &)EFFECT;
        name = copy;
        new (&flame) EffectHandle(effects_playAlong((const Octaword &)name, position, simd_Vector_make(spread, spread, spread, spread), direction));
        effect = flame;
        copy = (const CopiedName &)SOUND;
        sound = sound_playAt((const Octaword *)&copy, position, 64, 64, 0, 0, 0, 1.0f);
    } else if (config->shoot_length <= time) {
        change(&FlameProcess::end);
        return monkeyProcess_update(this, stop);
    } else {
        Model *model = body->model;
        /* matching device: the register of the original. */
        register Vector enemy asm("vf1") = (Vector)senses_getTarget(body->senses);
        f32 angle = angleOfDirection(sub(enemy, model->position));
        if (absolute(monkey_wrapAngle(angle - Puppet_getAngle(model))) > 0.1f) {
            change(&FlameProcess::follow);
            return monkeyProcess_update(this, stop);
        }
    }
    Model *model = body->model;
    if (Puppet_setMotion(model, &config->anim_loop, 0, 0, 0.0f))
        Puppet_applyMotions(model);
    Puppet_getMotionLength(model, 0, 0);
    time += game_pictureTime;
    burn();
    return PROCESS_RUNS;
}

/* Turns after the enemy while the flame goes on. */
s32 FlameProcess::follow(StopWish stop)
{
    MotionPlayer *turning = &this->turning;
    Body *body = this->body;
    if (turning->model) {
        if (MonkeyMotion_isOver(turning)) {
            MotionPlayer none;
            none.model = 0;
            *turning = none;
            change(&FlameProcess::breathe);
            return monkeyProcess_update(this, stop);
        }
        f32 share = MonkeyMotion_getTime(turning) / MonkeyMotion_getLength(turning);
        f32 from = startAngle;
        f32 to = endAngle;
        Puppet_setAngle(body->model, ease(from, to, share));
        moveFlame();
    } else {
        MotionPlayer started = MonkeyMotion_construct(body->model, config->anim_reload, 1.0f);
        *turning = started;
        f32 most = config->swing_width * 0.0174532905f;
        startAngle = Puppet_getAngle(body->model);
        Body *current = this->body;
        Model *model = current->model;
        Vector enemy = (Vector)senses_getTarget(current->senses);
        f32 angle = angleOfDirection(sub(enemy, model->position));
        f32 turn = monkey_wrapAngle(angle - Puppet_getAngle(model));
        endAngle = ((turn >? -most) <? most) + startAngle;
    }
    time += game_pictureTime;
    burn();
    return PROCESS_RUNS;
}

static inline s32 playSound(const Octaword &sound, u128 position, f32 pitch)
{
    return sound_playAt(&sound, position, 64, 64, 0, 0, 0, pitch);
}

s32 FlameProcess::end(StopWish stop)
{
    Body *body = this->body;
    if (!task.process) {
        f32 one = 1.0f;
        EffectHandle_stop(&effect, 1);
        u128 position = *(u128 *)&body->model->position;
        playSound(NAME("Saru_FireBreath_stop"), position, one);
        sound_stop(sound, 1);
        task.start(monkeyProcess_createMotion(body, config->anim_end, one, 0.0f));
    }
    return monkeyProcess_update(task.process, stop);
}

FlameProcess::~FlameProcess()
{
    EffectHandle *flame = &effect;
    if (EffectHandle_isAlive(flame))
        EffectHandle_stop(flame, 1);
    if ((u8)SHandle_isAlive(sound))
        sound_stop(sound, 1);
}

/* The order of the constants in the executable shows that this function stood here. */
f32 monkey_wrapAngle(f32 angle)
{
    return wrapAngle(angle);
}

/* The flame stays at the mouth. */
void FlameProcess::moveFlame()
{
    Matrix mouth, place;
    u128 origin, direction;
    Matrix *out;
    /* matching device: the register of the original. */
    register Vector axis asm("vf1") = vf0;
    new (&mouth) Matrix(Puppet_markMatrixByName(body->model, config->weapon_mark));
    origin = multiplyMatrixVector(&mouth, (u128)vf0);
    axis = __builtin_mips5900_vsub(11, vf0, vf0, axis);
    axis = __builtin_mips5900_vaddbc(4, vf0, vf0, 8, axis);
    direction = multiplyMatrixVector(&mouth, (u128)axis);
    *(u128 *)&hit.direction = direction;
    *(u128 *)&hit.position = origin;

    Matrix_construct(&place);
    Matrix_fromYAxis(&place, direction, origin);
    out = EffectHandle_placement(&effect);
    out->row[0] = place.row[0];
    out->row[1] = place.row[1];
    out->row[2] = place.row[2];
    out->row[3] = (u128)simd_withW((s128)place.row[3], 1.0f);
}

s32 FlameProcess::update(StopWish stop)
{
    s32 result = updateStep<FlameProcess>(step, this, task, stop);
    if (result)
        body->attacks = false;
    return result;
}

}
