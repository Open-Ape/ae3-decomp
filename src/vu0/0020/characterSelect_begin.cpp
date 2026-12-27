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
void characterSelect_begin(void);
void characterSelect_moveCameraIn(void);
void screenFade_toBlack(f32);
void SceneCamera_setAngle(s32, f32);
void SceneCamera_lookAt(s32, u128, u128, u128, f32);
f32 fastSin(f32);
f32 fastCos(f32);
void StepRunner_change(void *, void (*)(void));
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
void simd_VectorElement_construct(Component *, u128 *, s32);
extern State D_006477F0;
extern Camera *D_006477F8;
extern s32 D_0064943C;
}

#define GET(c) simd_Vector_get(*(c).value, (c).axis)
#define SET(c, f) do { \
    f32 f_ = (f); \
    u128 *p_ = (c).value; \
    *p_ = simd_Vector_with(*p_, (c).axis, f_); \
} while (0)

/* First step of the choice: makes the screen black at once, sets the camera and changes to the camera movement. */
void characterSelect_begin(void)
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
        screenFade_toBlack(0.0f);
        D_006477F0.active = true;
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
    {
        u128 look = cam->target;
        u128 pos = cam->pos;
        SceneCamera_lookAt(obj, pos, look, (u128)down, 0.0f);
    }
    SceneCamera_setAngle(obj, 60.0f);
    StepRunner_change(&D_006477F0, characterSelect_moveCameraIn);
}
