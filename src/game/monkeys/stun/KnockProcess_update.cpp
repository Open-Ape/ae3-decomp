/* A blow throws a monkey back (KnockProcess in stun.h). This function matches only with -fno-gcse. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/stun.h"
#include "game/player/settings.h"

using namespace simd;

/* Makes an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

namespace monkey {

static inline bool isCostume(s32 costume) { return playerStatus.costume == costume; }

static inline Vector negate(Vector v)
{
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* The point between two others. */
static inline Vector blend(Vector from, Vector to, f32 t)
{
    Vector a = scale(from, 1.0f - t);
    Vector b = scale(to, t);
    return add(a, b);
}

/* The dot product of two vectors that are kept as 128-bit numbers. */
static inline f32 dotOf(u128 p, u128 q)
{
    Vector a = (Vector)p, b = (Vector)q;
    Vector v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return getX(v);
}

s32 KnockProcess::update(StopWish stop)
{
    Body *body = this->body;
    Model *model = body->model;
    if (WANTS_STOP_NOW(stop)) {
        if (triangle)
            monkeyBody_findTriangle(body, triangle);
        return PROCESS_STOPPED;
    }
    MotionPlayer *motion = &this->motion;
    MotionPlayer next;
    Octaword name;
    if (!motion->model) {
        const MotionConfig *motions = body->motions;
        bool falls = strength == KNOCK_DOWN;
        if (strength == KNOCK_LOW) {
            static const NameText LOW = {"ape_nrm_dmgs_low_b"};
            /* matching device: puts the number behind the name at the end of its line, as in the original. */
            static const s32 filler[3] = {0, 0, 0};
            name = LOW;
            new (&next) MotionPlayer(MonkeyMotion_construct(model, name, 1.0f));
            *motion = next;
            start = end = *(u128 *)&model->position;
            monkey_playHurtSounds(start);
        } else if (emptyName(direction)) {          /* it has no direction */
            new (&next) MotionPlayer(MonkeyMotion_construct(model, falls ? motions->dmg_lf_anim : motions->dmg_sf_anim, 1.0f));
            *motion = next;
            start = end = *(u128 *)&model->position;
            monkey_playHurtSounds(start);
        } else {
            Vector way, facing;
            f32 distance;
            /* matching device: with two more statements here, motion gets the first register. */
            asm("");
            asm("");
            if (byCostume) {
                new (&next) MotionPlayer(MonkeyMotion_construct(model, *chooseMotion(), 1.0f));
                *motion = next;
                Puppet_setDirection(model, negate((Vector)direction));
                facing = model->direction;
                way = negate(facing);
                distance = isCostume(COSTUME_KUNGFU) ? 10.0f : 2.5f;
            } else if (dotOf(direction, *(u128 *)&model->direction) > 0.0f) {
                /* From behind: it flies forwards. */
                new (&next) MotionPlayer(MonkeyMotion_construct(model, falls ? motions->dmg_lb_anim : motions->dmg_sb_anim, 1.0f));
                *motion = next;
                Puppet_setDirection(model, (Vector)direction);
                facing = model->direction;
                way = scale(facing, 10.0f);
                distance = falls ? 0.75f : 0.1f;
            } else {
                new (&next) MotionPlayer(MonkeyMotion_construct(model, falls ? motions->dmg_lf_anim : motions->dmg_sf_anim, 1.0f));
                *motion = next;
                Puppet_setDirection(model, negate((Vector)direction));
                facing = model->direction;
                Vector back = negate(facing);
                way = scale(back, 10.0f);
                distance = falls ? 1.0f : 0.25f;
            }
            Vector offset = scale(way, distance);
            Vector from = model->position;
            start = (u128)from;
            if (body->triangle) {
                /* Not farther than the mesh goes. */
                Vector to = sum(from, offset);
                end = (u128)to;
                Vector reached = navTriangle_followLine(body->triangle, from, to, &triangle);
                Vector near = blend((Vector)start, reached, 0.95f);
                end = (u128)near;
            } else {
                end = (u128)from;
            }
            if (!byCostume)
                monkey_playHurtSounds(start);
        }
    } else if (MonkeyMotion_isOver(motion)) {
        if (triangle)
            monkeyBody_findTriangle(body, triangle);
        return PROCESS_DONE;
    }
    /* Fast at first, slower and slower up to the first mark. */
    if (differentName(start, end) && MonkeyMotion_getTime(motion) < MonkeyMotion_getTriggerTime(motion, 0)) {
        f32 t = MonkeyMotion_getTime(motion) / MonkeyMotion_getTriggerTime(motion, 0);
        t = 1.0f - t;
        t *= t;
        t = 1.0f - t;
        Vector point = blend((Vector)start, (Vector)end, t);
        Ground ground;
        MonkeyGround_construct(&ground, withY((u128)point, getY(*(u128 *)&model->position)));
        u128 onGround = *(u128 *)&ground.point;
        const Vector *place = (const Vector *)&onGround;
        Puppet_setPosition(model, place);
    }
    if (strength == KNOCK_DOWN) {
        /* From the second mark on the motion stands still while the monkey lies on the ground. */
        if (model->unknown_11D) {
            lying -= game_pictureTime;
            if (lying <= 0.0f)
                model->unknown_11D = false;
        } else if (lying > 0.0f && MonkeyMotion_getTime(&this->motion) > MonkeyMotion_getTriggerTime(&this->motion, 1)) {
            model->unknown_11D = true;
        }
        monkeyPuppet_keepHeadOffWall(&step, model);
    }
    return PROCESS_RUNS;
}

}
