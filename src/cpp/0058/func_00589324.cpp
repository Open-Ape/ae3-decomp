/* func_00589324 and func_005893C4 are the complete and deleting destructors. */
#include "common.h"
#include "m2c_macros.h"

extern "C" {
void func_00351358(void *);
void func_00165220(u16 *);
f32 func_003317FC(f32);
extern u8 D_006B1BC0[];
}

typedef f32 (*Curve)(f32);

/* The owner pointer and member offsets are inferred from the cleanup calls. */
struct B_00589324 {
    virtual void key();
    virtual ~B_00589324();
    u8 pad[0x1C];
    u8 *owner;
    u8 pad24[0x4C];
    u16 member[2];
};

B_00589324::~B_00589324()
{
    func_00165220(member);
    u8 *p = owner;
    Curve fn = func_003317FC;
    M2C_FIELD(p, u8 *, 0x478) = false;
    /* matching device: stage the callback across the flag clear before reusing t7. */
    __asm__("" : "+r"(fn) : "m"(M2C_FIELD(p, u8 *, 0x478)) : "t7");

    /* matching device: keep the two reset values in f3 and f1 for both curves. */
    register f32 zero asm("$f3") = 0.0f;
    __asm__("" : "+f"(zero));
    register f32 duration asm("$f1") = 0.4f;
    M2C_FIELD(p, f32 *, 0x160) = zero;

    /* matching device: retain the EE minimum in f4 through both stores. */
    register f32 start asm("$f4");
    __asm__("min.s %0,%1,%2" : "=f"(start) : "f"(zero), "f"(duration));
    *(void **)this = D_006B1BC0;
    M2C_FIELD(p, f32 *, 0x174) = M2C_FIELD(p, f32 *, 0x170);
    M2C_FIELD(p, f32 *, 0x17C) = start;
    M2C_FIELD(p, f32 *, 0x190) = M2C_FIELD(p, f32 *, 0x18C);
    M2C_FIELD(p, Curve *, 0x184) = fn;
    M2C_FIELD(p, f32 *, 0x178) = zero;
    M2C_FIELD(p, f32 *, 0x164) = duration;
    M2C_FIELD(p, f32 *, 0x160) = start;
    M2C_FIELD(p, f32 *, 0x194) = zero;
    M2C_FIELD(p, f32 *, 0x180) = duration;
    /* matching device: store the first callback in the cleanup call delay slot. */
    __asm__("sw %1,%0" : "=m"(M2C_FIELD(p, Curve *, 0x168)) : "r"(fn), "f"(start));
    func_00351358(this);
}
