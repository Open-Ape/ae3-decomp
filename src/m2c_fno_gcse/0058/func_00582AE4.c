#include "common.h"

/* The callback and its adjustment form the two words at +0x2C and +0x30. */
typedef void (*Callback)();
typedef struct {
    u8 pad[0x2C];
    Callback callback;
    s32 adjustment;
} Action;
typedef struct { u8 pad[0xC]; Action *action; } Owner;
typedef struct {
    f32 a, b, c, d, e, f;
    s32 flags;
    f32 g, h;
} Params;
typedef struct { u8 pad[0x204]; Params params; } Camera;

extern const f32 D_00635488;
extern s32 D_00709F5C, D_0070A014;
void func_00582490();
void func_00582950();

/* matching device: -fno-gcse preserves the second callback comparison and reload. */
void func_00582AE4(Owner *self, Camera *camera)
{
    Action *action = self->action;
    camera->params.flags &= ~0xC0;
    Callback cb = action->callback;
    Params *p = &camera->params;

    if (cb == func_00582490 && (action->adjustment == D_00709F5C || !cb)) {
        camera->params.h = 0.2f;
        camera->params.b = 0.2f;
        camera->params.e = 0.2f;
        camera->params.c = 0.05f;
        camera->params.f = 0.05f;
        camera->params.a = 10.0f;
        camera->params.d = 5.0f;
        camera->params.g = 50.0f;
        return;
    }
    if (action->callback == func_00582950 && (action->adjustment == D_0070A014 || !action->callback)) {
        p->b = 0.2f;
        p->g = 50.0f;
        p->a = 14.0f;
        p->f = 0.1f;
        p->c = 0.1f;
        p->d = 16.0f;
        p->h = D_00635488 * 10.0f;
        p->e = 0.2f;
    }
}
