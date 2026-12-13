#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Component {
    u128 *value;
    s32 axis;
};

struct Camera {
    u128 pos;
    u128 target;
    f32 angle;
    f32 height;
};

struct Counter {
    s32 group;
    s32 slot;
    s32 slot2;
    s32 value;
    bool hidden;
};

struct State {
    s32 unk0;
    bool active;
};

struct Name {
    u128 a;
    u128 b;
};

struct Flagged {
    s32 unk0;
    bool flag;
};

struct Fader {
    u8 pad[0x18];
    bool flag;
};

struct Model {
    u8 pad[0x100];
    f32 time;
};

struct Rig {
    u128 v[4];
    Model *model;
    Model *model2;
};

extern "C" {
void func_00254094(s32, f32);
void func_002540E4(s32, u128, u128, u128, f32);
void func_00362178(Name *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void *func_0038AA78(void *, s32);
void func_0038ADB4(void *);
void func_0038B048(void *, s32);
void func_0038BE60(void *, void (*)(void));
void func_0038C7A0(void *);
void func_0038CB90(void *, s32, f32);
s32 func_0038CC8C(void *);
void func_0038CC98(void *);
void func_0038CCB0(void *);
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038F5D4(s32, s32, f32);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
void func_0044BDCC(Component *, u128 *, s32);
void func_004D144C(Fader *);
void func_004D14FC(void *);
void func_004D1610(void *);
void func_004D1724(Rig *, s32);
void func_004D18C4(Rig *);
void func_0020427C(void);
void func_00205150(void);
void func_00204604(void);

extern State D_006477F0;
extern Camera *D_006477F8;
extern Rig *D_006477FC;
extern Counter *D_00647800;
extern Flagged *D_00647804;
extern Flagged *D_00647808;
extern Fader *D_0064780C;
extern s32 D_0064943C;
extern s32 D_00649910;
extern s32 D_00699D38;
extern void *D_006A5B08;
extern Name D_006DE1B0;
extern Name D_006DE1D0;
extern Name D_006DE1F0;
extern bool D_0073B245;
extern bool D_0073B250;
extern s32 D_0073B254;
extern void *D_0073B258;
extern s32 D_0073B25C;
}

#define GET(c) func_0044BD5C(*(c).value, (c).axis)
#define SET(c, f) do { f32 f_ = (f); u128 *p_ = (c).value; *p_ = func_0044BD80(*p_, (c).axis, f_); } while (0)

static inline void SetActive(State *state, s32 on) {
    state->active = on;
}

static inline void At(Component *c, u128 *v, s32 i) {
    func_0044BDCC(c, v, i);
}

void func_00204604(void) {
    void *mgr;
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
    void *dlg;
    void *pad;

    if (D_006A5B08 == 0) {
        void *p = operator new(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    mgr = D_006A5B08;
    if (D_006477F0.active == 0) {
        D_0073B250 = 0;
        D_00647800->hidden = 1;
        D_00647804->flag = 0;
        D_0073B254 = -1;
        D_00647808->flag = 0;
        D_00647800->value = 1;
        SetActive(&D_006477F0, 1);
        D_00649910 = 0;
        D_0073B25C = 0;
    }
    func_004D144C(D_0064780C);
    counter = D_00647800;
    func_0038D9CC(counter->group, 8);
    func_0038F5D4(counter->group, counter->slot, (f32) counter->value);
    if (counter->hidden != 0) {
        func_0038DAC8(counter->group, counter->slot2, 8);
    }
    func_004D14FC(D_00647804);
    func_004D1610(D_00647808);
    cam = D_006477F8;
    target = &cam->target;
    s = -func_0036DA14(cam->angle);
    c = -func_0036DBF4(cam->angle);
    d1.value = target;
    d1.axis = 0;
    At(&a1, &cam->pos, 0);
    SET(d1, GET(a1) - s);
    At(&d2, target, 1);
    At(&a2, &cam->pos, 1);
    SET(d2, GET(a2));
    At(&d3, target, 2);
    At(&a3, &cam->pos, 2);
    SET(d3, GET(a3) - c);
    At(&d4, target, 1);
    At(&a4, target, 1);
    SET(d4, GET(a4) + cam->height);
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    obj = D_0064943C;
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    { u128 t = cam->target; u128 p = cam->pos; func_002540E4(obj, p, t, (u128) down, 0.0f); }
    func_00254094(obj, 60.0f);
    func_004D18C4(D_006477FC);
    pad = &D_00699D38;
    if (D_0073B250 != 0) {
        func_0038CCB0(D_0073B258);
        func_0038CC98(D_0073B258);
        if ((s32) func_0038AA78(pad, 0) == 5) {
            if (D_0073B254 != -1) {
                func_0038B048(mgr, D_0073B254);
            }
            dlg = D_0073B258;
            if (dlg != 0) {
                func_0038C7A0(dlg);
                operator delete(dlg);
            }
            D_0073B250 = 0;
            if (func_0038CC8C(D_0073B258) != 0) {
                D_00647800->hidden = 1;
                D_00647804->flag = 0;
                D_00647808->flag = 0;
                D_00647800->value = 1;
                D_0073B25C = 0;
                D_00649910 = 0;
            } else {
                D_0064780C->flag = 0;
                func_0038BE60(&D_006477F0, func_00205150);
            }
        } else if ((s32) func_0038AA78(pad, 0) == 6) {
            func_0038B048(mgr, D_0073B254);
            dlg = D_0073B258;
            if (dlg != 0) {
                func_0038C7A0(dlg);
                operator delete(dlg);
            }
            D_0073B250 = 0;
            D_0064780C->flag = 0;
            func_0038BE60(&D_006477F0, func_00205150);
        } else if ((s32) func_0038AA78(pad, 0) == 3) {
            func_0038CB90(D_0073B258, 0, 0.2f);
        } else if ((s32) func_0038AA78(pad, 0) == 4) {
            func_0038CB90(D_0073B258, 1, 0.2f);
        }
    } else {
        if (D_0073B25C == 0x10) {
            func_004D1724(D_006477FC, 2);
        }
        if (D_0073B25C == 0x14) {
            Name name = D_006DE1B0;
            func_00362178(&name);
        }
        if (D_0073B25C == 0x60) {
            Name name = D_006DE1D0;
            func_00362178(&name);
        }
        if (D_0073B25C == 0xAA) {
            Name name = D_006DE1F0;
            func_00362178(&name);
        }
        D_0073B25C++;
        if (3.0f <= D_006477FC->model->time) {
            if (D_0073B254 != -1) {
                func_0038B048(mgr, D_0073B254);
            }
            D_0073B245 = 1;
            func_0038BE60(&D_006477F0, func_0020427C);
        }
    }
}
