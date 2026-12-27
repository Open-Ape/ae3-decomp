/* A function of effect_file.cpp in a file of its own: it does not match next to the others yet. */
#include "game/effects/effect_file.h"

extern "C" {
extern f32 screenDarkness_timeLeft, screenDarkness_duration, screenDarkness_strength;
extern f32 game_pictureTime;          /* seconds per field */
f32 pulse_shape(f32 time);
}

/* Called in each field: the picture gets darker until the middle of the duration and then lighter again. */
extern "C" void screenDarkness_update(void)
{
    f32 before = screenDarkness_timeLeft;
    if (before != 0.0f) {
        f32 field = game_pictureTime;
        /* matching device: the address of the duration is begun in t7 after the length of a field is loaded. */
        register unsigned int high asm("t7");
        asm("lui %0,%%hi(screenDarkness_duration)" : "=r"(high) : "f"(field));
        f32 timeLeft = before - field;
        f32 duration;
        /* matching device: the duration is loaded after the subtraction. */
        asm("lwc1 %0,%%lo(screenDarkness_duration)(%1)" : "=f"(duration) : "r"(high) : "memory");
        timeLeft = timeLeft >? 0.0f;
        screenDarkness_timeLeft = timeLeft;
        screen_darken(screenDarkness_strength * pulse_shape(timeLeft / duration));
    }
}
