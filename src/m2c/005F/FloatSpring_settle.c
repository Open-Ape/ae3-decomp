#include "common.h"

/* Field roles inferred from the acceleration and damping terms of the update. */
typedef struct {
    f32 velocity, position, mass, spring, damping, drive, dt, result;
} Motion;

/* Sets mass, stiffness, damping and gravity of one spring and runs it 1000 steps, so that the platform starts at rest. */
void FloatSpring_settle(Motion *m, f32 mass, f32 spring, f32 damping, f32 drive)
{
    /* matching device: preserve the spring coefficient in f7 across the loop. */
    register f32 factor asm("$f7") = spring;
    int remaining = 999;
    f32 pos = m->position;
    m->spring = spring;
    /* matching device: finish the spring store before the other parameter writes. */
    __asm__ volatile("" : : "m"(m->spring));
    m->mass = mass;
    m->damping = damping;
    m->drive = drive;

    do {
        f32 k = -factor;
        /* matching device: load mass and time step into separate loop temporaries. */
        f32 currentMass = m->mass;
        f32 force = m->drive;
        register f32 dt asm("$f4") = m->dt;
        /* matching device: load the time step before rereading velocity and damping. */
        __asm__("" : "+f"(dt) : : "memory");
        f32 velocity = m->velocity;
        f32 drag = m->damping;
        --remaining;
        velocity += ((k * pos + force * currentMass) / currentMass) * dt;
        velocity -= (velocity * drag) * dt;
        velocity -= (velocity * drag) * dt;
        velocity *= 1.0f - drag * dt;
        pos += velocity;
        m->velocity = velocity;
    } while (remaining >= 0);

    m->position = pos;
    m->result = pos;
}
