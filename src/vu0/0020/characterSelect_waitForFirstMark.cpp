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
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
void simd_VectorElement_construct(Component *, u128 *, s32);
void CharacterSelectModels_draw(u128 *);
void characterSelect_lookAtBoy(void);
void characterSelect_lookAtGirl(void);

extern State D_006477F0;
extern Camera *D_006477F8;
extern u128 *D_006477FC;
extern Counter *D_00647800;
extern s32 D_0064943C;
extern s32 menuKeys;
extern Name D_006DE350;
extern Name D_006DE370;

void characterSelect_waitForFirstMark(void);
}

#define GET(c) simd_Vector_get(*(c).value, (c).axis)
#define SET(c, f) do { f32 f_ = (f); u128 *p_ = (c).value; *p_ = simd_Vector_with(*p_, (c).axis, f_); } while (0)

static inline void SetActive(State *state, s32 on) {
    state->active = on;
}

/* Both characters stand there and nobody is marked yet; waits until a direction button marks the boy or the girl. */
void characterSelect_waitForFirstMark(void) {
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
    Layout_setFlags(counter->group, 8);
    Layout_setPictureTextureFrame(counter->group, counter->slot, (f32) counter->value);
    if (counter->hidden != 0) {
        Layout_clearPictureFlags(counter->group, counter->slot2, 8);
    }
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
    eye1 = D_006477F8->pos;
    e1.value = &v[2];
    e1.axis = 1;
    pe1 = &eye1;
    simd_VectorElement_construct(&z21, v, 2);
    fz2 = GET(z21);
    simd_VectorElement_construct(&x21, v, 0);
    fx2 = GET(x21);
    simd_VectorElement_construct(&z11, pe1, 2);
    fz1 = GET(z11);
    f1.value = pe1;
    f1.axis = 0;
    SET(e1, characterSelect_angleBetween(GET(f1), fz1, fx2, fz2));

    v = D_006477FC;
    eye2 = D_006477F8->pos;
    e2.value = &v[3];
    e2.axis = 1;
    v = &v[1];
    pe2 = &eye2;
    simd_VectorElement_construct(&z22, v, 2);
    fz2 = GET(z22);
    simd_VectorElement_construct(&x22, v, 0);
    fx2 = GET(x22);
    simd_VectorElement_construct(&z12, pe2, 2);
    fz1 = GET(z12);
    f2.value = pe2;
    f2.axis = 0;
    SET(e2, characterSelect_angleBetween(GET(f2), fz1, fx2, fz2));

    CharacterSelectModels_draw(D_006477FC);
    if ((s32) MenuKeys_get(&menuKeys, 0) != 5) {
        if ((s32) MenuKeys_get(&menuKeys, 0) == 4) {
            Name name = D_006DE350;

            sound_play(&name);
            StepRunner_change(&D_006477F0, characterSelect_lookAtBoy);
            D_00647800->value = 1;
        } else if ((s32) MenuKeys_get(&menuKeys, 0) == 3) {
            Name name = D_006DE370;

            sound_play(&name);
            StepRunner_change(&D_006477F0, characterSelect_lookAtGirl);
            D_00647800->value = 2;
        }
    }
}
