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
    void *model;
    void *model2;
};

extern "C" {
f32 characterSelect_angleBetween(f32, f32, f32, f32);
void SceneCamera_setAngle(s32, f32);
void screenFade_fromBlack(f32);
void Puppet_setPosition(void *, void *);
void SceneCamera_lookAt(s32, u128, u128, u128, f32);
void sound_play(Name *);
f32 fastSin(f32);
f32 fastCos(f32);
void *MenuKeys_get(void *, s32);
void StepRunner_change(void *, void (*)(void));
void Layout_setFlags(s32, s32);
void Layout_clearPictureFlags(s32, s32, u32);
void Layout_setOpacity(s32, f32, u8);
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
void characterSelect_waitForFirstMark(void);
void characterSelect_moveCameraIn(void);

extern State D_006477F0;
extern Camera *D_006477F8;
extern Rig *D_006477FC;
extern Counter *D_00647800;
extern Flagged *D_00647804;
extern Flagged *D_00647808;
extern void *D_0064780C;
extern s32 D_0064943C;
extern s32 menuKeys;
extern s8 D_0073B350;
extern s8 D_0073B358;
extern s8 D_0073B360;
extern f32 D_0073B368;
extern f32 D_0073B36C;
extern f32 D_0073B370;
extern f32 D_0073B374;
extern u128 D_0073B380;
extern u128 D_0073B390;
extern u128 D_0073B3A0;
extern bool D_0073B3B0;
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

#define SETCAM(n, P, T) \
    cam0##n = D_006477F8; \
    P; \
    T; \
    target0##n = &cam0##n->target; \
    simd_VectorElement_construct(&c1##n, &cam0##n->pos, 2); \
    fz2 = GET(c1##n); \
    simd_VectorElement_construct(&c2##n, &cam0##n->pos, 0); \
    fx2 = GET(c2##n); \
    simd_VectorElement_construct(&c3##n, target0##n, 2); \
    fz1 = GET(c3##n); \
    c4##n.value = target0##n; \
    c4##n.axis = 0; \
    cam0##n->angle = characterSelect_angleBetween(GET(c4##n), fz1, fx2, fz2);

#define UPDATECAM(n) \
    cam##n = D_006477F8; \
    target##n = &cam##n->target; \
    s = -fastSin(cam##n->angle); \
    c = -fastCos(cam##n->angle); \
    d1##n.value = target##n; \
    d1##n.axis = 0; \
    simd_VectorElement_construct(&a1##n, &cam##n->pos, 0); \
    SET(d1##n, GET(a1##n) - s); \
    simd_VectorElement_construct(&d2##n, target##n, 1); \
    simd_VectorElement_construct(&a2##n, &cam##n->pos, 1); \
    SET(d2##n, GET(a2##n)); \
    simd_VectorElement_construct(&d3##n, target##n, 2); \
    simd_VectorElement_construct(&a3##n, &cam##n->pos, 2); \
    SET(d3##n, GET(a3##n) - c); \
    simd_VectorElement_construct(&d4##n, target##n, 1); \
    simd_VectorElement_construct(&a4##n, target##n, 1); \
    SET(d4##n, GET(a4##n) + cam##n->height); \
    up = __builtin_mips5900_vsub(13, zero, zero, up); \
    down##n = __builtin_mips5900_vsub(15, zero, zero, down##n); \
    obj = D_0064943C; \
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up); \
    down##n = __builtin_mips5900_vsub(15, down##n, up, down##n); \
    { u128 t = cam##n->target; u128 p = cam##n->pos; SceneCamera_lookAt(obj, p, t, (u128) down##n, 0.0f); } \
    SceneCamera_setAngle(obj, 60.0f);

/* Places the boy and the girl and moves the camera towards them while the title of the screen becomes visible. */
void characterSelect_moveCameraIn(void) {
    Counter *counter;
    Camera *cam0A, *cam0B;
    u128 *target0A, *target0B;
    Camera *camA, *camB;
    u128 *targetA, *targetB;
    f32 s;
    f32 c;
    s32 obj;
    register v4sf up asm("vf1");
    v4sf downA, downB;
    register v4sf zero asm("vf0");
    Component p0, p1, p2, p3, p4, p5;
    Component c1A, c2A, c3A, c4A;
    Component d1A, a1A, d2A, a2A, d3A, a3A, d4A, a4A;
    Component e1, z21, x21, z11, f1;
    Component e2, z22, x22, z12, f2;
    Component c1B, c2B, c3B, c4B;
    Component d1B, a1B, d2B, a2B, d3B, a3B, d4B, a4B;
    Rig *v;
    u128 *w;
    u128 eye1;
    u128 eye2;
    u128 *pe1;
    u128 *pe2;
    f32 fz2, fx2, fz1;
    u128 pos;
    v4sf vpos;

    if (D_0073B350 == 0) {
        D_0073B350 = 1;
        D_0073B380 = MakeVec4(37.7f, 12.0f, -13.4f, 0.0f);
    }
    if (D_0073B358 == 0) {
        D_0073B358 = 1;
        D_0073B390 = MakeVec4(-17.0f, 12.0f, 4.2f, 0.0f);
    }
    if (D_0073B360 == 0) {
        D_0073B360 = 1;
        D_0073B3A0 = MakeVec4(-45.9f, 12.0f, 26.3f, 0.0f);
    }
    if (D_006477F0.active == 0) {
        Rig *rig;
        Rig *rig2;
        u128 *q;

        screenFade_fromBlack(0.3f);
        CharacterSelectModels_setGirlMotion(D_006477FC, 0);
        CharacterSelectModels_setBoyMotion(D_006477FC, 0);
        rig = D_006477FC;
        p0.value = &rig->v[0];
        p0.axis = 0;
        SET(p0, -42.6f);
        simd_VectorElement_construct(&p1, &rig->v[0], 1);
        SET(p1, 0.0f);
        simd_VectorElement_construct(&p2, &rig->v[0], 2);
        SET(p2, 17.8f);
        Puppet_setPosition(rig->model, rig);
        rig2 = D_006477FC;
        q = &rig2->v[1];
        p3.value = q;
        p3.axis = 0;
        SET(p3, -34.9f);
        simd_VectorElement_construct(&p4, q, 1);
        SET(p4, 0.0f);
        simd_VectorElement_construct(&p5, q, 2);
        SET(p5, 27.9f);
        Puppet_setPosition(rig2->model2, rig2);
        D_00647800->value = 0;
        D_0073B370 = 0.0f;
        D_0073B368 = 0.001f;
#ifdef VERSION_SCPS_15096
        D_0073B36C = 0.03f;
        D_0073B374 = 1.0f;
        SetActive(&D_006477F0, 1);
#else
        D_0073B36C = getFrameScale() * 0.03f;
        SetActive(&D_006477F0, 1);
        D_0073B374 = 1.0f;
#endif
        D_0073B3B0 = 0;
    }

    vpos = Lerp((v4sf) D_0073B380, (v4sf) D_0073B390, D_0073B368);
    pos = (u128) vpos;
    if (D_0073B368 >= 1.0f) {
        D_0073B3B0 = 1;
        D_0073B368 = D_0073B368 - D_0073B36C;
    } else if (D_0073B368 <= 1.0f) {
        D_0073B368 = D_0073B368 + D_0073B36C;
    }
    if (D_0073B3B0 != 0) {
        D_0073B36C *= 0.86f;
    } else if (D_0073B368 >= 0.8f) {
        D_0073B36C *= 0.935f;
    } else {
        D_0073B36C *= 0.98f;
    }

    SETCAM(A, cam0A->target = D_0073B3A0, cam0A->pos = pos)
    UPDATECAM(A)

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
    { f32 t = D_0073B368; Layout_setOpacity(D_00647800->group, t, 0); }
    counter = D_00647800;
    Layout_setFlags(counter->group, 8);
    Layout_setPictureTextureFrame(counter->group, counter->slot, (f32) counter->value);
    if (counter->hidden != 0) {
        Layout_clearPictureFlags(counter->group, counter->slot2, 8);
    }
    if ((s32) (D_0073B368 * 100.0f) == 100) {
        SETCAM(B, cam0B->target = D_0073B3A0, cam0B->pos = D_0073B390)
        UPDATECAM(B)
        StepRunner_change(&D_006477F0, characterSelect_waitForFirstMark);
    }
}
