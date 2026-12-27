#include "common.h"

extern char D_0072C518[], D_0072C550[];
s32 Sg2Iop_getVoiceEnvelope(s32);
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);

/* Writes the envelope levels of all 48 voices as text for the sound bank monitor. */
void Sg2Slot_printEnvelopes(char *out)
{
    char tmp[16];
    s32 i = 0;
    s32 columns = 12;
    *out = 0;
    do {
        s32 next = i + 1;
        sprintf(tmp, D_0072C518, Sg2Iop_getVoiceEnvelope(i));
        i = next;
        /* matching device: preserve the loop index for the bound check. */
        __asm__("" : "+r"(i));
        if (next % columns == 0)
            strcat(tmp, D_0072C550);
        strcat(out, tmp);
    } while (i < 48);
}
