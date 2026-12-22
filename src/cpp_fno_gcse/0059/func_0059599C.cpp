#include "common.h"

/* Layouts inferred from the field accesses. Field names are guesses. */
struct State {
    void open() asm("func_005942BC");
};
typedef void (State::*Handler)();

struct Settings {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28;
};
struct Camera { u8 pad[0x204]; Settings settings; };
struct Action {
    u8 pad[0x30];
    Handler state;
#ifdef VERSION_SCPS_15096
    u8 pad38[0x54];
#else
    u8 pad38[0x60];
#endif
    f32 time;
};
struct Self { u8 pad[0xC]; Action *action; };

/* matching device: this file is built with -fno-gcse, so both branches load the handler again. */
extern "C" {
extern f32 D_00635488;

void func_0059599C(Self *self, Camera *camera)
{
    Action *action = self->action;
    Settings *settings = &camera->settings;
    if (action->state == &State::open) {
        camera->settings.f10 = camera->settings.f4 = 0.3f;
        camera->settings.f1C = 65.0f;
        camera->settings.f20 = 0.2f;
        camera->settings.f0 = 10.0f;
        camera->settings.fC = 30.0f;
        camera->settings.f8 = 1.5f;
        camera->settings.f14 = 2.0f;
        f32 &time = action->time;
        time -= D_00635488;
        if (time <= 0.0f) {
            camera->settings.f24 = 0.0f;
            camera->settings.f28 = D_00635488 * 90.0f;
        }
    } else if (action->state == &State::open) {
        settings->f20 = D_00635488 * 30.0f;
        settings->f24 = 0.0f;
        settings->f1C = 55.0f;
        settings->f28 = D_00635488 * 60.0f;
    }
}
}
