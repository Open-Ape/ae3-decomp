#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/enemies/enemy_MonkeyRobot.h"

/* The two halves of a key occupy consecutive quadwords. */
struct Key {
    u128 a, b;
    bool operator==(const Key &k) const
    {
        return sameName(a, k.a) && sameName(b, k.b);
    }
};

/* The signed rate is increased, damped and clamped by three adjacent parameters. */
struct Param {
    u8 pad[0x1F8];
    f32 accel, drag, limit;
};
struct Body { u8 pad[0x40]; s128 pos; };

extern "C" const Key D_006D41A0;
extern f32 game_pictureTime;
extern "C" const Key *Puppet_getMotionName(Body *, int);
extern "C" s32 Puppet_setPosition(Body *, const s128 *);
extern "C" void enemy_MonkeyRobot_returnToHomeLine(enemy_MonkeyRobot *);

static inline s128 offsetY(s128 v, f32 distance)
{
    f32 y;
    /* matching device: read the rotated low word as a float. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    s128 xy;
    /* matching device: keep X and the new Y in the low doubleword. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y + distance), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

/* Accelerates existing vertical motion during the jump shot or brakes it otherwise, then pulls the robot back toward
 * its home line. */
extern "C" s32 enemy_MonkeyRobot_updateAnger(enemy_MonkeyRobot *self)
{
    const Key *key = Puppet_getMotionName((Body *)self->model, 0);
    Key ref = D_006D41A0;
    if (*key == ref) {
        f32 &speed = self->speed;
        f32 accel = ((Param *)self->settings)->accel;
        if (speed != 0.0f)
            speed = speed < 0.0f ? speed - accel : speed + accel;
    } else {
        Param *p = (Param *)self->settings;
        f32 &speed = self->speed;
        /* matching device: hold the drag in f2 across the sign test. */
        register f32 drag asm("$f2") = p->drag;
        f32 magnitude;
        /* matching device: wait for both loads before taking the magnitude. */
        asm("abs.s %0,%1" : "=f"(magnitude) : "f"(speed), "f"(drag));
        if (magnitude < drag)
            speed = 0.0f;
        else
            speed = speed >= 0.0f ? speed - drag : speed + drag;
    }
    f32 limit = ((Param *)self->settings)->limit;
    if (self->speed != 0.0f && limit < __builtin_fabsf(self->speed))
        self->speed = self->speed < 0.0f ? -limit : limit;
    s128 pos = offsetY(((Body *)self->model)->pos, self->speed * game_pictureTime);
    Puppet_setPosition((Body *)self->model, &pos);
    enemy_MonkeyRobot_returnToHomeLine(self);
    return 0;
}
