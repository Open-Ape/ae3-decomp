/*
 * GameLayoutSet_update: a part of src/game/screen/layout_set.cpp that stays a file of its own.
 * matching device: it needs -fforce-addr, which keeps the addresses of the lists in registers.
 */
#include "game/screen/layout_set.h"

/* matching device: the small functions are always put in where they are called. */
#define ALWAYS_INLINE inline __attribute__((always_inline))

/* What can be done with a layout: always one function for all of its pictures and one for a single picture. The frame is
 * one of the motion. */
extern "C" {
void Layout_setFlags(Layout *self, s32 flags);                    /* sets bits (PictureFlag) */
void Layout_setPictureFlags(Layout *self, s32 picture, s32 flags);
void Layout_clearFlags(Layout *self, s32 flags);                    /* takes bits away */
void Layout_clearPictureFlags(Layout *self, s32 picture, s32 flags);
void Layout_setOffset(Layout *self, f32 x, f32 y);                 /* moves away from the place in the file */
void Layout_setPictureOffset(Layout *self, s32 picture, f32 x, f32 y);
void Layout_setPlaceFrame(Layout *self, f32 frame);                    /* the place */
void Layout_setPicturePlaceFrame(Layout *self, s32 picture, f32 frame);
void Layout_setOpacityFrame(Layout *self, f32 frame);                    /* the opacity */
void Layout_setPictureOpacityFrame(Layout *self, s32 picture, f32 frame);
void Layout_setTextureFrame(Layout *self, f32 frame);                    /* the part of the texture */
void Layout_setPictureTextureFrame(Layout *self, s32 picture, f32 frame);
void Layout_setScaleFrame(Layout *self, f32 frame, f32 x, f32 y);      /* the size, times x and y */
void Layout_setPictureScaleFrame(Layout *self, s32 picture, f32 frame, f32 x, f32 y);
}

static ALWAYS_INLINE s32 hasTrack(LayoutSlots &slots, s32 i, s32 track)
{
    return slots.tracks[i] & track;
}

/* Puts the pictures where the motion has them at the time of the slot. */
static ALWAYS_INLINE void showTime(LayoutSlots &slots, s32 i)
{
    if (slots.pictures[i] == WHOLE_LAYOUT) {
        if (hasTrack(slots, i, TRACK_PLACE))
            Layout_setPlaceFrame(slots.layouts[i], slots.times[i]);
        if (hasTrack(slots, i, TRACK_TEXTURE))
            Layout_setTextureFrame(slots.layouts[i], slots.times[i]);
        if (hasTrack(slots, i, TRACK_SIZE))
            Layout_setScaleFrame(slots.layouts[i], slots.times[i], 1.0f, 1.0f);
        if (hasTrack(slots, i, TRACK_OPACITY))
            Layout_setOpacityFrame(slots.layouts[i], slots.times[i]);
    } else {
        if (hasTrack(slots, i, TRACK_PLACE))
            Layout_setPicturePlaceFrame(slots.layouts[i], slots.pictures[i], slots.times[i]);
        if (hasTrack(slots, i, TRACK_TEXTURE))
            Layout_setPictureTextureFrame(slots.layouts[i], slots.pictures[i], slots.times[i]);
        if (hasTrack(slots, i, TRACK_SIZE))
            Layout_setPictureScaleFrame(slots.layouts[i], slots.pictures[i], slots.times[i], 1.0f, 1.0f);
        if (hasTrack(slots, i, TRACK_OPACITY))
            Layout_setPictureOpacityFrame(slots.layouts[i], slots.pictures[i], slots.times[i]);
    }
}

static ALWAYS_INLINE void playOnce(LayoutSlots &slots, s32 i)
{
    if (slots.ends[i] - slots.steps[i] <= slots.times[i]) {
        slots.times[i] = slots.ends[i];
        slots.modes[i] = LAYOUT_STILL;
    } else {
        slots.times[i] = slots.times[i] + slots.steps[i];
    }
}

static ALWAYS_INLINE void playLoop(LayoutSlots &slots, s32 i)
{
    if (slots.ends[i] - slots.steps[i] <= slots.times[i])
        slots.times[i] = slots.starts[i];
    else
        slots.times[i] = slots.times[i] + slots.steps[i];
}

static ALWAYS_INLINE void playBackwards(LayoutSlots &slots, s32 i)
{
    if (slots.times[i] <= 0.0f) {
        slots.times[i] = 0.0f;
        slots.modes[i] = LAYOUT_STILL;
    } else {
        slots.times[i] = slots.times[i] - slots.steps[i];
    }
}

static ALWAYS_INLINE void playLoopBackwards(LayoutSlots &slots, s32 i)
{
    if (slots.times[i] <= slots.starts[i])
        slots.times[i] = slots.ends[i] - slots.steps[i];
    else
        slots.times[i] = slots.times[i] - slots.steps[i];
}

/* The pictures are drawn in this frame, at their places plus the offset of the slot. */
static ALWAYS_INLINE void show(LayoutSlots &slots, s32 i)
{
    if (slots.pictures[i] == WHOLE_LAYOUT) {
        Layout_setFlags(slots.layouts[i], PICTURE_SHOWN_ONCE);
        Layout_setOffset(slots.layouts[i], slots.offsetX[i], slots.offsetY[i]);
    } else {
        Layout_setPictureFlags(slots.layouts[i], slots.pictures[i], PICTURE_SHOWN_ONCE);
        Layout_setPictureOffset(slots.layouts[i], slots.pictures[i], slots.offsetX[i], slots.offsetY[i]);
    }
}

static ALWAYS_INLINE void hide(LayoutSlots &slots, s32 i)
{
    if (slots.pictures[i] == WHOLE_LAYOUT)
        Layout_clearFlags(slots.layouts[i], PICTURE_SHOWN_ONCE);
    else
        Layout_clearPictureFlags(slots.layouts[i], slots.pictures[i], PICTURE_SHOWN_ONCE);
}

static ALWAYS_INLINE s32 modeNow(LayoutSet *self, s32 i)
{
    if (!self->paused || hasTrack(self->slots, i, TRACK_IGNORES_PAUSE))
        return self->slots.modes[i];
    return LAYOUT_STILL;
}

/* Shows all slots at their times and moves the times on, each by its mode. */
extern "C" void GameLayoutSet_update(LayoutSet *self)
{
    for (s32 i = 0; i < LAYOUT_SLOT_COUNT; i++) {
        if (self->slots.layouts[i] && self->slots.modes[i] != LAYOUT_HIDDEN && self->slots.modes[i] != LAYOUT_LEFT_ALONE) {
            showTime(self->slots, i);
            switch (modeNow(self, i)) {
            case LAYOUT_ONCE:
                playOnce(self->slots, i);
                break;
            case LAYOUT_LOOP_BACKWARDS:
                playLoopBackwards(self->slots, i);
                break;
            case LAYOUT_BACKWARDS:
                playBackwards(self->slots, i);
                break;
            case LAYOUT_LOOP:
                playLoop(self->slots, i);
                break;
            case LAYOUT_STILL:
                break;
            }
            show(self->slots, i);
        } else if (self->slots.layouts[i] && self->slots.modes[i] == LAYOUT_HIDDEN) {
            hide(self->slots, i);
        }
    }
}
