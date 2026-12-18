/* The two virtual calls check a state before the squared distance test. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

typedef void **(*Lookup)(void *, s128);
typedef s32 (*GetState)(void *);

int func_00221644(void);
extern s128 D_00708250;

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low float lane through a general register. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

s32 func_0031645C(s128 point)
{
    void *object = (void *)func_00221644();
    void *table = M2C_FIELD(object, void **, 0);
    void **state = M2C_FIELD(table, Lookup *, 8)(object, D_00708250);
    if ((*(GetState *)*state)(state) != 3 && (*(GetState *)*state)(state) != 4)
        return 0;

    Vec position = M2C_FIELD(object, Vec *, 0x30);
    Vec delta = __builtin_mips5900_vsub(15, position, (Vec)point, position);
    Vec d = __builtin_mips5900_vmul(15, delta, delta, delta);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX((s128)d) < 10000.0f;
}
