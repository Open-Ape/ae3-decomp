#include "common.h"

struct Pane;

/* Layout inferred from the lap timer setup and the digit stores. */
struct LapBoard {
    u8 pad00[0x40];
    f32 best[3];
    f32 time, last;
    s32 frames;
    u8 pad58[0x10];
    s32 timer;
    s32 digits[5];
};

struct Clip {
    u8 pad[8];
    f32 length;
};

struct Playback {
    u8 pad[8];
    f32 frame;
};

struct Panel {
    u8 pad00[0x28];
    Playback playback;
    u8 pad34[0x88 - 0x34];
    Clip **clip;
};

extern "C" {
int sprintf(char *, const char *, ...);
Panel *LayoutSet_findText(void *, const char *);
void AnimatedLayout_setPartFrame(Panel *, const char *, f32);
/* matching device: the caller passes the name as a pointer and the flag as a bool. */
void AnimatedLayout_showPart(Panel *, const char *, bool);
void CarLapTimer_splitTime(LapBoard *, f32);
void CarLapTimer_updateDisplay(LapBoard *, void *);
}

/* Shows the running lap time and the three best times; a finished lap stays visible and blinks for 180 frames. */
void CarLapTimer_updateDisplay(LapBoard *self, void *screen)
{
    char name[0x40], blank[0x40];
    const char *format = "figure_lap%d_%d";
    const char *blankFormat = "lap%d_haihun_%d";

    Panel *panel = LayoutSet_findText(screen, "laptime");
    CarLapTimer_splitTime(self, self->time);
    if (self->frames <= 0) {
        self->frames = 0;
    } else {
        CarLapTimer_splitTime(self, self->last);
        self->frames--;
    }
    for (s32 i = 0; i < 5; i++) {
        sprintf(name, format, 0, i + 1);
        AnimatedLayout_setPartFrame(panel, name, self->digits[i]);
        if (self->frames > 0) {
            if (self->frames % 30 >= 20)
                AnimatedLayout_showPart(panel, name, false);
            else
                AnimatedLayout_showPart(panel, name, true);
        } else {
            AnimatedLayout_showPart(panel, name, true);
        }
    }

    panel = LayoutSet_findText(screen, "car_record");
    Playback *playback = &panel->playback;
    playback->frame = self->timer > 0 ? (*panel->clip)->length - 1.0f : 0.0f;
    for (s32 i = 0; i < 3; i++) {
        bool set = true;
        if (self->best[i] == 0.0f)
            set = false;
        CarLapTimer_splitTime(self, self->best[i]);
        for (s32 j = 0; j < 5; j++) {
            sprintf(name, format, i + 1, j + 1);
            sprintf(blank, blankFormat, i + 1, j + 1);
            AnimatedLayout_setPartFrame(panel, name, self->digits[j]);
            AnimatedLayout_showPart(panel, name, set);
            AnimatedLayout_showPart(panel, blank, !set);
        }
    }
}
