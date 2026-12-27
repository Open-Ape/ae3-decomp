/*
 * The counter of the monkeys that are left: how it moves. The rest of the class is in status_display.cpp. This function matches
 * only with the option -fforce-addr.
 */
#include "game/menus/status_display_internal.h"

/*
 * Every frame: slides the counter in, leaves it for 240 frames and slides it out. When only one monkey is left, the jingle is
 * played once and text and monkey pulse one after the other, every 48 frames. In the last stages of the story ("tomo...",
 * "space...") the counter comes only once.
 */
void MonkeyCounter_update(MonkeyCounter *self)
{
    RETURN_WITHOUT_MONKEYS();
    Name progress = savedName(getGameValues(), NAME("stage_progress"));
    if ((strcmp("tomo", (const char *)&progress) == 0) & (strncmp("tomo", (const char *)stage_getAreaName(), 4) == 0)) {
        if (self->isDone) return;
    }
    /* matching device: the text is kept in s0 until after the comparisons. */
    register const char *space asm("s0") = "space";
    asm("" : "+r"(space));
    if ((strcmp(space, (const char *)&progress) == 0) & (strncmp(space, (const char *)stage_getAreaName(), 5) == 0)) {
        if (self->isDone) return;
    }
    asm volatile("" : : "r"(space));
    StatusValues *values = statusValues_get();
    switch (self->state) {
    case MonkeyCounter::SLIDES_IN:
        if (self->slide <= self->length * 0.5f) {
            self->textScale *= 1.32f;
            if (self->textScale >= 1.0f)
                self->textScale = 1.0f;
        }
        self->monkeyScale = 0.0f;
        if (self->slide <= 0.0f) {
            self->slide = 0.0f;
            self->state++;
            self->frames = 0.0f;
        } else {
            self->slide -= 1.0f;
        }
        self->pulse = 0;
        break;
    case MonkeyCounter::STAYS:
        if (values->monkeysLeft == 1) {
            if ((!self->jinglePlayed) & (!presentStage_isTomoOrSpaceInStory())) {
                if (StatusEnergy_opacity(D_006A3318) >= 0.78f)
                    playSound(NAME("COM3_NSYS_Last_One_Jingle"));
                self->jinglePlayed = true;
            }
        }
        self->textScale *= 0.86f;
        if (self->textScale <= 1.0f)
            self->textScale = 1.0f;
        self->pulse++;
        if (self->pulse >= MonkeyCounter::PULSE_LOOP)
            self->pulse -= MonkeyCounter::PULSE_LOOP;
        if (self->pulse == 1)
            self->textScale = 2.0f;
        if (self->pulse == 11)
            self->monkeyScale = 2.0f;
        if (self->monkeyScale >= 1.0f) {
            f32 least = 1.0f;
            self->monkeyScale *= 0.86f;
            self->monkeyScale = least >? self->monkeyScale;
        }
        if (self->frames >= 240.0f)
            self->state++;
        else
            self->frames += 1.0f;
        break;
    case MonkeyCounter::SLIDES_OUT:
        if (self->length <= self->slide) {
            self->slide = self->length;
            self->state++;
        } else {
            self->slide += 1.0f;
        }
        self->textScale *= 0.86f;
        if (self->textScale <= 1.0f)
            self->textScale = 1.0f;
        self->monkeyScale *= 0.86f;
        if (self->monkeyScale <= 1.0f)
            self->monkeyScale = 1.0f;
        break;
    case MonkeyCounter::OUTSIDE:
        self->isDone = true;
        self->slide = self->length;
        break;
    }
    for (s32 i = 0; i < MonkeyCounter::PICTURES; i++) {
        self->monkeyFrames[i] += values->monkeysLeft == 1 ? 2 : 1;
        if (self->monkeyFrames[i] >= MonkeyCounter::MONKEY_LOOP)
            self->monkeyFrames[i] -= MonkeyCounter::MONKEY_LOOP;
    }
}
