#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct { u8 pad[0x30]; v4sf pos; } Obj_1062DC;

Obj_1062DC *getPlayer(void);

/* low word of a 128-bit value as float: qmfc2 (by the compiler), sll x,x,0, mtc1 */
static inline f32 GetX_1062DC(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

f32 func_001062DC(v4sf a)
{
    Obj_1062DC *o = getPlayer();
    v4sf d;
    d = __builtin_mips5900_vsub(15, a, o->pos, d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return sqrtf(GetX_1062DC(d));
}
