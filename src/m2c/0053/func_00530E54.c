#include "data_select.h"

typedef struct CardPanel {
    u8 pad00[0x20];
    s32 f20;
    s32 f24;
    f32 speed;
} CardPanel;

void func_002B4DE0(CardPanel *, const char *, f32, f32, f32);
void func_002B472C(CardPanel *, const char *);
extern const char *D_006B0160[];

/* Shows the six places bright, or dimmed while there is nothing to choose. */
void func_00530E54(DataSelect *self, s32 enabled) {
    /* matching device: keep entry in t6 across its uses. */
    register const char **entry asm("t6");
    /* matching device: calculate each text offset in t6 before adding the table base. */
    register s32 offset asm("t6");
    /* matching device: reuse t6 for the byte offset in the dimmed pass. */
    register s32 dimOffset asm("t6");
    s32 i;
    s32 j;
    s32 k;
    CardPanel *panel;

    k = 0;
    if (enabled & 0xFF) {
        i = 0;
        do {
            offset = i * 4;
            /* matching device: retain the byte offset until the color has been loaded. */
            __asm__("" : "+r"(offset));
            i += 1;
            func_002B4DE0(self->base, *(const char **)((u8 *)D_006B0160 + offset), 1.0f,
                          1.0f, 1.0f);
        } while (i < MC_SLOTS);
        j = 0;
        do {
            entry = D_006B0160 + j;

            j += 1;
            func_002B472C(self->base, *entry);
        } while (j < MC_SLOTS);
        panel = self->base;
        {
            /* matching device: keep the store value in t6 until the address is ready. */
            register s32 value asm("t6") = 1;

            panel->f20 = value;
        }
        panel->speed = -1.0f;
    } else {
        do {
            dimOffset = k * 4;
            /* matching device: retain the byte offset until the color has been loaded. */
            __asm__("" : "+r"(dimOffset));
            k += 1;
            func_002B4DE0(self->base, *(const char **)((u8 *)D_006B0160 + dimOffset), 0.5f,
                          0.5f, 0.5f);
        } while (k < MC_SLOTS);
    }
}
