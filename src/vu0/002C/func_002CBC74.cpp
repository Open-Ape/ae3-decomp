/* matching device: -mvu0-use-vf1-vf31 for the light direction. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack pairs of floating lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

static inline u128 Normalize(u128 a)
{
    v4sf v = (v4sf)a;
    v4sf t = __builtin_mips5900_vmul(15, v, v, v);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, t, 1));
    t = __builtin_mips5900_vmulf(15, v, inv, t);
    return (u128)t;
}

struct Vec4 {
    u128 q;
};
struct Matrix {
    Vec4 r[4];
    Matrix();
};
struct Name {
    u128 a, b;
};

/* Partial layouts inferred from the allocations and field accesses. */
struct Layout {
    f32 *header;
    s32 f4, f8, fC, f10, f14, f18;

    Layout()
    {
        header = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};
struct Loader {
    u8 pad;
};
struct Motion {
    u8 pad0[0x54];
    f32 rate;
};
struct Model {
    u8 pad0[0x30];
    u8 visible;
    u8 pad31[0xFC - 0x31];
    Motion *motion;
};
struct Menu {
    u8 pad0[0x20];
    u8 pauseTracks[0x100];
    u8 answerTracks[0x60];
    Model *model;
    Layout *pause;
    Layout *answer;
    s16 state, next;
    s32 cursor, m194, m198;
    f32 pitch, yaw;
    s32 m1A4;
};

extern "C" {
/* matching device: a weak loader pointer is not read ahead of its null check. */
extern Loader *D_006A3320 __attribute__((weak));
extern f32 D_00635488;
extern s32 D_00693A4C;
extern const char D_006FBCB0[], D_006FBCC0[], D_006FBCD0[], D_006FBCE0[];
extern const Name D_006FBB90, D_006FBBB0, D_006FBBD0, D_006FBBF0, D_006FBC10, D_006FBC30, D_006FBC50, D_006FBC70,
    D_006FBC90;
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Layout *, s32);
void func_0038D610(Layout *, s32);
void func_0038DA5C(Layout *, s32);
void func_002CBA0C(Layout *, void *);
void func_002CBBB8(Layout *, void *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_002405C8(u128);
void func_002405F8(u128, u128);
Model *func_00240118(const Name *, const Matrix *);
s32 func_00268B34(Model *, const Name *);
s32 func_0026AFD8(Model *, const Name *, const Name *);
s32 func_0026B4A0(Model *);
void func_0023C3D8(Motion *, const Name *);
void func_002CB13C(Model *, f32, f32);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

extern "C" s32 func_002CBC74(Menu *self)
{
    self->pause = 0;
    self->answer = 0;
    self->model = 0;

    Layout *layout = new Layout;
    self->pause = layout;
    if (!layout)
        return -1;
    s32 id = func_0038FCC4(GetLoader(), D_006FBCC0, D_006FBCB0, D_006FBCD0);
    if (!id)
        return -1;
    func_0038D2DC(layout, id);
    func_0038D610(layout, 0x1B);
    func_0038DA5C(layout, 4);
    func_002CBA0C(layout, self->pauseTracks);

    layout = new Layout;
    self->answer = layout;
    if (!layout)
        return -1;
    id = func_0038FCC4(GetLoader(), D_006FBCE0, D_006FBCB0, D_006FBCD0);
    if (!id)
        return -1;
    func_0038D2DC(layout, id);
    func_0038D610(layout, 0x1B);
    func_0038DA5C(layout, 4);
    func_002CBBB8(layout, self->answerTracks);

    self->state = -1;
    self->m194 = 0;
    self->cursor = 0;
    self->pitch = 0.12f;
    self->yaw = -2.35f;
    self->m1A4 = 0;

    Matrix place = RotY(-2.1991148f);
    place.r[3].q = MakeVec4(5.0f, -5.0f, 125.0f, 1.0f);
    func_002405C8(MakeVec4(0.3f, 0.3f, 0.3f, 1.0f));
    func_002405F8(Normalize(MakeVec4(-1.0f, 0.2f, -0.2f, 0.0f)), MakeVec4(0.7f, 0.7f, 0.7f, 0.0f));

    Name name, target;
    name = D_006FBB90;
    Model *model = func_00240118(&name, &place);
    self->model = model;
    name = D_006FBBB0;
    func_00268B34(model, &name);
    if (D_00693A4C & 2) {
        name = D_006FBBD0;
        func_00268B34(model, &name);
    } else {
        name = D_006FBBF0;
        func_00268B34(model, &name);
        name = D_006FBC10;
        func_00268B34(model, &name);
    }
    name = D_006FBC30;
    func_00268B34(model, &name);
    name = D_006FBC50;
    target = D_006FBC70;
    func_0026AFD8(model, &target, &name);
    func_0026B4A0(model);
    Motion *motion = model->motion;
    target = D_006FBC90;
    func_0023C3D8(motion, &target);
    motion->rate = D_00635488;
    model->visible = 0;
    func_002CB13C(self->model, self->pitch, self->yaw);
    return 0;
}
