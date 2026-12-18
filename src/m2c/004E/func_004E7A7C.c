/* Field and resource names are inferred from the initialization sequence. */
#include "common.h"

typedef struct Model {
    void *data;
    s32 field4, field8;
    f32 fieldC, field10, field14, field18;
} Model;

typedef struct {
    Model *models[4];
    f32 offsets[4];
    f32 counters[4];
    _Bool active, paused;
    u8 pad[2];
    f32 rate;
} Panel;

void *_Znwj(u32);
void func_0038D280(void *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(void *, s32);
void func_0038E0F4(void *, s32);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
extern void *D_006A3320;
extern const char *D_006AE380[];
extern const char *D_006AE390[];
extern const char *D_006AE3A0[];
extern const char *D_006AE3B0[];
extern const char *D_006AE3C0[];
extern const char D_006E43A8[];
extern const char D_006E43C8[];
extern s32 D_0073B500;

void func_004E7A7C(Panel *self)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        Model *model = _Znwj(sizeof(Model));
        self->models[i] = model;
        model->data = NULL;
        model->field8 = 0;
        /* matching device: order the model initialization before the resource selection. */
        __asm__("" ::: "memory");
        model->fieldC = 0;
        model->field10 = 0;
        model->field14 = 0;
        model->field4 = 0;
        switch (D_0073B500) {
        case 1: {
            Model *current = self->models[i];
            if (D_006A3320 == NULL) {
                D_006A3320 = _Znwj(1);
            }
            void *loader = D_006A3320;
            func_0038D2DC(current, func_0038FCC4(loader, D_006AE380[i], D_006E43A8, D_006E43C8));
            func_0038D610(current, 15);
            break;
        }
        case 2: {
            Model *current = self->models[i];
            if (D_006A3320 == NULL) {
                D_006A3320 = _Znwj(1);
            }
            void *loader = D_006A3320;
            func_0038D2DC(current, func_0038FCC4(loader, D_006AE390[i], D_006E43A8, D_006E43C8));
            func_0038D610(current, 15);
            break;
        }
        case 3: {
            Model *current = self->models[i];
            if (D_006A3320 == NULL) {
                D_006A3320 = _Znwj(1);
            }
            void *loader = D_006A3320;
            func_0038D2DC(current, func_0038FCC4(loader, D_006AE3A0[i], D_006E43A8, D_006E43C8));
            func_0038D610(current, 15);
            break;
        }
        case 4: {
            Model *current = self->models[i];
            if (D_006A3320 == NULL) {
                D_006A3320 = _Znwj(1);
            }
            void *loader = D_006A3320;
            func_0038D2DC(current, func_0038FCC4(loader, D_006AE3B0[i], D_006E43A8, D_006E43C8));
            func_0038D610(current, 15);
            break;
        }
        case 5: {
            Model *current = self->models[i];
            if (D_006A3320 == NULL) {
                D_006A3320 = _Znwj(1);
            }
            void *loader = D_006A3320;
            func_0038D2DC(current, func_0038FCC4(loader, D_006AE3C0[i], D_006E43A8, D_006E43C8));
            func_0038D610(current, 15);
            break;
        }
        }
        func_0038DA5C(self->models[i], 12);
        func_0038E0F4(self->models[i], 5);
        func_0038D280(self->models[i]);
        self->offsets[i] = ((f32 *)self->models[i]->data)[2] - 1.0f;
        self->counters[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        self->counters[i] = 0;
    }
    self->active = 1;
    self->paused = 0;
    self->rate = 0.001f;
}
