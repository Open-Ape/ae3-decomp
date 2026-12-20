#include "common.h"

/* Layouts inferred from the four-entry loops and the index at 0x7C. */
struct Row { u8 pad[0x60]; s32 values[4]; };
struct Settings { u8 pad[12]; Row row; s32 selected; };
struct Panel { u8 pad[0x148]; s32 mode; u8 pad14C[0x34]; s32 values[4]; };
extern "C" Settings D_00649910;

extern "C" void func_002B81CC(Panel *self)
{
    s32 i, j;
    s32 values[4];
    Settings *s = &D_00649910;
    s32 selected;
    s32 mode = 3;
    /* matching device: -fforce-addr shares the row base. Issue the mode constant before loading the index. */
    asm("lw %0,%1" : "=r"(selected) : "m"(s->selected), "r"(mode));
    self->mode = mode;
    for (i = 0; i < 4; i++)
        values[i] = s->row.values[i];

    bool duplicate = false;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i != j && ((values[i] == values[j]) & (values[i] != 0))) {
                duplicate = true;
                break;
            }
        }
    }
    if (duplicate) {
        for (i = 0; i < 4; i++) {
            if (i != selected && values[selected] == values[i])
                values[i] = self->values[selected];
        }
        for (i = 0; i < 4; i++) {
            s32 value = self->values[i];
            s->row.values[i] = value;
            if (value == values[selected])
                s->selected = i;
        }
    }
}
