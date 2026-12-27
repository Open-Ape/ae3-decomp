#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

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

struct Vec {
    u128 q;
};

struct Rig {
    u128 v[4];
};

extern "C" {
f32 characterSelect_angleBetween(f32, f32, f32, f32);
void SceneCamera_setAngle(s32, f32);
void SceneCamera_lookAt(s32, u128, u128, u128, f32);
void sound_play(Name *);
f32 fastSin(f32);
f32 fastCos(f32);
void *MenuKeys_get(void *, s32);
void StepRunner_change(void *, void (*)(void));
void Layout_setFlags(s32, s32);
void Layout_clearPictureFlags(s32, s32, u32);
void Layout_setPictureTextureFrame(s32, s32, f32);
f32 getFrameScale(void);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
void simd_VectorElement_construct(Component *, u128 *, s32);
void SelectHelpPanel_draw(void *);
void BoySpecPanel_draw(void *);
void GirlSpecPanel_draw(void *);
void CharacterSelectModels_setBoyMotion(Rig *, s32);
void CharacterSelectModels_setGirlMotion(Rig *, s32);
void CharacterSelectModels_draw(Rig *);
void characterSelect_confirmGirl(void);
void characterSelect_lookAtGirl(void);
void characterSelect_lookAtBoy(void);

extern State D_006477F0;
extern Camera *D_006477F8;
extern Rig *D_006477FC;
extern Counter *D_00647800;
extern Flagged *D_00647804;
extern Flagged *D_00647808;
extern void *D_0064780C;
extern s32 D_0064943C;
extern s32 menuKeys;
extern Name D_006DE2F0;
extern Name D_006DE310;
extern s8 D_0073B2E0;
extern s8 D_0073B2E8;
extern s8 D_0073B2F0;
extern s8 D_0073B2F8;
extern f32 D_0073B300;
extern f32 D_0073B304;
extern bool D_0073B308;
extern u128 D_0073B310;
extern u128 D_0073B320;
extern Vec D_0073B330;
extern Vec D_0073B340;
}

#define GET(c) simd_Vector_get(*(c).value, (c).axis)
#define SET(c, f) do { f32 f_ = (f); u128 *p_ = (c).value; *p_ = simd_Vector_with(*p_, (c).axis, f_); } while (0)

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128) (__int128_t) __builtin_mips5900_ppacw(zw, xy);
}

static inline void SetActive(State *state, s32 on) {
    state->active = on;
}

static inline v4sf Lerp(v4sf from, v4sf to, f32 t) {
    v4sf d;
    d = __builtin_mips5900_vsub(15, to, from, d);
    d = __builtin_mips5900_vmulf(15, d, t, d);
    return __builtin_mips5900_vadd(15, from, d, d);
}

/* The girl is marked: the camera glides to her and her panel slides in; accept takes her, a direction button changes
 * to the boy. */
void characterSelect_lookAtGirl(void) {
    Counter *counter;
    Camera *cam0;
    u128 *target0;
    Camera *cam;
    u128 *target;
    f32 s;
    f32 c;
    s32 obj;
    register v4sf up asm("vf1");
    v4sf down;
    register v4sf zero asm("vf0");
    Component c1, c2, c3, c4;
    Component d1, a1, d2, a2, d3, a3, d4, a4;
    Component e1, z21, x21, z11, f1;
    Component e2, z22, x22, z12, f2;
    Rig *v;
    u128 *w;
    u128 eye1;
    u128 eye2;
    u128 *pe1;
    u128 *pe2;
    f32 fz2, fx2, fz1;
    u128 pos;
    v4sf tgt;
    v4sf vpos;
    void *pad;

    if (D_0073B2E0 == 0) {
        D_0073B2E0 = 1;
        D_0073B310 = MakeVec4(-26.0f, 12.0f, 12.0f, 0.0f);
    }
    if (D_0073B2E8 == 0) {
        D_0073B2E8 = 1;
        D_0073B320 = MakeVec4(-26.23f, 12.0f, 12.9f, 0.0f);
    }
    if (D_0073B2F0 == 0) {
        D_0073B2F0 = 1;
    }
    if (D_0073B2F8 == 0) {
        D_0073B2F8 = 1;
    }
    if (D_006477F0.active == 0) {
        D_00647804->flag = 0;
        D_0073B330.q = D_006477F8->pos;
        D_00647808->flag = 1;
        D_0073B340.q = D_006477F8->target;
        CharacterSelectModels_setGirlMotion(D_006477FC, 1);
        CharacterSelectModels_setBoyMotion(D_006477FC, 0);
#ifdef VERSION_SCPS_15096
        D_0073B304 = 0.08f;
        SetActive(&D_006477F0, 1);
        D_0073B300 = 0.0f;
        D_0073B308 = 0;
#else
        D_0073B300 = 0.0f;
        D_0073B304 = getFrameScale() * 0.08f;
        D_0073B308 = 0;
        SetActive(&D_006477F0, 1);
#endif
    }
    SelectHelpPanel_draw(D_0064780C);
    counter = D_00647800;
    Layout_setFlags(counter->group, 8);
    Layout_setPictureTextureFrame(counter->group, counter->slot, (f32) counter->value);
    if (counter->hidden != 0) {
        Layout_clearPictureFlags(counter->group, counter->slot2, 8);
    }
    BoySpecPanel_draw(D_00647804);
    GirlSpecPanel_draw(D_00647808);

    vpos = Lerp((v4sf) D_0073B330.q, (v4sf) D_0073B310, D_0073B300);
    tgt = Lerp((v4sf) D_0073B340.q, (v4sf) D_0073B320, D_0073B300);
    pos = (u128) vpos;
    if (D_0073B300 >= 1.0f) {
        D_0073B308 = 1;
        D_0073B300 = D_0073B300 - D_0073B304;
    } else if (D_0073B300 <= 1.0f) {
        D_0073B300 = D_0073B300 + D_0073B304;
    }
    if (D_0073B300 >= 0.8f) {
        D_0073B304 *= 0.74f;
    } else {
        D_0073B304 *= 0.98f;
    }
    if (D_0073B308 != 0) {
        D_0073B304 *= 0.86f;
    }

    cam0 = D_006477F8;
    cam0->pos = pos;
    cam0->target = (u128) tgt;
    target0 = &cam0->target;
    simd_VectorElement_construct(&c1, &cam0->pos, 2);
    fz2 = GET(c1);
    simd_VectorElement_construct(&c2, &cam0->pos, 0);
    fx2 = GET(c2);
    simd_VectorElement_construct(&c3, target0, 2);
    fz1 = GET(c3);
    c4.value = target0;
    c4.axis = 0;
    cam0->angle = characterSelect_angleBetween(GET(c4), fz1, fx2, fz2);

    cam = D_006477F8;
    target = &cam->target;
    s = -fastSin(cam->angle);
    c = -fastCos(cam->angle);
    d1.value = target;
    d1.axis = 0;
    simd_VectorElement_construct(&a1, &cam->pos, 0);
    SET(d1, GET(a1) - s);
    simd_VectorElement_construct(&d2, target, 1);
    simd_VectorElement_construct(&a2, &cam->pos, 1);
    SET(d2, GET(a2));
    simd_VectorElement_construct(&d3, target, 2);
    simd_VectorElement_construct(&a3, &cam->pos, 2);
    SET(d3, GET(a3) - c);
    simd_VectorElement_construct(&d4, target, 1);
    simd_VectorElement_construct(&a4, target, 1);
    SET(d4, GET(a4) + cam->height);
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    obj = D_0064943C;
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    { u128 t = cam->target; u128 p = cam->pos; SceneCamera_lookAt(obj, p, t, (u128) down, 0.0f); }
    SceneCamera_setAngle(obj, 60.0f);

    v = D_006477FC;
    eye1 = pos;
    e1.value = &v->v[2];
    e1.axis = 1;
    pe1 = &eye1;
    simd_VectorElement_construct(&z21, &v->v[0], 2);
    fz2 = GET(z21);
    simd_VectorElement_construct(&x21, &v->v[0], 0);
    fx2 = GET(x21);
    simd_VectorElement_construct(&z11, pe1, 2);
    fz1 = GET(z11);
    f1.value = pe1;
    f1.axis = 0;
    SET(e1, characterSelect_angleBetween(GET(f1), fz1, fx2, fz2));

    w = D_006477FC->v;
    e2.value = &w[3];
    e2.axis = 1;
    w = &w[1];
    eye2 = pos;
    pe2 = &eye2;
    simd_VectorElement_construct(&z22, w, 2);
    fz2 = GET(z22);
    simd_VectorElement_construct(&x22, w, 0);
    fx2 = GET(x22);
    simd_VectorElement_construct(&z12, pe2, 2);
    fz1 = GET(z12);
    f2.value = pe2;
    f2.axis = 0;
    SET(e2, characterSelect_angleBetween(GET(f2), fz1, fx2, fz2));

    CharacterSelectModels_draw(D_006477FC);
    pad = &menuKeys;
    if ((s32) MenuKeys_get(pad, 0) == 5) {
        if (D_0073B300 >= 0.99f) {
            Name name = D_006DE2F0;

            sound_play(&name);
            StepRunner_change(&D_006477F0, characterSelect_confirmGirl);
        }
    } else if ((s32) MenuKeys_get(pad, 0) == 4) {
        if (D_0073B300 >= 0.99f) {
            Name name = D_006DE310;

            sound_play(&name);
            StepRunner_change(&D_006477F0, characterSelect_lookAtBoy);
            D_00647800->value = 1;
        }
    }
}
