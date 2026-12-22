#include "common.h"

struct Track {
    u8 pad00[0x2C];
    s32 motion;
    f32 time;
    u8 pad34[8];
    s32 blend;
    u8 pad40[0x10];
};

struct Layer {
    Track tracks[4];
    u8 pad140[8];
    Track *current;
    s32 count;
    u8 active;
    u8 pad151[2];
    u8 changed;
    u8 pad154[0xC];
};

struct Mixer {
    void *animator;
    s32 count;
    Layer *layers;
};

extern "C" {
void func_0023C1D8(void *, s32);
void func_0023C41C(void *, s32, s32, f32);
void func_0023C578(void *, s32, s32, s32);
void func_0023C6DC(void *, s32, s32, s32, s32);
void func_0023C860(void *, s32, f32);
void func_0023C87C(void *, s32, f32);
f32 func_0031B1F0(Layer *);
}

static inline bool IsSet(s32 motion)
{
    return ~motion != 0;
}

/* Applies up to two layers, each with the motion it is blending from, to the animator. */
extern "C" void func_0031B7F0(Mixer *self)
{
    s32 motion[2][2];
    f32 time[2][2];
    f32 weight[2];
    bool changed[2];
    void *animator = self->animator;

    for (s32 i = 0; i < 2; i++) {
        motion[i][0] = motion[i][1] = -1;
        time[i][0] = time[i][1] = 0.0f;
        weight[i] = 0.0f;
        changed[i] = false;
    }
    for (s32 i = 0; i < self->count; i++) {
        Layer *layer = &self->layers[i];
        if (layer->active) {
            Track *track = layer->current;
            motion[i][0] = track->motion;
            time[i][0] = track->time;
            weight[i] = func_0031B1F0(layer);
            changed[i] = layer->changed != 0;
            if (track->blend == 0) {
                time[i][1] = 0.0f;
                motion[i][1] = -1;
            } else {
                Track *end = layer->tracks + layer->count;
                motion[i][1] = end[-1].motion;
                time[i][1] = end[-1].time;
            }
        }
    }

    if (IsSet(motion[0][0]) && IsSet(motion[1][0])) {
        if (IsSet(motion[0][1])) {
            if (IsSet(motion[1][1])) {
                if (changed[0] || changed[1])
                    func_0023C6DC(animator, motion[0][0], motion[0][1], motion[1][0], motion[1][1]);
                func_0023C87C(animator, 0, time[0][0]);
                func_0023C87C(animator, 1, time[0][1]);
                func_0023C87C(animator, 2, time[1][0]);
                func_0023C87C(animator, 3, time[1][1]);
                func_0023C860(animator, 1, weight[0]);
                func_0023C860(animator, 3, weight[1]);
            } else {
                if (changed[0] || changed[1])
                    func_0023C578(animator, motion[0][0], motion[0][1], motion[1][0]);
                func_0023C87C(animator, 0, time[0][0]);
                func_0023C87C(animator, 1, time[0][1]);
                func_0023C87C(animator, 2, time[1][0]);
                func_0023C860(animator, 1, weight[0]);
                func_0023C860(animator, 2, 1.0f);
            }
        } else if (IsSet(motion[1][1])) {
            if (changed[0] || changed[1])
                func_0023C578(animator, motion[0][0], motion[1][0], motion[1][1]);
            func_0023C87C(animator, 0, time[0][0]);
            func_0023C87C(animator, 1, time[1][0]);
            func_0023C87C(animator, 2, time[1][1]);
            func_0023C860(animator, 2, weight[1]);
        } else {
            if (changed[0] || changed[1])
                func_0023C41C(animator, motion[0][0], motion[1][0], 0.0f);
            func_0023C87C(animator, 0, time[0][0]);
            func_0023C87C(animator, 1, time[1][0]);
            func_0023C860(animator, 1, 1.0f);
        }
    } else if (IsSet(motion[0][0]) && !IsSet(motion[1][1])) {
        if (IsSet(motion[0][1])) {
            if (changed[0])
                func_0023C41C(animator, motion[0][0], motion[0][1], weight[0]);
            func_0023C87C(animator, 0, time[0][0]);
            func_0023C87C(animator, 1, time[0][1]);
            func_0023C860(animator, 1, weight[0]);
        } else {
            if (changed[0])
                func_0023C1D8(animator, motion[0][0]);
            func_0023C87C(animator, 0, time[0][0]);
        }
    }

    for (s32 i = 0; i < self->count; i++)
        self->layers[i].changed = 0;
}
