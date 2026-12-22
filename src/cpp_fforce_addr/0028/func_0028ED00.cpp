/* Animation channels: advances the time of every slot by its play mode and applies it to the model. */
#include "common.h"

/* matching device: the slot methods are always expanded at their calls. */
#define INLINE inline __attribute__((always_inline))

enum PlayMode {
    PLAY_REWIND_LOOP = -2,
    PLAY_REWIND,
    PLAY_HOLD,
    PLAY_ONCE,
    PLAY_LOOP,
    PLAY_OFF,
    PLAY_REMOVE
};

enum { SLOT_COUNT = 32, NO_PART = -1, ANIMATION_KIND = 8 };

enum SlotFlag { SLOT_ROTATION = 1, SLOT_POSITION = 2, SLOT_SCALE = 4, SLOT_BLEND = 8, SLOT_IGNORES_PAUSE = 0x10 };

extern "C" {
void func_0038D9CC(void *, s32);
void func_0038DA38(void *, s32, s32);
void func_0038DA5C(void *, s32);
void func_0038DAC8(void *, s32, s32);
void func_0038EBB8(void *, f32, f32);
void func_0038EC34(void *, s32, f32, f32);
void func_0038F10C(void *, f32);
void func_0038F180(void *, s32, f32);
void func_0038F3CC(void *, f32);
void func_0038F440(void *, s32, f32);
void func_0038F560(void *, f32);
void func_0038F5D4(void *, s32, f32);
void func_0038F858(void *, f32, f32, f32);
void func_0038F8EC(void *, s32, f32, f32, f32);
}

struct Slots {
    void *model[SLOT_COUNT];
    s32 mode[SLOT_COUNT];
    s32 flags[SLOT_COUNT];
    s32 part[SLOT_COUNT];
    f32 step[SLOT_COUNT];
    f32 time[SLOT_COUNT];
    f32 start[SLOT_COUNT];
    f32 end[SLOT_COUNT];
    f32 rate[SLOT_COUNT];
    f32 weight[SLOT_COUNT];

    INLINE s32 has(s32 i, s32 flag) { return flags[i] & flag; }
    INLINE void seek(s32 i)
    {
        if (part[i] == NO_PART) {
            if (has(i, SLOT_ROTATION))
                func_0038F10C(model[i], time[i]);
            if (has(i, SLOT_POSITION))
                func_0038F560(model[i], time[i]);
            if (has(i, SLOT_SCALE))
                func_0038F858(model[i], time[i], 1.0f, 1.0f);
            if (has(i, SLOT_BLEND))
                func_0038F3CC(model[i], time[i]);
        } else {
            if (has(i, SLOT_ROTATION))
                func_0038F180(model[i], part[i], time[i]);
            if (has(i, SLOT_POSITION))
                func_0038F5D4(model[i], part[i], time[i]);
            if (has(i, SLOT_SCALE))
                func_0038F8EC(model[i], part[i], time[i], 1.0f, 1.0f);
            if (has(i, SLOT_BLEND))
                func_0038F440(model[i], part[i], time[i]);
        }
    }
    INLINE void playOnce(s32 i)
    {
        if (end[i] - step[i] <= time[i]) {
            time[i] = end[i];
            mode[i] = PLAY_HOLD;
        } else {
            time[i] = time[i] + step[i];
        }
    }
    INLINE void playLoop(s32 i)
    {
        if (end[i] - step[i] <= time[i])
            time[i] = start[i];
        else
            time[i] = time[i] + step[i];
    }
    INLINE void rewindOnce(s32 i)
    {
        if (time[i] <= 0.0f) {
            time[i] = 0.0f;
            mode[i] = PLAY_HOLD;
        } else {
            time[i] = time[i] - step[i];
        }
    }
    INLINE void rewindLoop(s32 i)
    {
        if (time[i] <= start[i])
            time[i] = end[i] - step[i];
        else
            time[i] = time[i] - step[i];
    }
    INLINE void apply(s32 i)
    {
        if (part[i] == NO_PART) {
            func_0038D9CC(model[i], ANIMATION_KIND);
            func_0038EBB8(model[i], rate[i], weight[i]);
        } else {
            func_0038DA38(model[i], part[i], ANIMATION_KIND);
            func_0038EC34(model[i], part[i], rate[i], weight[i]);
        }
    }
    INLINE void remove(s32 i)
    {
        if (part[i] == NO_PART)
            func_0038DA5C(model[i], ANIMATION_KIND);
        else
            func_0038DAC8(model[i], part[i], ANIMATION_KIND);
    }
};

struct Animator {
    s32 owner;
    Slots slots;
    s32 paused;
    INLINE s32 play(s32 i)
    {
        if (!paused || slots.has(i, SLOT_IGNORES_PAUSE))
            return slots.mode[i];
        return PLAY_HOLD;
    }
};

extern "C" void func_0028ED00(Animator *self)
{
    for (s32 i = 0; i < SLOT_COUNT; i++) {
        if (self->slots.model[i] && self->slots.mode[i] != PLAY_REMOVE && self->slots.mode[i] != PLAY_OFF) {
            self->slots.seek(i);
            switch (self->play(i)) {
            case PLAY_ONCE:
                self->slots.playOnce(i);
                break;
            case PLAY_REWIND_LOOP:
                self->slots.rewindLoop(i);
                break;
            case PLAY_REWIND:
                self->slots.rewindOnce(i);
                break;
            case PLAY_LOOP:
                self->slots.playLoop(i);
                break;
            case PLAY_HOLD:
                break;
            }
            self->slots.apply(i);
        } else if (self->slots.model[i] && self->slots.mode[i] == PLAY_REMOVE) {
            self->slots.remove(i);
        }
    }
}
