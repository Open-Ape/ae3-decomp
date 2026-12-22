/* Send an actor's playback slots to its motion mixer: one motion, two blended motions, or both slots with their own
   blends. The mixer is reset only when a slot changed or it holds other motions. */
#include "common.h"

/* Inferred from the name lookup and the two playback slots at offset 0xD8. */
struct Slot {
    u8 pad[0x24];
    struct Playback { s32 id; f32 time; } current, previous;
    f32 blend;
    s32 channel;
    f32 duration, step;
    u8 pad44[4];
    bool changed;
    u8 pad49[3];
};

struct Actor;
struct Listener {
    virtual void motionSet(Actor *, s32 count);
};
struct Mixer;
struct Model { u8 pad[0xFC]; Mixer *mixer; };
struct Detail { s32 id; s32 pad[4]; };
struct Settings { u8 pad[0x18]; Detail detail[3]; };

struct Actor {
    u8 pad[0x10];
    Listener *listener;
    Settings *settings;
    s32 pad18;
    Model *model;
    u8 pad20[0x74];
    s32 kind, detail;
    u8 pad9C[0x3C];
    Slot slots[2];
    s32 active;
    u8 pad174[2];
    bool waiting;
};

extern "C" {
/* matching device: the result is a flag, so the caller tests it without a mask. */
bool func_00275ED4(Actor *, s32);
void func_0023C1D8(Mixer *, s32);
/* matching device: the definition names the two motions as pointers; the actor stores them as numbers. */
void func_0023C41C(Mixer *, s32, s32, f32);
void func_0023C6DC(Mixer *, s32, s32, s32, s32);
void func_0023C860(Mixer *, s32, f32);
void func_0023C87C(Mixer *, s32, f32);
s32 func_0023CAA4(Mixer *, s32);
void func_002767F4(Actor *self);
}

static inline void notify(Actor *self, s32 count)
{
    if (self->listener)
        self->listener->motionSet(self, count);
}

void func_002767F4(Actor *self)
{
    const Detail *detail = 0;
    switch (self->kind) {
    case 0:
        break;
    case 1:
        detail = &self->settings->detail[0];
        break;
    case 2:
        detail = &self->settings->detail[1];
        break;
    case 3:
        detail = &self->settings->detail[2];
        break;
    }
    if (detail && detail->id != self->detail)
        return;
    if (self->waiting && !func_00275ED4(self, 1))
        return;

    Mixer *mixer = self->model->mixer;
    if (self->active >= 2) {
        s32 first = self->slots[0].current.id;
        if (first < 0)
            return;
        s32 second = self->slots[1].current.id;
        if (second < 0)
            return;
        s32 firstOld = self->slots[0].previous.id;
        s32 secondOld = self->slots[1].previous.id;
        if (firstOld < 0)
            firstOld = first;
        if (secondOld < 0)
            secondOld = second;
        if (self->slots[0].changed || self->slots[1].changed
            || func_0023CAA4(mixer, 0) != self->slots[0].current.id || func_0023CAA4(mixer, 1) != firstOld
            || func_0023CAA4(mixer, 2) != self->slots[1].current.id || func_0023CAA4(mixer, 3) != secondOld) {
            func_0023C6DC(mixer, self->slots[0].current.id, firstOld, self->slots[1].current.id, secondOld);
            notify(self, 3);
        }
        func_0023C860(mixer, 1, self->slots[0].blend);
        func_0023C860(mixer, 2, 1.0f);
        func_0023C860(mixer, 3, self->slots[1].blend);
        func_0023C87C(mixer, 0, self->slots[0].current.time);
        func_0023C87C(mixer, 1, self->slots[0].previous.time);
        func_0023C87C(mixer, 2, self->slots[1].current.time);
        func_0023C87C(mixer, 3, self->slots[1].previous.time);
    } else {
        Slot &slot = self->slots[0];
        if (self->slots[0].blend == 0.0f) {
            if (self->slots[0].current.id < 0)
                return;
            if (self->slots[0].changed || func_0023CAA4(mixer, 0) != self->slots[0].current.id) {
                func_0023C1D8(mixer, self->slots[0].current.id);
                notify(self, 1);
            }
            func_0023C860(mixer, slot.channel + 1, 0.0f);
            s32 channel = slot.channel;
            func_0023C87C(mixer, channel, slot.current.time);
        } else {
            if (self->slots[0].current.id < 0 || self->slots[0].previous.id < 0)
                return;
            if (self->slots[0].changed || func_0023CAA4(mixer, 0) != self->slots[0].current.id
                || func_0023CAA4(mixer, 1) != self->slots[0].previous.id) {
                func_0023C41C(mixer, slot.current.id, slot.previous.id, slot.blend);
                notify(self, 1);
            }
            Mixer *target = mixer;
            /* matching device: a separate copy of the mixer keeps its argument move in the delay slot. */
            asm("" : "+r"(target));
            func_0023C860(target, 1, slot.blend);
            f32 time = slot.current.time;
            func_0023C87C(mixer, slot.channel, time);
            func_0023C87C(mixer, slot.channel + 1, slot.previous.time);
        }
    }
    self->slots[0].changed = false;
    self->slots[1].changed = false;
}
