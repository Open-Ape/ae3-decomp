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
void Animator_setMotion(void *, s32);
void Animator_set2Motions(void *, s32, s32, f32);
void Animator_set3Motions(void *, s32, s32, s32);
void Animator_set4Motions(void *, s32, s32, s32, s32);
void Animator_setWeight(void *, s32, f32);
void Animator_setTime(void *, s32, f32);
f32 MotionPlayer_getBlendWeight(Layer *);
}

static inline bool IsSet(s32 motion)
{
    return ~motion != 0;
}

/* Applies up to two layers, each with the motion it is blending from, to the animator. */
extern "C" void MotionLayers_applyToAnimator(Mixer *self)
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
            weight[i] = MotionPlayer_getBlendWeight(layer);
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
                    Animator_set4Motions(animator, motion[0][0], motion[0][1], motion[1][0], motion[1][1]);
                Animator_setTime(animator, 0, time[0][0]);
                Animator_setTime(animator, 1, time[0][1]);
                Animator_setTime(animator, 2, time[1][0]);
                Animator_setTime(animator, 3, time[1][1]);
                Animator_setWeight(animator, 1, weight[0]);
                Animator_setWeight(animator, 3, weight[1]);
            } else {
                if (changed[0] || changed[1])
                    Animator_set3Motions(animator, motion[0][0], motion[0][1], motion[1][0]);
                Animator_setTime(animator, 0, time[0][0]);
                Animator_setTime(animator, 1, time[0][1]);
                Animator_setTime(animator, 2, time[1][0]);
                Animator_setWeight(animator, 1, weight[0]);
                Animator_setWeight(animator, 2, 1.0f);
            }
        } else if (IsSet(motion[1][1])) {
            if (changed[0] || changed[1])
                Animator_set3Motions(animator, motion[0][0], motion[1][0], motion[1][1]);
            Animator_setTime(animator, 0, time[0][0]);
            Animator_setTime(animator, 1, time[1][0]);
            Animator_setTime(animator, 2, time[1][1]);
            Animator_setWeight(animator, 2, weight[1]);
        } else {
            if (changed[0] || changed[1])
                Animator_set2Motions(animator, motion[0][0], motion[1][0], 0.0f);
            Animator_setTime(animator, 0, time[0][0]);
            Animator_setTime(animator, 1, time[1][0]);
            Animator_setWeight(animator, 1, 1.0f);
        }
    } else if (IsSet(motion[0][0]) && !IsSet(motion[1][1])) {
        if (IsSet(motion[0][1])) {
            if (changed[0])
                Animator_set2Motions(animator, motion[0][0], motion[0][1], weight[0]);
            Animator_setTime(animator, 0, time[0][0]);
            Animator_setTime(animator, 1, time[0][1]);
            Animator_setWeight(animator, 1, weight[0]);
        } else {
            if (changed[0])
                Animator_setMotion(animator, motion[0][0]);
            Animator_setTime(animator, 0, time[0][0]);
        }
    }

    for (s32 i = 0; i < self->count; i++)
        self->layers[i].changed = 0;
}
