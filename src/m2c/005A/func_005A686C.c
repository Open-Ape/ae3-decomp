#include "common.h"

/* Next state: a function and an adjustment, as stored at D_007100C8. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x3D0];
    u8 sound[0x450 - 0x3D0];
    s32 f450;
    u8 pad454[0x48C - 0x454];
    s32 flags;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    u8 pad34;
    u8 landed;
    u8 pad36[0x40 - 0x36];
    s32 count;
} Self;

typedef struct {
    u8 pad0[0x34];
    f32 zoom;
} Camera;
typedef struct {
    u8 pad0[0x148];
    Camera *camera;
} Rig;
typedef struct {
    u8 pad0[8];
    Rig *rig;
} Scene;

f32 func_0034522C(Body *);
Scene *func_00344D90(Body *);
f32 func_00344DC4(Body *);
void func_00348C24(void *, s32);
s32 func_00344E14(Body *);
void *func_00351218(Self *);
s32 func_00325E2C(Body *);
void *func_00326030(Body *);
extern const Handler D_007100C8;

/* Fall state: counts down the fall, zooms the camera once the body drops fast, plays the landing sound once and
 * switches to the next state on landing; otherwise spawns the follow-up effect when the body allows it. */
s32 func_005A686C(Self *self)
{
    Body *body = self->body;

    if (--self->count == 0) {
        body->flags &= ~0x1000;
    } else if (self->count > 0) {
        body->f450 = 0;
        if (func_0034522C(body) > 0.5f) {
            func_00344D90(body)->rig->camera->zoom = 1.25f;
        }
    }
    if (!self->landed && func_00344DC4(body) >= 16.0f) {
        func_00348C24(body->sound, 3);
        self->landed = 1;
    }
    if (func_00344E14(body)) {
        self->next = D_007100C8;
        return (s32)func_00351218(self);
    }
    {
        Body *b = self->body;
        return func_00325E2C(b) ? (s32)func_00326030(b) : 0;
    }
}
