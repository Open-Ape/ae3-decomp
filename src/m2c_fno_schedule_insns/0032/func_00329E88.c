#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
typedef struct Body Body;
void func_00349B50(Body **, const char *);
s32 func_0035724C(void *, const void *, s32, s128, s128);
extern u8 D_006B2678[], D_0070C5D8[];
extern const char D_0070C5C0[];

/* matching device: -fno-schedule-insns keeps the packed inputs in their original save slots. */
void *func_00329E88(void *owner, s128 first, s128 second)
{
    func_00349B50((Body **)(M2C_FIELD(owner, u8 **, 4) + 0x3D0), D_0070C5C0);
    void *obj = _Znwj(0x90);
    func_0035724C(obj, D_0070C5D8, 0, first, second);
    M2C_FIELD(obj, void **, 0x80) = owner;
    void *table = D_006B2678;
    /* matching device: keep both packed inputs live through the owner store. */
    asm("" : : "r"(first), "r"(second));
    void *result = obj;
    /* matching device: prepare the return value before the table store and restore s1 first. */
    asm volatile("" : "+r"(result), "+r"(table) : "r"(obj), "r"(first));
    M2C_FIELD(obj, void **, 0) = table;
    return result;
}
