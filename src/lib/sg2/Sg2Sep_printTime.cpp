/* matching device: -G8 keeps the three displayed time fields relative to gp. */
#include "common.h"

/* Inferred from the sequence position display and the conversion to minutes. */
struct Track { u8 pad[0x20]; f32 position; };
extern "C" {
Track *sh_getPointer(s32);
s32 sh_isValid(s32);
s32 sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
s32 D_0072C4CC, D_0072C4D0, D_0072C4D4;
extern const char D_00727838[], D_00727860[];

void Sg2Sep_printTime(s32 id, char *out)
{
    char buf[512];
    out[0] = 0;
    if (sh_isValid(id)) {
        f32 position = sh_getPointer(id)->position;
        if (position != 0.0f) {
            f32 time = (position * 0.0020833332f) >? 0.0f;
            s32 minutes = (s32)(time * 0.016666666f) >? 0;
            D_0072C4CC = minutes;
            D_0072C4D4 = (s32)((time - (s32)time) * 1000.0f) >? 0;
            D_0072C4D0 = (s32)(time - minutes * 60) >? 0;
        }
        if (D_0072C4D4 > 500)
            sprintf(buf, D_00727838, D_0072C4CC, D_0072C4D0, D_0072C4D4);
        else
            sprintf(buf, D_00727860, D_0072C4CC, D_0072C4D0, D_0072C4D4);
        strcat(out, buf);
    }
}
}
