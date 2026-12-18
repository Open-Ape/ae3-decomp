#include "common.h"

/* Slot indices follow the model pointer in two groups of eight. */
typedef struct {
    void *model;
    s32 slots[16];
} Owner;

typedef struct {
    void *data;
    s32 a, b, c, d, e, reserved;
} Model;

void *_Znwj(u32);
void func_0038D280(void *);
void func_0038D2DC(void *, s32);
void func_0038D610(void *, s32);
void func_0038DA5C(void *, s32);
s32 func_0038E4BC(void **, const char *);
void func_0038F998(void *, s32, f32, f32);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
extern void *D_006A3320;
extern const char *D_006AFC38[], *D_006AFC58[];
extern const char D_006EFF80[], D_006EFF90[], D_006F0060[];

void func_00528100(Owner *self)
{
    Model *model = _Znwj(0x1C);
    model->data = 0;
    model->b = 0;
    model->a = 0;
    model->c = 0;
    model->d = 0;
    model->e = 0;
    self->model = model;
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);

    func_0038D2DC(model, func_0038FCC4(D_006A3320, D_006F0060, D_006EFF80, D_006EFF90));
    func_0038D610(model, 4);
    func_0038DA5C(self->model, 12);
    func_0038D280(self->model);
    s32 i;
    for (i = 1; i < 8; i++) {
        s32 *slots = self->slots;
        slots[i] = func_0038E4BC(self->model, D_006AFC38[i]);
        slots[i + 8] = func_0038E4BC(self->model, D_006AFC58[i]);
    }
    func_0038F998(self->model, self->slots[1], -1.0f, 1.0f);
    func_0038F998(self->model, self->slots[2], -1.0f, 1.0f);
    func_0038F998(self->model, self->slots[3], -1.0f, 1.0f);
    func_0038F998(self->model, self->slots[4], -1.0f, 1.0f);
}
