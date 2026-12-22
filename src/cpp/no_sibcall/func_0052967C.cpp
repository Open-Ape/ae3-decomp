#include "common.h"

/* matching device: -fno-optimize-sibling-calls keeps the calls as they are during loop and range analysis. */
/* Layouts follow the menu constructor in func_00528524.cpp; field names are inferred. */
enum Mode { MODE_FIRST, MODE_SECOND };

struct Status {
    Mode mode;
    u8 pad4[0x1C];
    s32 characters[7];
};

/* The tables are addressed eight bytes into the menu. */
struct Tables {
    u8 pad[0x90];
    f32 speed[8];
    f32 speedStep[8];
    f32 scale[8];
    f32 scaleStep[8];
    f32 angle[8][2];
};

/* The slots hold the icon, button, base and effect of each row in groups of eight. */
struct Menu {
    void *group;
    s32 slots[32];
    f32 width;
    f32 scroll;
    f32 alpha;
    bool active[8];
    f32 speed[8], speedStep[8];
    f32 scale[8], scaleStep[8];
    f32 angle[8][2];
    Tables *tables() { return (Tables *)((u8 *)this + 8); }
    /* matching device: integer arithmetic keeps the index first in the address sum */
    s32 *row(s32 i) { s32 *icons = slots; return (s32 *)(i * 4 + (u32)icons); }
};

extern "C" {
extern Status D_00649910;
extern char D_00772760[];
extern const char D_006F0358[];
extern const s32 D_006AFD18[8], D_006AFD38[8];
extern const char *D_006AFD58[8];
int sprintf(char *, const char *, ...);
void func_0038D9CC(void *, s32);
void func_0038DA38(void *, s32, s32);
void func_0038DAC8(void *, s32, s32);
void func_0038DBF8(void *, f32, u8);
s32 func_0038E4BC(void *, const char *);
void func_0038EFC8(void *, f32);
void func_0038F028(void *, s32, f32);
void func_0038F8EC(void *, s32, f32, f32, f32);
void func_00529FF4(Menu *, s32);
}

static inline s32 findPart(Menu *self, s32 row, s32 number)
{
    sprintf(D_00772760, D_006F0358, D_006AFD58[row], number);
    return func_0038E4BC(self->group, D_00772760);
}

static inline s32 partCount(s32 row)
{
    return (D_00649910.mode == MODE_FIRST ? D_006AFD18 : D_006AFD38)[row];
}

extern "C" void func_0052967C(Menu *self, f32 time)
{
    /* matching device: the first two loops share one counter, so the live-range pass copies it. */
    s32 i;
    func_0038D9CC(self->group, 8);
    func_0038DBF8(self->group, time, 0);
    func_0038EFC8(self->group, self->scroll);
    for (i = 0; i < 8; ++i) {
        func_0038F028(self->group, self->row(i)[16], self->alpha);
        func_0038F028(self->group, self->row(i)[24], self->alpha);
        if (i != 0)
            func_0038F028(self->group, self->row(i)[8], self->alpha);
    }
    self->alpha = self->width <= self->alpha ? self->width : self->alpha + 1.0f;
    for (i = 0; i < 8; ++i) {
        func_0038F028(self->group, self->row(i)[0], self->scroll);
        func_0038F8EC(self->group, self->row(i)[0], self->scroll, self->tables()->speed[i], self->tables()->speed[i]);
        for (s32 n = 0; n < partCount(i); ++n)
            func_0038F8EC(self->group, findPart(self, i, n + 1), self->scroll, self->tables()->scale[i], self->tables()->scale[i]);
        func_00529FF4(self, i);
    }
    if (self->width <= self->scroll)
        self->scroll = self->width;
    else
        self->scroll += 1.0f;
    for (s32 i = 1; i < 8; ++i) {
        /* matching device: stepping the status pointer keeps the base first in the address sum */
        Status *status = (Status *)((s32 *)&D_00649910 + i - 1);
        if (status->characters[0] == 2) {
            func_0038DAC8(self->group, self->row(i)[8], 12);
            func_0038DA38(self->group, self->row(i)[0], 4);
            func_0038DA38(self->group, self->row(i)[24], 4);
        } else {
            func_0038DAC8(self->group, self->row(i)[0], 12);
            func_0038DA38(self->group, self->row(i)[8], 4);
            func_0038DAC8(self->group, self->row(i)[24], 12);
            for (s32 n = 0; n < partCount(i); ++n)
                func_0038DAC8(self->group, findPart(self, i, n + 1), 8);
        }
    }
}
