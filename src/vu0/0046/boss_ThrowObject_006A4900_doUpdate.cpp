#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic and the length reduction. */
static inline f32 Length(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 n;
    /* matching device: extract the low scalar word from the packed sum. */
    asm("sll %0,%1,0" : "=r"(n) : "r"(sum));
    return __builtin_sqrtf(n);
}

/* The five copied vectors match the by-value parameter of func_00108CD8. */
struct Params { s128 data[5]; };
struct boss_ThrowObject_006A4900 {
    u8 pad[0x58];
    s32 state;
    u8 gap[0x94];
    Vec pos;
    s128 direction;
    u8 gap110[0x54];
    s32 count;
    u8 gap168[0x18];
    Params params;
    u8 target[4];
};
extern "C" {
void func_0046B51C(boss_ThrowObject_006A4900 *);
void func_0046BA10(boss_ThrowObject_006A4900 *);
void func_0046BC08(boss_ThrowObject_006A4900 *);
void func_0046BE10(boss_ThrowObject_006A4900 *);
void func_0046B39C(boss_ThrowObject_006A4900 *);
void Entity_kill(boss_ThrowObject_006A4900 *);
void func_00108CD8(void *, s128, s128, s32, f32, Params);

void boss_ThrowObject_006A4900_doUpdate(boss_ThrowObject_006A4900 *p)
{
    switch (p->state) {
    case 0: break;
    case 1: func_0046B51C(p); break;
    case 2: func_0046BA10(p); break;
    case 3: func_0046BC08(p); break;
    case 4: func_0046BE10(p); break;
    }
#ifndef VERSION_SCPS_15096
    p->params.data[0] = p->direction;
#endif
    Vec offset = (Vec)Pack(0.0f, 60.0f, 0.0f, 0.0f);
    Vec end = __builtin_mips5900_vadd(15, p->pos, offset, p->pos);
#ifdef VERSION_SCPS_15096
    /* matching device: reserve the first two rows before loading the remaining three. */
    register s128 row0 asm("t4") = p->params.data[0];
    register s128 row1 asm("t3") = p->params.data[1];
    register s128 row3 asm("t5") = p->params.data[3];
    register s128 row2 asm("t6") = p->params.data[2];
    Params copy;
    copy.data[0] = row0;
#else
    /* matching device: keep rows one and three in t4 and t5 during the five-row copy. */
    s128 row2 = p->params.data[2];
    register s128 row1 asm("t4") = p->params.data[1];
    register s128 row3 asm("t5") = p->params.data[3];
    Params copy;
    copy.data[0] = p->params.data[0];
#endif
    copy.data[1] = row1;
    copy.data[2] = row2;
    copy.data[3] = row3;
    copy.data[4] = p->params.data[4];
    func_00108CD8(p->target, (s128)p->pos, (s128)end, p->count, 10.0f, copy);
    if (Length(p->pos) > 3000.0f)
        Entity_kill(p);
    else
        func_0046B39C(p);
}
}
