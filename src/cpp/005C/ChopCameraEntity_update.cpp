#include "game/entity/ChopCameraEntity.h"

/* One view of the camera. */
struct ChopCameraEntityView {
    virtual void update();
    u8 pad[12];
    u128 first, second;
};
struct Output {
    u8 pad[0x30];
    u128 first, second;
};
struct Context {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void update();
};

extern "C" {
extern const char D_00717390[], D_007173B8[], D_007173C0[];
void _ZSt20__throw_out_of_rangePKc(const char *);
}

extern "C" {
ChopCameraEntityView *ChopCameraEntity_getActiveProcess(ChopCameraEntity *);
s32 MessagePipe_takeText(void *, const char *);
void cameras_changeByName(void *, s32, f32);
Context *playerCamera_findInterface();
void *playerCamera_find();
void cameras_change(void *, s32, f32);
}

static inline ChopCameraEntityView *&at(ChopCameraEntity *self, u32 index)
{
    if (index >= (u32)(self->viewsEnd - self->views))
        _ZSt20__throw_out_of_rangePKc(D_00717390);
    return self->views[index];
}

extern "C" void ChopCameraEntity_update(ChopCameraEntity *self)
{
    ++self->frames;
    for (s32 i = 0; i < 10; ++i) {
        if (at(self, i))
            at(self, i)->update();
    }
    ChopCameraEntityView *entry = ChopCameraEntity_getActiveProcess(self);
    if (entry) {
        ((Output *)self->camera)->first = entry->first;
        ((Output *)self->camera)->second = entry->second;
    }
    if (!self->active) {
        if (MessagePipe_takeText(self->messages, D_007173B8)) {
            cameras_changeByName(&self->settings, 0, self->settings.timeEnabled);
            self->active = 1;
        }
    } else {
        playerCamera_findInterface()->update();
        if (MessagePipe_takeText(self->messages, D_007173C0)) {
            cameras_change(playerCamera_find(), 0, self->settings.timeDisabled);
            self->active = 0;
        }
    }
}
