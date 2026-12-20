#include "m2c_ee_packed.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 equal(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    /* matching device: reduce the four equality flags to a scalar. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* The two halves of a key occupy consecutive quadwords. */
struct Key {
    u128 a, b;
    bool operator==(const Key &k) const
    {
        return equal(a, k.a) && equal(b, k.b);
    }
};

/* The signed rate is increased, damped and clamped by three adjacent parameters. */
struct Param {
    u8 pad[0x1F8];
    f32 accel, drag, limit;
};
struct Body { u8 pad[0x40]; s128 pos; };
struct Actor {
    u8 pad[0x34];
    Param *param;
    Body *body;
    u8 pad3C[0x7D0 - 0x3C];
    f32 speed;
};

extern "C" const Key D_006D41A0;
extern f32 D_00635488;
extern "C" const Key *func_00275D5C(Body *, int);
extern "C" s32 func_00276234(Body *, const s128 *);
extern "C" void func_001AA1E8(Actor *);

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

extern "C" s32 func_001AAD58(Actor *self)
{
    const Key *key = func_00275D5C(self->body, 0);
    Key ref = D_006D41A0;
    if (*key == ref) {
        f32 &speed = self->speed;
        f32 accel = self->param->accel;
        if (speed != 0.0f)
            speed = speed < 0.0f ? speed - accel : speed + accel;
    } else {
        Param *p = self->param;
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
    f32 limit = self->param->limit;
    if (self->speed != 0.0f && limit < __builtin_fabsf(self->speed))
        self->speed = self->speed < 0.0f ? -limit : limit;
    s128 pos = offsetY(self->body->pos, self->speed * D_00635488);
    func_00276234(self->body, &pos);
    func_001AA1E8(self);
    return 0;
}
