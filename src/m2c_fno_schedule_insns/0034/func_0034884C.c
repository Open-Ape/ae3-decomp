/* matching device: -fno-schedule-insns preserves the order of the packed scale and call arguments. */
#include "common.h"

typedef struct { s128 lo, hi; } Name;
typedef struct {
    s32 duration, frame;
    void *p0, *p1;
} Effect;

void *func_001652F0(u16 *);
void *func_0016533C(u16 *);
void *func_00165518(void *, Name *, s128, s128);
void Octaword_fromText(Name *, const char *);
extern char D_00711E38[];

typedef int v4si __attribute__((vector_size(16)));

static inline s128 scaleVector(f32 v)
{
    v4si xy, zw;
    /* matching device: pack the two equal low lanes. */
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(v));
    /* matching device: the upper pair holds the scale and a zero fourth lane. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(v));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

void func_0034884C(u8 **self, f32 scale)
{
    u16 handle[8] __attribute__((aligned(16)));
    Name key;
    u8 *obj = *self;
    Effect *effect;

    Octaword_fromText(&key, D_00711E38);
    func_00165518(handle, &key, *(s128 *)(obj + 0x300), scaleVector(scale));
    effect = func_0016533C(handle);
    effect->duration = -1;
    effect->frame = 0;
    ((Effect *)func_0016533C(handle))->p0 = obj + 0x500;
    ((Effect *)func_0016533C(handle))->p1 = obj + 0x4E0;
    ((u8 *)func_001652F0(handle))[1] = 1;
}
