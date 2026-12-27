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
extern Loader *boss_cutinLoader __attribute__((weak));
extern f32 game_pictureTime;
extern s32 D_00693A4C;
extern const char D_006FBCB0[], D_006FBCC0[], D_006FBCD0[], D_006FBCE0[];
extern const Name D_006FBB90, D_006FBBB0, D_006FBBD0, D_006FBBF0, D_006FBC10, D_006FBC30, D_006FBC50, D_006FBC70,
    D_006FBC90;
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *);
void Layout_setFile(Layout *, s32);
void Layout_createSprites(Layout *, s32);
void Layout_clearFlags(Layout *, s32);
void mgsPauseMenu_findLineTracks(Layout *, void *);
void mgsPauseMenu_findAnswerTracks(Layout *, void *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
void screenModels_setAmbient(u128);
void screenModels_setDirectional(u128, u128);
Model *screenModels_create(const Name *, const Matrix *);
s32 Model_attach(Model *, const Name *);
s32 Model_replaceTexture(Model *, const Name *, const Name *);
s32 Model_createSimulations(Model *);
void Animator_setMotionByName(Motion *, const Name *);
void mgsPauseMenu_placeModel(Model *, f32, f32);
}

static inline Loader *GetLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new Loader;
    return boss_cutinLoader;
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* Loads the pictures of the pause menu and dresses the hero's figure that stands beside it; returns -1 if a layout is
 * missing. */
extern "C" s32 mgsPauseMenu_initialize(Menu *self)
{
    self->pause = 0;
    self->answer = 0;
    self->model = 0;

    Layout *layout = new Layout;
    self->pause = layout;
    if (!layout)
        return -1;
    s32 id = LayoutFinder_find(GetLoader(), D_006FBCC0, D_006FBCB0, D_006FBCD0);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1B);
    Layout_clearFlags(layout, 4);
    mgsPauseMenu_findLineTracks(layout, self->pauseTracks);

    layout = new Layout;
    self->answer = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(), D_006FBCE0, D_006FBCB0, D_006FBCD0);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1B);
    Layout_clearFlags(layout, 4);
    mgsPauseMenu_findAnswerTracks(layout, self->answerTracks);

    self->state = -1;
    self->m194 = 0;
    self->cursor = 0;
    self->pitch = 0.12f;
    self->yaw = -2.35f;
    self->m1A4 = 0;

    Matrix place = RotY(-2.1991148f);
    place.r[3].q = MakeVec4(5.0f, -5.0f, 125.0f, 1.0f);
    screenModels_setAmbient(MakeVec4(0.3f, 0.3f, 0.3f, 1.0f));
    screenModels_setDirectional(Normalize(MakeVec4(-1.0f, 0.2f, -0.2f, 0.0f)), MakeVec4(0.7f, 0.7f, 0.7f, 0.0f));

    Name name, target;
    name = D_006FBB90;
    Model *model = screenModels_create(&name, &place);
    self->model = model;
    name = D_006FBBB0;
    Model_attach(model, &name);
    if (D_00693A4C & 2) {
        name = D_006FBBD0;
        Model_attach(model, &name);
    } else {
        name = D_006FBBF0;
        Model_attach(model, &name);
        name = D_006FBC10;
        Model_attach(model, &name);
    }
    name = D_006FBC30;
    Model_attach(model, &name);
    name = D_006FBC50;
    target = D_006FBC70;
    Model_replaceTexture(model, &target, &name);
    Model_createSimulations(model);
    Motion *motion = model->motion;
    target = D_006FBC90;
    Animator_setMotionByName(motion, &target);
    motion->rate = game_pictureTime;
    model->visible = 0;
    mgsPauseMenu_placeModel(self->model, self->pitch, self->yaw);
    return 0;
}
