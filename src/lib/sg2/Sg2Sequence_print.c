/* matching device: -G8 keeps the three cached time fields relative to gp. */
#include "common.h"

/* Slot size and fields inferred from the initialization loop and display formats. */
typedef struct {
    s32 state, field4, module;
    u8 pad[0x14];
    s32 denominator, numerator, beat, bar;
    f64 bpm, period, field40, position, field50, elapsed;
    u8 gap[0x18];
    f64 speed;
} Slot;

extern Slot D_0074E440[8];
extern const char D_00727978[], D_007279B0[], D_007279E8[], D_00727A20[], D_00727A38[];
s32 D_0072C578, D_0072C57C, D_0072C580;

s32 sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
void Sg2Mod_print(s32, char *, s32);

void Sg2Sequence_print(s32 index, char *out)
{
    char buf[512];
    out[0] = 0;
    Slot *p = &D_0074E440[index];
    s32 tick = 0;
    s32 pos = (s32)p->position;
    s32 period = (s32)p->period;

    if (pos)
        tick = pos % period;

    sprintf(buf, D_00727978, p->numerator, p->denominator, p->bar, p->beat, tick);
    strcat(out, buf);

    if (index >= 0 && p->position != 0.0 && p->speed != 0.0) {
        f64 time = p->elapsed;
        time *= (1.0 / 60.0);
        if (time < 0.0)
            time = 0.0;
        s32 minutes = (s32)(time * (1.0 / 60.0));
        if (minutes < 0)
            minutes = 0;
        D_0072C578 = minutes;
        s32 seconds = (s32)(time - minutes * 60);
        D_0072C57C = seconds < 0 ? 0 : seconds;
        s32 ms = (s32)((time - (s32)time) * 1000.0);
        D_0072C580 = ms < 0 ? 0 : ms;
    }

    if (D_0072C580 > 500)
        sprintf(buf, D_007279E8, p->bpm, D_0072C578, D_0072C57C, D_0072C580);
    else
        sprintf(buf, D_007279B0, p->bpm, D_0072C578, D_0072C57C, D_0072C580);
    strcat(out, buf);
    sprintf(buf, D_00727A20, p->speed);
    strcat(out, buf);
    sprintf(buf, D_00727A38, index, p->module);
    strcat(out, buf);

    s32 beat = p->beat;
    D_0072C578 = p->state == 2 ? beat : 0;
    Sg2Mod_print(D_0074E440[index].module, buf, D_0072C578);
    strcat(out, buf);
}
