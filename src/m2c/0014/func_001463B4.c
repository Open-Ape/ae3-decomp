#include "cinema_state.h"

typedef long long v2di __attribute__((vector_size(16)));

/* Replace one component of the packed position. */
static inline s128 set_lane(s128 v, s32 i, f32 f)
{
    v2di mask, bits;
    /* matching device: transfer the scalar to t3 before the mask is ready. */
    register v2di raw asm("t3");
    /* matching device: keep sh in t6 across its uses. */
    register s32 sh asm("t6");

    i *= 4;
    /* matching device: move float bits before calculating the shift */
    __asm__ ("mfc1 %0,%1" : "=r"(raw) : "f"(f));
    sh = 16 - i;
    /* matching device: constrain code motion. */
    __asm__("" : "+r"(sh));
    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: only the low 32 bits of the transferred scalar are defined. */
    asm("pand %0,%1,%2" : "=&r"(bits) : "r"(raw), "r"(mask));
    /* matching device: rotate value and mask into lane i */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

typedef struct { s128 *p; int i; } Ref;

extern void *D_006A5AA0, *D_006A5AA8;
extern s128 D_00730990;
extern float D_007309DC;
extern const f32 D_006CA83C;
extern _Bool func_00288498(int, int, int);
extern void func_0026CD6C(f32);
extern void func_001329F4(CinemaState *, int);
extern void func_001317A4(void *, u8);
extern void func_00115884(void *, s128);
extern void func_001158B8(void *, s128);
extern void func_001158EC(void *, f32);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_00146590(void);

void func_001463B4(void)
{
    if (start(cinema())) {
        s128 pos;
        func_00288498(16, 16, 0);
        /* matching device: form the constant address in t3 before passing the fade value. */
        register const f32 *fade asm("t3") = &D_006CA83C;
        asm("" : "+r"(fade));
        func_0026CD6C(*fade);
        func_001329F4(cinema(), 1);
        func_001317A4(D_006A5AA8, 1);
        void *argument = D_006A5AA0;
        func_00115884(argument, D_00730990);
        pos = D_00730990;
        Ref r = { &pos, 2 };
        *r.p = set_lane(*r.p, r.i, 0);
        func_001158B8(D_006A5AA0, pos);
        func_001158EC(D_006A5AA0, 60.0f);
        D_007309DC = 0;
    }
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_00146590);
}
