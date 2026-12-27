#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: qfsrv lane helper (untied sll). */
static inline f32 Lane(v4si v, s32 i)
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Ref {
    v4si *p;
    s32 n;
};


struct Obj { u8 pad[0x17B0]; v4si pos; };

/* Returns how far the ape flew, in metres of the score display: a tenth of the way from the throwing line to the last
 * landing point. */
extern "C" f32 ApeThrowGame_getDistance(Obj *obj)
{
    v4si p = obj->pos;
    Ref x = {&obj->pos, 0};
    return (Lane(p, 0) + 490.0f) * 0.099999994f;
}
