#include "common.h"

typedef struct {
    s32 unk0;
    f32 speed;
    f32 length;
    s32 unkC;
    s32 frame;
    s32 unk14;
#ifndef VERSION_SCPS_15096
    f32 time;
#endif
    void *group;
    f32 anim_length;
    s32 start_mark;
    s32 end_mark;
    f32 anim_frame;
    s32 tenths;
    s32 seconds;
    s32 tens;
} Timer;

/* matching device: the pointer types are inferred here; the definitions use other types. */
void Layout_setFlags(void *, s32);
void Layout_clearPictureFlags(void *, s32, s32);
void Layout_setOpacity(void *, f32, u8);
void Layout_setOffset(void *, f32, f32);
void Layout_setFrame(void *, f32);
void Layout_setPictureFrame(void *, s32, f32);
void Layout_setPictureTextureFrame(void *, s32, f32);

/* Draws the cinema clock: tens of seconds, seconds and tenths, up to 15 seconds. */
void CinemaClock_draw(Timer *timer, f32 x, f32 y, f32 alpha) {
    f32 progress = timer->speed / timer->length;
    s32 frame;
    s32 seconds;

    Layout_setFlags(timer->group, 8);
    Layout_setOffset(timer->group, x, y);
    Layout_setOpacity(timer->group, alpha, 0);
    Layout_setFrame(timer->group, progress);
    if (timer->frame > 0) {
        Layout_setPictureFrame(timer->group, timer->start_mark, timer->anim_frame);
    } else {
        Layout_clearPictureFlags(timer->group, timer->start_mark, 8);
    }
    if (timer->frame < 900) {
        Layout_setPictureFrame(timer->group, timer->end_mark, timer->anim_frame);
    } else {
        Layout_clearPictureFlags(timer->group, timer->end_mark, 8);
    }
    if (timer->anim_frame >= timer->anim_length) {
        timer->anim_frame = 0.0f;
    } else {
        timer->anim_frame += 1.0f;
    }
    frame = timer->frame;
    if (frame >= 899) {
        frame = 900;
    }
    Layout_setPictureTextureFrame(timer->group, timer->tens, frame / 600);
    seconds = frame / 60;
    Layout_setPictureTextureFrame(timer->group, timer->seconds, seconds % 10);
    Layout_setPictureTextureFrame(timer->group, timer->tenths, (s32)((frame * 0.0166666657f - seconds) * 10.0f));
}
