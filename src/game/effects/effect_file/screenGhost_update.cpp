/* A function of effect_file.cpp in a file of its own: it does not match next to the others yet. */
#include "game/effects/effect_file.h"

struct Renderer {
    u8 unknown_00[0x30];
    void *lastPictureQueue;     /* 0x30 */
};

extern "C" {
extern f32 screenGhost_timeLeft, screenGhost_duration, screenGhost_strength, screenGhost_scale;
extern s32 screenGhost_color;
extern f32 game_pictureTime;          /* seconds per field */
extern Renderer *renderContexts;
f32 pulse_shape(f32 time);
void drawZoomedPicture(void *queue, s32 alpha, s32 color, f32 scale);   /* draws the last picture, larger or smaller */
}

/* Called in each field: draws the last picture over the new one, stronger until the middle of the duration and then weaker. */
extern "C" void screenGhost_update(void)
{
    f32 before = screenGhost_timeLeft;
    if (before != 0.0f) {
        f32 field = game_pictureTime;
        /* matching device: the address of the duration is begun in t7 after the length of a field is loaded. */
        register unsigned int high asm("t7");
        asm("lui %0,%%hi(screenGhost_duration)" : "=r"(high) : "f"(field));
        f32 timeLeft = before - field;
        f32 duration;
        /* matching device: the duration is loaded after the subtraction. */
        asm("lwc1 %0,%%lo(screenGhost_duration)(%1)" : "=f"(duration) : "r"(high) : "memory");
        timeLeft = timeLeft >? 0.0f;
        screenGhost_timeLeft = timeLeft;
        f32 shape = pulse_shape(timeLeft / duration);
        f32 strength = screenGhost_strength * shape;
        /* matching device: the number stays in f1 until it becomes an integer. */
        register f32 rest asm("$f1") = (1.0f - strength) * 128.0f;
        s32 alpha = (s32)rest;
        alpha = 128 - alpha;

        drawZoomedPicture(renderContexts->lastPictureQueue, alpha, screenGhost_color, screenGhost_scale);
    }
}
