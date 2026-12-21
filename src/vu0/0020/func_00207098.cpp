#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u128 *value;
    s32 axis;
} Component;

/* Layout inferred from the angle and target updates. */
typedef struct {
    u128 pos;
    u128 target;
    f32 angle;
    f32 height;
} Camera;

typedef struct {
    s32 unk0;
    bool active;
} State;

extern "C" {
void func_00207098(void);
void func_002065E4(void);
void func_0026CCF0(f32);
void func_00254094(s32, f32);
void func_002540E4(s32, u128, u128, u128, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_0038BE60(void *, void (*)(void));
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
void func_0044BDCC(Component *, u128 *, s32);
extern State D_006477F0;
extern Camera *D_006477F8;
extern s32 D_0064943C;
}

#define GET(c) func_0044BD5C(*(c).value, (c).axis)
#define SET(c, f) do { \
    f32 f_ = (f); \
    u128 *p_ = (c).value; \
    *p_ = func_0044BD80(*p_, (c).axis, f_); \
} while (0)

void func_00207098(void)
{
    Camera *cam;
    u128 *target;
    f32 s;
    f32 c;
    s32 obj;
    /* matching device: keep the up vector in vf1 and use the VU constant in vf0. */
    register v4sf up asm("vf1");
    v4sf down;
    register v4sf zero asm("vf0");
    Component d1, a1, d2, a2, d3, a3, d4, a4;

    if (!D_006477F0.active) {
        func_0026CCF0(0.0f);
        D_006477F0.active = true;
    }
    cam = D_006477F8;
    target = &cam->target;
    s = -func_0036DA14(cam->angle);
    c = -func_0036DBF4(cam->angle);
    d1.value = target;
    d1.axis = 0;
    func_0044BDCC(&a1, &cam->pos, 0);
    SET(d1, GET(a1) - s);
    func_0044BDCC(&d2, target, 1);
    func_0044BDCC(&a2, &cam->pos, 1);
    SET(d2, GET(a2));
    func_0044BDCC(&d3, target, 2);
    func_0044BDCC(&a3, &cam->pos, 2);
    SET(d3, GET(a3) - c);
    func_0044BDCC(&d4, target, 1);
    func_0044BDCC(&a4, target, 1);
    SET(d4, GET(a4) + cam->height);
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    obj = D_0064943C;
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    {
        u128 look = cam->target;
        u128 pos = cam->pos;
        func_002540E4(obj, pos, look, (u128)down, 0.0f);
    }
    func_00254094(obj, 60.0f);
    func_0038BE60(&D_006477F0, func_002065E4);
}
