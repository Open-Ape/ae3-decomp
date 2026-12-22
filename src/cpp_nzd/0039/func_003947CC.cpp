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
Panel *func_002A8FFC(void *, const char *);
/* matching device: the caller also passes the name, which the callee does not read. */
void func_002A89A0(Panel *, const char *, f32);
/* matching device: the caller passes the name as a pointer and the flag as a bool. */
void func_002A88C0(Panel *, const char *, bool);
void func_0039471C(LapBoard *, f32);
void func_003947CC(LapBoard *, void *);
}

void func_003947CC(LapBoard *self, void *screen)
{
    char name[0x40], blank[0x40];
    const char *format = "figure_lap%d_%d";
    const char *blankFormat = "lap%d_haihun_%d";

    Panel *panel = func_002A8FFC(screen, "laptime");
    func_0039471C(self, self->time);
    if (self->frames <= 0) {
        self->frames = 0;
    } else {
        func_0039471C(self, self->last);
        self->frames--;
    }
    for (s32 i = 0; i < 5; i++) {
        sprintf(name, format, 0, i + 1);
        func_002A89A0(panel, name, self->digits[i]);
        if (self->frames > 0) {
            if (self->frames % 30 >= 20)
                func_002A88C0(panel, name, false);
            else
                func_002A88C0(panel, name, true);
        } else {
            func_002A88C0(panel, name, true);
        }
    }

    panel = func_002A8FFC(screen, "car_record");
    Playback *playback = &panel->playback;
    playback->frame = self->timer > 0 ? (*panel->clip)->length - 1.0f : 0.0f;
    for (s32 i = 0; i < 3; i++) {
        bool set = true;
        if (self->best[i] == 0.0f)
            set = false;
        func_0039471C(self, self->best[i]);
        for (s32 j = 0; j < 5; j++) {
            sprintf(name, format, i + 1, j + 1);
            sprintf(blank, blankFormat, i + 1, j + 1);
            func_002A89A0(panel, name, self->digits[j]);
            func_002A88C0(panel, name, set);
            func_002A88C0(panel, blank, !set);
        }
    }
}
