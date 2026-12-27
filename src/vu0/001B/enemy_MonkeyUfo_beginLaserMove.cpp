#include "common.h"

extern const void *enemy_MonkeyUfo_LaserMoveContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_MonkeyUfo_LaserMoveContinuation_vtable) {}
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);
typedef float v4sf __attribute__((vector_size(16)));

static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    /* matching device: extract x and preserve both latency slots before sqrt.s. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

struct Body {
    u8 pad[0x40];
    v4sf pos;
};
extern "C" void enemy_Move_begin(void *, f32, f32, f32);

/* Requests movement to the stored laser position at 100 units per second before turning toward the player. */
extern "C" void enemy_MonkeyUfo_beginLaserMove(u8 *p)
{
    static Handler handler;
    *(bool *)(p + 0x449) = 1;
    *(s32 *)(p + 0x43C) = 2;
    enemy_Move_begin(p + 0x3E0, 100.0f, 0.0f, 10.0f);
    v4sf a = *(v4sf *)(p + 0x6D0);
    v4sf b = (*(Body **)(p + 0x24))->pos;
    /* matching device: clear the flag once both position loads have issued. */
    asm("sb $0,%0" : "=m"(*(bool *)(p + 0x448)) : "j"(a), "j"(b));

    v4sf d = __builtin_mips5900_vsub(15, a, b, a);
    *(Handler **)(p + 0x458) = &handler;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    *(f32 *)(p + 0x444) = LengthX(d) * 0.01f;
    enemy_ActionMachine_dispatch(p + 0x464, 3);
    __asm__ volatile(""); /* matching device: no tail call */
}
