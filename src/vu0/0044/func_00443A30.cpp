#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector distance calculation. */
typedef float Vec __attribute__((vector_size(16)));

static inline f32 Distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    Vec sum = __builtin_mips5900_vmul(15, d, d, d);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 length2;
    /* matching device: copy the low word into a scalar before the square root. */
    asm("sll %0,%1,0" : "=r"(length2) : "r"((s128)sum));
    return __builtin_sqrtf(length2);
}

/* The handle layout and paired timers are inferred from the target selection loop. */
struct Manager;
struct Matrix { s128 row[4]; };
struct VTable { u8 pad[12]; s32 (*query)(Manager *, s128, Matrix *); };
struct Manager { VTable *vt; };
struct Target { u8 pad[0x30]; s128 pos; };
struct Handle { s32 id, extra; };
struct Object {
    u8 pad[0x128];
    Handle handles[8];
    f32 timers[8];
    u8 gap[0xC8];
    f32 angle;
    u8 gap254[16];
    f32 minimum;
};
extern "C" {
extern s128 D_006B8E30;
extern const f32 D_006B8E40;
void func_00441F40(Matrix *);
Manager *func_00221644();
s128 func_00107080();
s128 func_001070FC();
s128 func_001063EC(s128, s128);
f32 func_00106E84(s128, s128);
Target *func_0020B468(Handle *);

s32 func_00443A30(Object *p)
{
    Matrix m;
    func_00441F40(&m);
    Manager *manager = func_00221644();
    manager->vt->query(manager, D_006B8E30, &m);
    s128 dir = func_00107080();
    f32 closest = D_006B8E40;
    s32 result = 0;
    for (s32 i = 0; i < 8; ++i) {
        if (p->timers[i] > 0.0f)
            continue;
        Handle *h = &p->handles[i];
        s128 origin = func_001070FC();
        Target *target = func_0020B468(h);
        f32 distance = Distance((Vec)origin, (Vec)target->pos);
        if (closest < distance || distance < p->minimum)
            continue;
        s128 pos = func_0020B468(h)->pos;
        f32 angle = func_00106E84(dir, func_001063EC(func_001070FC(), pos));
        if (-p->angle < angle && angle < p->angle) {
            closest = distance;
            result = h->id;
        }
    }
    return result;
}
}
