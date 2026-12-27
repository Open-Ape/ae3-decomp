// FloatFlorePlugin_update: shares the load of a point between four springs, then steps each damped spring once.
#include "common.h"

/* One lane of a vector in memory. */
struct Lane {
    s128 *const vector;
    const s32 index;
    Lane(s128 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        s128 t;
        /* matching device: variable-lane read; the three nops belong to the retail sequence. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*vector));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};

struct Spring {
    f32 velocity, offset;
    f32 mass, stiffness, damping, force;
    f32 step;
    f32 pad1C;
};

/* Four springs and the load on each. Layout inferred from the accesses; names are guesses. */
struct Suspension {
    u8 pad0[8];
    Spring springs[4];
    u8 pad88[0x18];
    f32 load, stiffness, damping, mass, force;
    f32 halfX, halfZ;
    u8 padBC[0x44];
    s128 center;
    f32 weights[4];
    u8 loaded;
};

extern "C" void FloatFlorePlugin_update(Suspension *self)
{
    if (self->loaded == 1) {
        f32 x = (Lane(&self->center, 0) + self->halfX) / (self->halfX + self->halfX);
        f32 z = (Lane(&self->center, 2) + self->halfZ) / (self->halfZ + self->halfZ);
        self->weights[0] = x;
        self->weights[1] = 1.0f - x;
        self->weights[2] = z;
        self->weights[3] = 1.0f - z;
    } else {
        for (s32 i = 0; i < 4; i++)
            self->weights[i] = 0.0f;
    }
    for (s32 i = 0; i < 4; i++) {
        self->springs[i].mass = self->mass + self->load * self->weights[i] * 0.5f;
        self->springs[i].stiffness = self->stiffness;
        self->springs[i].damping = self->damping;
        self->springs[i].force = self->force;
    }
    for (s32 i = 0; i < 4; i++) {
        Spring &s = self->springs[i];
        f32 a = (-s.stiffness * s.offset + s.force * s.mass) / s.mass;
        f32 v = s.velocity + a * s.step;
        v = v - v * s.damping * s.step;
        v = v - v * s.damping * s.step;
        v = v * (1.0f - s.damping * s.step);
        s.velocity = v;
        s.offset = s.offset + v;
    }
    self->loaded = 0;
}
