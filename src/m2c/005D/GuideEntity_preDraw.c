#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef struct {
    u8 pad[0xA0];
    Vec position;
    u8 padB0[0x60];
    void **group;
    f32 time;
    u8 active;
} GuideEntity;

s32 func_00254304(void *, Vec, f32 *);
Vec func_002544B4(void *, Vec);
void *func_002559A0(void);
void func_003773C8(void);
f32 func_00377440(void);
void func_0037A598(Vec, const void *, void *);
void func_0038D9CC(void *, s32);
void func_0038DBF8(void *, f32, u8);
void func_0038EBB8(void **, f32, f32);
void func_0038F10C(void **, f32);
void func_0038F3CC(void **, f32);
void func_0038F560(void **, f32);
void func_0038F858(void **, f32, f32, f32);
extern void *D_0064943C;
extern char D_007187B0[];

static inline Vec point(Vec v)
{
    Words packed;
    f32 w = 1.0f;
    /* matching device: insert a floating-point W lane in a packed vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(packed) : "r"(w), "r"(v));
    packed = __builtin_mips5900_prot3w(packed);
    return (Vec)__builtin_mips5900_pcpyld((Pair)packed, (Pair)v);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the low word without spilling the vector. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 clamp(f32 value)
{
    f32 out;
    /* matching device: use the EE floating-point lower bound. */
    __asm__("max.s %0,%1,%2" : "=f"(out) : "f"(value), "f"(0.0f));
    /* matching device: use the EE floating-point upper bound. */
    __asm__("min.s %0,%1,%2" : "=f"(value) : "f"(out), "f"(1.0f));
    return value;
}

void GuideEntity_preDraw(GuideEntity *self)
{
    func_0037A598(self->position, D_007187B0, func_002559A0());
    if (self->group) {
        f32 range;
        func_0038D9CC(self->group, 8);
        func_0038F10C(self->group, self->time);
        func_0038F560(self->group, self->time);
        func_0038F858(self->group, self->time, 1.0f, 1.0f);
        func_0038F3CC(self->group, self->time);
        range = 100.0f;
        if (func_00254304(D_0064943C, point(self->position), &range)) {
            f32 alpha = 1.0f;
            f32 half = 0.5f;
            Vec v = func_002544B4(D_0064943C, point(self->position));
            /* matching device: retain the projected coordinate in f20. */
            register f32 x asm("$f20") = low(v);
            x *= half;
            func_0038EBB8(self->group, x, low((Vec)__builtin_mips5900_prot3w((Words)v)) * half);
            /* matching device: keep the coordinate update after the call. */
            __asm__ volatile ("" ::: "memory");
            /* matching device: preserve x across the display update. */
            __asm__("" : "+f"(x));
            x += half;
            f32 coordinate = x;
            if (coordinate < 0.3f)
                alpha = coordinate * 3.333333f;
            else if (coordinate > 0.7f)
                alpha -= (coordinate - 0.7f) * 3.333333f;
            alpha *= func_00377440();
            alpha = clamp(alpha);
            func_0038DBF8(self->group, alpha, 0);
        } else {
            func_0038DBF8(self->group, 0.0f, 0);
        }
    }
    if (self->active)
        func_003773C8();
}
