#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

struct Shape {
    s128 center;
    u8 pad10[0x70 - 0x10];
};

/* Offsets count from the start of the owning object. The parts are 0x2E0 bytes apart. */
struct Part {
    enum { STRIDE = 0x2E0 };
    u8 pad0[0x130];
    bool active;
    u8 pad131[0x1E0 - 0x131];
    Shape shapes[5];
};

/* Layout and field roles are inferred from their uses. */
struct Self {
    u8 pad0[0x10];
    u8 context[0xF40 - 0x10];
    s128 origin;
    u8 padF50[0xF8C - 0xF50];
    void *model;
    s128 target;
    u8 padFA0[0x10A0 - 0xFA0];
    u8 mode;
    u8 pad10A1[3];
    f32 radius;
    void *attached;
};

extern "C" {
extern const char D_0071AF08[];
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
void func_002478EC(void *);
/* matching device: the definition takes integer vectors. The quadwords use the same registers. */
void func_00247A9C(void *, s128, s128, s128, s128);
void func_00378640(void *);
/* matching device: the definition names the hidden result pointer as its first argument. */
Name func_00378974(void *);
void func_00379E7C(Shape *, s128, s128);
void func_00379EF8(s128 *, s128, u8);
void func_00379FD0(Shape *, s128, f32);
/* matching device: the definition is variadic. The arguments use the same registers. */
void func_0037A598(s128, const char *, void *, const Name &);
f32 func_0037A6E4(f32 *);
s32 func_0037A7AC(void);
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* Draws the target, the line to it and the five shapes of each active part. */
extern "C" void func_005F8BC8(Self *self)
{
    if (self->mode == 0)
        func_00378640(self->model);
    if (self->mode == 1)
        func_00378640(self->attached);
    if (func_0037A7AC()) {
        func_00379EF8(&self->target, MakeVec4(1.0f, 1.0f, 1.0f, 1.0f), 0);
        if (!D_0072C6C8) {
            func_002478EC(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        func_00247A9C(D_0072C6E0, self->origin, MakeVec4(1.0f, 0.0f, 0.0f, 1.0f), self->target,
            MakeVec4(1.0f, 1.0f, 0.0f, 1.0f));
/* matching device: the definition is variadic. The arguments use the same registers. */
        func_0037A598(self->origin, D_0071AF08, self->context, func_00378974(self->model));
        for (s32 i = 0; i < 4; i++) {
            Part *part = (Part *)((u8 *)self + i * Part::STRIDE);
            if (part->active) {
                func_00379FD0(&part->shapes[0], MakeVec4(0.0f, 0.0f, 1.0f, 1.0f), func_0037A6E4(&self->radius));
                func_00379FD0(&part->shapes[1], MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), func_0037A6E4(&self->radius));
                func_00379FD0(&part->shapes[2], MakeVec4(0.0f, 1.0f, 0.0f, 1.0f), func_0037A6E4(&self->radius));
                func_00379FD0(&part->shapes[3], MakeVec4(1.0f, 0.0f, 1.0f, 1.0f), func_0037A6E4(&self->radius));
                func_00379FD0(&part->shapes[4], MakeVec4(1.0f, 0.0f, 1.0f, 1.0f), func_0037A6E4(&self->radius));
                func_00379E7C(&part->shapes[1], MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), part->shapes[2].center);
            }
        }
    }
}
