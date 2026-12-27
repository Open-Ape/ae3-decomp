/*
 * SpeedCurve: how far something has come after a time if it speeds up, keeps its speed and brakes.
 */
#include "game/enemies/navigation_speed.h"

extern "C" {

/* Prepares a way of this distance. speed is the wanted one: on a short way less is reached. If one of the three is 0, the
 * curve stays as it was. */
void SpeedCurve_set(SpeedCurve *self, f32 distance, f32 speed, f32 acceleration)
{
    if (distance == 0.0f || speed == 0.0f || acceleration == 0.0f)
        return;
    self->distance = distance;
    self->acceleration = acceleration;
    f32 time = speed / acceleration;
    /* What speeding up and braking need together. */
    f32 needed = speed * time;
    if (distance < needed) {
        f32 part = __builtin_sqrtf(distance / needed);
        time *= part;
        self->brakeStart = time;
        self->speedUpTime = time;
        /* matching device: both times are stored before the speed. */
        asm("" : "+r"(self) : : "memory");
        self->speed = speed * part;
    } else {
        self->speed = speed;
        self->speedUpTime = time;
        self->brakeStart = time + (distance - needed) / speed;
    }
}

/* The way covered after a time in seconds: 0 before the beginning, the whole distance after the end. */
f32 SpeedCurve_getDistance(const SpeedCurve *self, f32 time)
{
    /* matching device: three registers, and below the asm statements without an instruction, keep the values where retail has
     * them. */
    register f32 end asm("$f5");
    register f32 speedUpWay asm("$f7");
    register f32 steadyWay asm("$f3");

    if (time <= 0.0f)
        return 0.0f;
    f32 speedUpTime = self->speedUpTime;
    f32 brakeStart = self->brakeStart;
    end = speedUpTime + brakeStart;
    if (end < time)
        return self->distance;
    f32 speed = self->speed;
    f32 half = 0.5f;
    f32 product = speed * speedUpTime;
    speedUpWay = product * half;
    if (time < speedUpTime) {
        asm("" :: "f"(product));
        return self->acceleration * (time * time) * half;
    }
    asm volatile("" :: "f"(speedUpTime), "f"(brakeStart), "f"(speed), "f"(speedUpWay), "f"(end), "f"(half) : "$f3");
    if (time < brakeStart)
        return speedUpWay + speed * (time - speedUpTime);
    /* Braking: what is missing at the end is as much as speeding up covers in the time that is left. */
    time = end - time;
    steadyWay = speedUpWay + speed * (brakeStart - speedUpTime);
    asm("" : "+f"(steadyWay) : "f"(speedUpWay));
    f32 missing = self->acceleration * (time * time) * half;
    return steadyWay + (speedUpWay - missing);
}
}
