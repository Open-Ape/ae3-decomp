#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef long long v2di __attribute__((vector_size(16)));

/* matching device: replace one packed component without spilling the vector. */
static inline s128 set_lane(s128 v, s32 i, f32 f)
{
    v2di mask;
    /* matching device: reserve t5 for the rotated component. */
    register v2di bits asm("t5");
    s32 sh = 16 - i * 4;

    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: only the low 32 bits of the transferred scalar are defined. */
    asm("pand %0,%1,%2" : "=&r"(bits) : "r"(f), "r"(mask));
    /* matching device: rotate the masked scalar and the mask into the same lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

typedef struct { s128 *p; int i; } Ref;

extern void *D_006A5AA0, *D_006A5AA8;
extern s128 D_00730DC0;
extern void func_00288498(int, int, int);
extern void func_0026CD6C(f32);
extern void func_001329F4(CinemaState *, int);
extern void func_001317A4(void *, u8);
extern void func_00115884(void *, s128);
extern void func_001158B8(void *, s128);
extern void func_001158EC(void *, f32);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0014A7E0(void);
extern void *D_006A5AA4, *D_006A5AAC, *D_006A5BA0;
extern s8 D_00730E08;

/* The selection index addresses a table of signed halfwords. */
typedef struct { u8 pad[0x24]; s32 index; } Selection;
typedef struct { u8 pad[0x64]; s16 ids[]; } Cast;

Selection *func_001524C0(void *, s32);
Cast *func_0012FB3C(void *);
void func_001177C8(void *, s32, s32, s32);
void func_0011783C(void *, s32);
void func_00117A28(void *, s32, s128);
void func_00117A68(void *, s32, s128);
void func_0011866C(void *, s32);

void func_0014A568(void)
{
    if (start(cinema())) {
        s128 pos;
        func_00288498(16, 16, 0);
        func_0026CD6C(0.3f);
        func_001329F4(cinema(), 1);
        func_001317A4(D_006A5AA8, 1);
        func_00115884(D_006A5AA0, D_00730DC0);
        pos = D_00730DC0;
        Ref r = { &pos, 2 };
        *r.p = set_lane(*r.p, r.i, 0.0f);
        func_001158B8(D_006A5AA0, pos);
        func_001158EC(D_006A5AA0, 60.0f);
        Selection *selection = func_001524C0(D_006A5BA0, 2);
        Cast *cast = func_0012FB3C(D_006A5AAC);
        D_00730E08 = 0;
        int id = cast->ids[selection->index];
        if (id != -1) {
            D_00730E08 = 1;
            func_001177C8(D_006A5AA4, 0, id, 1);
            func_0011783C(D_006A5AA4, 0);
            /* matching device: both packed vectors use only the low word of each scalar. */
            func_00117A28(D_006A5AA4, 0, m2c_ee_vec4_bits(0, 7, 0, 0));
            void *actor = D_006A5AA4;
            func_00117A68(actor, 0, m2c_ee_vec4_bits(0, 7, 1, 0));
            func_0011866C(D_006A5AA4, 0);
        }
    }
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0014A7E0);
}
