/* Update the attached model: play at the given speed (and queue its named motion) while the timer runs,
 * otherwise stop; then step the model. */
#include "common.h"

struct Name {
    u128 a, b;
};

struct Motion {
    u8 data[0x40];
};

struct Model {
    u8 pad0[0xF0];
    u8 playing;
};

struct Self {
    u8 pad0[0x240];
    f32 timer;
    u8 pad244[0xC];
    Model *model;
    u8 pad254[0x298 - 0x254];
    u8 queue[4];
};

extern "C" {
extern const Name D_00701DB0;
void func_00277118(Model *m, s32 a, f32 speed);
Motion func_00277E6C(Model *m, const Name &n);
void *func_001652A8(void *q);
void func_0015DF6C(void *q, const Motion &m);
void func_00278014(Model *m);
void func_002782D0(Model *m);
void func_002782E0(Model *m);
void func_00278550(Model *m);
void func_002EFD04(Self *self, f32 speed);
}

void func_002EFD04(Self *self, f32 speed)
{
    if (self->timer > 0.0f) {
        func_00277118(self->model, 0, speed);
        Model *md = self->model;
        md->playing = 1;
        Motion m = func_00277E6C(md, Name(D_00701DB0));
        func_0015DF6C(func_001652A8(self->queue), m);
    } else {
        func_00277118(self->model, 0, 0.0f);
        self->model->playing = 0;
    }
    func_00278014(self->model);
    func_002782D0(self->model);
    func_002782E0(self->model);
    func_00278550(self->model);
}
