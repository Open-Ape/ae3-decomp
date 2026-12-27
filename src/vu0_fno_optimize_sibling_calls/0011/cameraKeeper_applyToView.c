#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: read the constant vector from vf0. */
register v4sf vz asm("vf0");

/* The class cameraKeeper, see camera_keeper.cpp. */
typedef struct Camera {
    u128 eye, target;
    f32 fieldOfView;
    u8 pad24[0xC];
} Camera;
typedef struct CameraKeeper {
    u8 pad00[0x10];
    Camera cameras[1];
    s32 current;
} CameraKeeper;

extern void *D_0064943C;
void SceneCamera_lookAt(void *, u128, u128, u128, f32);
void SceneCamera_setAngle(void *, f32);

/* Gives the current camera to the view. */
/* matching device: disable sibling calls to preserve the return after the last call. */
void cameraKeeper_applyToView(CameraKeeper *self)
{
    v4sf up, zero, down;
    /* matching device: reserve a vector for the two complementary lane writes. */
    __asm__("" : "=j"(up));
    void *view = D_0064943C;

    /* The two masked writes initialize all four lanes of up. */
    up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    zero = __builtin_mips5900_vsub(15, vz, vz, vz);
    down = __builtin_mips5900_vsub(15, zero, up, zero);
    Camera *camera = &self->cameras[self->current];

    u128 eye = (u128)camera->eye;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(eye));
    u128 target = (u128)camera->target;
    SceneCamera_lookAt(view, eye, target, (u128)down, 0.0f);
    SceneCamera_setAngle(view, self->cameras[self->current].fieldOfView);
}
