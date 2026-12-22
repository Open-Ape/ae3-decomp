#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));

/* Offsets inferred from the accesses below and from the shared laser step func_00583EC8. */
struct Actor {
    u8 pad[0xE0];
    Vec direction;
};
struct Camera {
    u8 pad[0x110];
    Vec position;
};
struct Timer {
    u8 pad[0x10];
    f32 elapsed;
};
struct Shooter {
    u8 pad[0x60];
    Timer timer;
    s32 running;
    u8 pad78[0x28];
    u128 target;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Shooter *shooter;
    u8 pad30[0x10];
    s32 shots;
    u8 pad44[0x11];
    bool fired;
    u8 pad56[0xA];
    s32 kind;
    s32 delay;
};
struct Request {
    s32 kind;
    f32 time;
    s32 count;
    Request(s32 k, f32 t, s32 n) : kind(k), time(t), count(n) {}
};
}

extern "C" {
extern const u8 D_006B3D98[];
extern const char D_0070A2C0[], D_0070A2D8[];
extern f32 D_00635484;
extern Camera *D_0069712C;
}

namespace {
struct LaserShot {
    const void *vtable;
    u128 origin;
    u128 target;
    const char *name;
    s32 locked;
    LaserShot(const u128 &from, u128 to, const char *effect, s32 lock)
    {
        vtable = D_006B3D98;
        origin = from;
        target = to;
        name = effect;
        locked = lock;
    }
};
}

extern "C" {
s32 func_00351630(Timer *);
s32 func_0033F41C(Actor *, const Request &);
s32 func_00350970();
s32 func_00583EC8(Action *, bool, bool, s32, const LaserShot &);

/* Counts down to the next shot and runs the shared laser step from a point behind the camera. */
s32 func_00583C3C(Action *self)
{
    Shooter *shooter = self->shooter;
    Actor *actor = self->actor;
    Timer *timer = &shooter->timer;
    if (func_00351630(timer) >= 0)
        self->fired = true;
    bool stopped = shooter->running == 0;
    if (stopped)
        self->delay--;
    else
        self->delay = (s32)(D_00635484 * 20.4999981f * 0.0166666657f);

    s32 result = func_0033F41C(actor, Request(16, -1.0f, 4));
    if (result)
        return result;

    bool fire = false;
    if (timer->elapsed >= 0.15f || (self->fired && stopped) || self->delay <= 0)
        fire = true;
    if (self->shots >= 5 && self->kind == 1)
        fire = true;
    s32 last = self->shots == 0;
    const char *name = last ? D_0070A2C0 : D_0070A2D8;
    bool lock = !last;
    Vec back = __builtin_mips5900_vmulf(15, actor->direction, -10.0f, actor->direction);
    u128 origin = (u128)__builtin_mips5900_vadd(15, D_0069712C->position, back, back);
    if (func_00350970() == 1) {
        Vec drop = (Vec)m2c_ee_vec4_bits(0.0f, -5.0f, 0.0f, 0.0f);
        origin = (u128)__builtin_mips5900_vadd(15, (Vec)origin, drop, drop);
    }
    return func_00583EC8(self, fire, true, 4, LaserShot(origin, self->shooter->target, name, lock));
}
}
