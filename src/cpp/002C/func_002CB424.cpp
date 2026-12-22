#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

struct Name {
    s128 a, b;
};

/* Partial layouts inferred from the field accesses. */
struct Motion {
    u8 pad0[0x140];
    s32 blending;
};
struct Model {
    u8 pad0[0x30];
    u8 visible;
    u8 pad31[0xFC - 0x31];
    Motion *motion;
};
struct Layout;
struct Menu {
    u8 pad0[0x20];
    u8 pauseTracks[0x100];
    u8 answerTracks[0x60];
    Model *model;
    Layout *pause;
    Layout *answer;
    s16 state, next;
    s32 cursor, m194, frames;
    f32 pitch, yaw;
};
struct Stick {
    u8 pad0[0x20];
    s128 direction;
    u8 pad30[0x30];
    f32 length;
};

extern "C" {
extern u32 D_006496F8;
extern Stick D_00649730;
extern f32 D_00635488;
extern const Name D_006FBA30;
void func_002CB13C(Model *, f32, f32);
s32 func_0023C8D0(Motion *, s8, s32, f32);
void func_0023CF94(Motion *);
s32 func_002CABE0(Layout *, void *);
s32 func_002CAE78(Layout *, void *);
s32 func_002CA974(Layout *, void *);
void func_002CAD58(Layout *, void *, s32);
void func_002CAA58(Layout *, void *, s32);
void func_002CAB44(Layout *, void *);
void func_002CAB7C(Layout *, void *);
void func_002CA93C(Layout *, void *);
void func_002CAF94(Menu *);
void func_002CA798(Menu *);
s32 func_0026CC60();
void func_0026CD6C(f32);
void func_002EB250();
void func_002EB2E4();
void func_002D2C3C();
s32 func_002D2D74();
void func_002D2D18();
void func_002C211C();
s32 func_002C216C();
void func_002C2158();
void func_002D9AB4();
void func_002D9B44();
void func_002085B4(const Name *);
}

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: read the low lane as a float. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetZ(s128 v)
{
    return GetX((s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0));
}

static inline void WrapAngle(f32 &angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
}

static inline void ShowModel(Menu *self)
{
    self->next = 0;
    self->state++;
    func_0026CD6C(0.3f);
    self->pitch = 0.12f;
    self->yaw = -2.35f;
    func_002CB13C(self->model, self->pitch, self->yaw);
    self->model->visible = 1;
}

extern "C" void func_002CB424(Menu *self)
{
    Motion *motion = self->model->motion;
    u32 *buttons = &D_006496F8;
    f32 length = D_00649730.length;
    s128 direction = D_00649730.direction;
    if ((*buttons & 0x2000) && length > 0.1f) {
        f32 x = GetX(direction) * length;
        f32 z = GetZ(direction) * length;
        self->yaw += x * 0.06283185f;
        self->pitch += z * 0.06283185f;
        WrapAngle(self->pitch);
        WrapAngle(self->yaw);
    }
    func_002CB13C(self->model, self->pitch, self->yaw);
    func_0023C8D0(motion, 1, 0, D_00635488);
    if (motion->blending)
        func_0023CF94(motion);

    if (self->state < 0)
        return;
    switch ((u16)self->state) {
    case 0:
        if (func_002CABE0(self->pause, self->pauseTracks))
            self->state++;
        break;
    case 1:
        func_002CAD58(self->pause, self->pauseTracks, self->cursor);
        if (!(*buttons & 0x2000))
            func_002CAF94(self);
        break;
    case 2:
        if (func_002CAE78(self->pause, self->pauseTracks)) {
            self->state = self->next;
            func_002CAB44(self->pause, self->pauseTracks);
        }
        break;
    case 3:
        func_002CAB7C(self->pause, self->pauseTracks);
        if (!func_0026CC60()) {
            self->model->visible = 0;
            func_002EB250();
            func_002D2C3C();
            self->frames = 0;
            self->state++;
        }
        break;
    case 4:
        if (func_002D2D74() && ++self->frames >= 2) {
            ShowModel(self);
            func_002D2D18();
            func_002EB2E4();
        }
        break;
    case 6:
        func_002CAD58(self->pause, self->pauseTracks, 3);
        if (func_002CA974(self->answer, self->answerTracks))
            self->state++;
        break;
    case 7:
        func_002CAA58(self->answer, self->answerTracks, self->cursor);
        func_002CAD58(self->pause, self->pauseTracks, 3);
        if (!(*buttons & 0x2000))
            func_002CA798(self);
        break;
    case 8:
        func_002CAD58(self->pause, self->pauseTracks, 3);
        func_002CA93C(self->answer, self->answerTracks);
        self->state = self->next;
        break;
    case 9:
        func_002CAB7C(self->pause, self->pauseTracks);
        if (!func_0026CC60()) {
            self->model->visible = 0;
            func_002C211C();
            self->frames = 0;
            self->state++;
        }
        break;
    case 10:
        if (func_002C216C() && ++self->frames >= 2) {
            ShowModel(self);
            func_002C2158();
        }
        break;
    case 5:
    case 11:
        func_002CAB7C(self->pause, self->pauseTracks);
        if (!func_0026CC60())
            self->state = self->next;
        break;
    case 12:
        func_002CAB7C(self->pause, self->pauseTracks);
        func_002D9AB4();
        func_002D9B44();
        break;
    case 13:
        func_002CAB7C(self->pause, self->pauseTracks);
        if (!func_0026CC60()) {
            Name name;
            name = D_006FBA30;
            func_002085B4(&name);
            func_002D9AB4();
            func_002D9B44();
        }
        break;
    }
}
