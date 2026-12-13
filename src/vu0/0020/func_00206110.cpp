#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u128 *value;
    s32 axis;
} Component;

typedef struct {
    u128 pos;
    u128 target;
    f32 angle;
    f32 height;
} Camera;

typedef struct {
    s32 group;
    s32 slot;
    s32 slot2;
    s32 value;
    bool hidden;
} Counter;

typedef struct {
    s32 unk0;
    bool active;
} State;

typedef struct {
    u128 a;
    u128 b;
} Name;

extern "C" {
f32 func_00204260(f32, f32, f32, f32);
void func_00254094(s32, f32);
void func_002540E4(s32, u128, u128, u128, f32);
void func_00362178(Name *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void *func_0038AA78(void *, s32);
void func_0038BE60(void *, void (*)(void));
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038F5D4(s32, s32, f32);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
void func_0044BDCC(Component *, u128 *, s32);
void func_004D18C4(u128 *);
void func_00205150(void);
void func_00205930(void);

extern State D_006477F0;
extern Camera *D_006477F8;
extern u128 *D_006477FC;
extern Counter *D_00647800;
extern s32 D_0064943C;
extern s32 D_00699D38;
extern Name D_006DE350;
extern Name D_006DE370;

void func_00206110(void);
}

#define GET(c) func_0044BD5C(*(c).value, (c).axis)
#define SET(c, f) do { f32 f_ = (f); u128 *p_ = (c).value; *p_ = func_0044BD80(*p_, (c).axis, f_); } while (0)

static inline void SetActive(State *state, s32 on) {
    state->active = on;
}

void func_00206110(void) {
    Counter *counter;
    Camera *cam;
    u128 *target;
    f32 s;
    f32 c;
    s32 obj;
    register v4sf up asm("vf1");
    v4sf down;
    register v4sf zero asm("vf0");
    Component d1, a1, d2, a2, d3, a3, d4, a4;
    Component e1, z21, x21, z11, f1;
    Component e2, z22, x22, z12, f2;
    u128 *v;
    u128 eye1;
    u128 eye2;
    u128 *pe1;
    u128 *pe2;
    f32 fz2, fx2, fz1;

    if (D_006477F0.active == 0) {
        SetActive(&D_006477F0, 1);
    }
    counter = D_00647800;
    func_0038D9CC(counter->group, 8);
    func_0038F5D4(counter->group, counter->slot, (f32) counter->value);
    if (counter->hidden != 0) {
        func_0038DAC8(counter->group, counter->slot2, 8);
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
    { u128 t = cam->target; u128 p = cam->pos; func_002540E4(obj, p, t, (u128) down, 0.0f); }
    func_00254094(obj, 60.0f);

    v = D_006477FC;
    eye1 = D_006477F8->pos;
    e1.value = &v[2];
    e1.axis = 1;
    pe1 = &eye1;
    func_0044BDCC(&z21, v, 2);
    fz2 = GET(z21);
    func_0044BDCC(&x21, v, 0);
    fx2 = GET(x21);
    func_0044BDCC(&z11, pe1, 2);
    fz1 = GET(z11);
    f1.value = pe1;
    f1.axis = 0;
    SET(e1, func_00204260(GET(f1), fz1, fx2, fz2));

    v = D_006477FC;
    eye2 = D_006477F8->pos;
    e2.value = &v[3];
    e2.axis = 1;
    v = &v[1];
    pe2 = &eye2;
    func_0044BDCC(&z22, v, 2);
    fz2 = GET(z22);
    func_0044BDCC(&x22, v, 0);
    fx2 = GET(x22);
    func_0044BDCC(&z12, pe2, 2);
    fz1 = GET(z12);
    f2.value = pe2;
    f2.axis = 0;
    SET(e2, func_00204260(GET(f2), fz1, fx2, fz2));

    func_004D18C4(D_006477FC);
    if ((s32) func_0038AA78(&D_00699D38, 0) != 5) {
        if ((s32) func_0038AA78(&D_00699D38, 0) == 4) {
            Name name = D_006DE350;

            func_00362178(&name);
            func_0038BE60(&D_006477F0, func_00205150);
            D_00647800->value = 1;
        } else if ((s32) func_0038AA78(&D_00699D38, 0) == 3) {
            Name name = D_006DE370;

            func_00362178(&name);
            func_0038BE60(&D_006477F0, func_00205930);
            D_00647800->value = 2;
        }
    }
}
