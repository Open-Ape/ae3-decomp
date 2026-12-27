/*
 * GameOverMenu_turnTowards: a part of game_over_menu.cpp that stays a file of its own.
 * matching device: its numbers would be the last constants of that file, and the zeros behind them count as a difference.
 */
#include "game/types.h"

extern "C" f32 arcTangent(f32 x, f32 y);

struct GameOverMenu;
typedef long long DoubleWords __attribute__((vector_size(16)));

static inline f32 getX(s128 vector)
{
    f32 x;
    /* matching device: the lowest word as a number; there is no form in C. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(vector));
    return x;
}

static inline f32 getZ(s128 vector) { return getX((s128)__builtin_mips5900_pcpyud((DoubleWords)vector, (DoubleWords)(s128)0)); }

const f32 halfTurn = 3.1415927f;
const f32 fullTurn = 6.2831855f;

/* matching device: always put in where they are called. */
#define ALWAYS_INLINE static inline __attribute__((always_inline))

/* The same angle between -pi and pi. */
ALWAYS_INLINE f32 wrapAngle(f32 angle)
{
    if (angle >= halfTurn)
        angle -= fullTurn;
    if (angle <= -halfTurn)
        angle += fullTurn;
    return angle;
}

/* The angle after turning towards another one by at most one step, the short way round. */
ALWAYS_INLINE f32 approachAngle(f32 angle, f32 target, f32 step)
{
    f32 difference = (target + halfTurn) - (angle + halfTurn);
    if (__builtin_fabsf(difference) > halfTurn) {
        if (difference >= 0)
            difference -= fullTurn;
        else
            difference += fullTurn;
    }
    if (step <= __builtin_fabsf(difference)) {
        if (difference >= 0)
            difference = step;
        else
            difference = -step;
        return wrapAngle(difference + angle);
    }
    return target;
}

/* The angle in which somebody at `from` looks after one step of turning towards `to`; 0 is the direction of z. */
extern "C" f32 GameOverMenu_turnTowards(GameOverMenu *, s128 from, s128 to, f32 angle, f32 step)
{
    f32 current = wrapAngle(angle);
    f32 target = arcTangent(getZ(to) - getZ(from), getX(to) - getX(from));
    /* matching device: the result goes through the parameter, which frees the register of the other value. */
    angle = approachAngle(current, target, step);
    return angle;
}
