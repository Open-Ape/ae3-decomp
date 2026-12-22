#include "common.h"
#include "m2c_ee_packed.h"

struct C_006B4368;
struct Obj;

/* Inferred from the two adjacent callbacks in D_006B4368. */
struct Hit {
    s128 direction;
    s128 position;
    f32 power;
    s128 kind;
    s64 serial;
};

typedef s32 (*Callback)(Obj *, C_006B4368 *, s32, const Hit &);
struct Obj { Callback *vt; };

extern "C" {
s32 func_0037A8AC(s32);
bool func_0037A8D0(Obj *);
extern s64 D_006A2F28;
extern const s128 D_00715CD0;
}

extern "C" void func_005BDF3C(C_006B4368 *self, Obj *actor)
{
    if (func_0037A8AC((s32)actor) || func_0037A8D0(actor)) {
        Hit hit;
        /* matching device: clear the position in t5 before reusing it for the upper pair. */
        register s128 position asm("t5") = 0;
        asm volatile("" : "+r"(position));
        hit.position = position;

        /* matching device: keep the vtable in t2 and fetch slot 6 before packing the direction. */
        register Callback *table asm("t2") = actor->vt;
        Callback send = table[6];

        /* matching device: pack the two scalar pairs, preserving t4 for the later serial copy.
         * The unused callback operand keeps the callback live across the upper pair. */
        f32 zero = 0.0f;
        register f32 y asm("t4") = 100.0f;
        register s128 zw asm("t5");
        asm("ppacw %0,%1,%1" : "=r"(zw) : "r"(zero), "r"(send));
        s128 xy = m2c_ee_ppacw_bits(y, zero);
        s128 direction = m2c_ee_ppacw(zw, xy);

        /* matching device: finish the packs before the counter load so both can use t7. */
        asm volatile("" : "+r"(direction));
        /* matching device: access the counter through a volatile reference and retain the old value in t4. */
        volatile s64 &counter = D_006A2F28;
        s64 next = counter;
        s128 kind = D_00715CD0;
        register s64 serial asm("t4") = next;
        hit.direction = direction;
        hit.power = 10.0f;
        ++next;
        /* matching device: keep the increment live across the power load. */
        asm("" : "+r"(next));
        counter = next;
        hit.kind = kind;
        hit.serial = serial;
        send(actor, self, 0, hit);
    }
}
