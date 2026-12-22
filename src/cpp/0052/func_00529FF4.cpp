#include "common.h"

/* Layouts follow the menu constructor in func_00528524.cpp; field names are inferred. */
enum Mode { MODE_FIRST, MODE_SECOND };

struct Status {
    Mode mode;
};

/* The tables are addressed eight bytes into the menu. */
struct Tables {
    u8 pad[0x90];
    f32 speed[8];
    f32 speedStep[8];
    f32 scale[8];
    f32 scaleStep[8];
    f32 angle[16];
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
    f32 angle[16];
    Tables *tables() { return (Tables *)((u8 *)this + 8); }
    /* matching device: integer arithmetic keeps the index first in the address sum */
    Tables *angleTables(s32 i) { return (Tables *)(i * 4 + (u32)tables()); }
};

extern "C" {
extern Status D_00649910;
extern char D_00772760[];
extern const char D_006F0358[];
extern const s32 D_006AFD18[8], D_006AFD38[8];
extern const char *D_006AFD58[8];
extern const f32 D_006AFD78[][8], D_006AFDB8[][8], D_006AFDF8[][8], D_006AFE38[][8];
int sprintf(char *, const char *, ...);
double sin(double);
double cos(double);
s32 func_0038E4BC(void *, const char *);
void func_0038EC34(void *, s32, f32, f32);
}

static inline s32 partCount(s32 row)
{
    return (D_00649910.mode == MODE_FIRST ? D_006AFD18 : D_006AFD38)[row];
}

extern "C" void func_00529FF4(Menu *self, s32 row)
{
    for (s32 i = 0; i < partCount(row); ++i) {
        f32 x = sin(self->tables()->angle[row * 2 + i]) * (self->tables()->speed[i] * 2.0f * 0.002f);
        f32 y = cos(self->tables()->angle[row * 2 + i]) * (self->tables()->speed[i] * 2.0f * 0.002f);
        sprintf(D_00772760, D_006F0358, D_006AFD58[row], i + 1);
        s32 part = func_0038E4BC(self->group, D_00772760);
        x *= (D_00649910.mode == MODE_FIRST ? D_006AFD78 : D_006AFDB8)[i][row];
        y *= (D_00649910.mode == MODE_FIRST ? D_006AFDF8 : D_006AFE38)[i][row];
        func_0038EC34(self->group, part, x, y);
        /* matching device: starting from the constant sets the operand order of the product */
        f32 step = 0.08f;
        step *= self->tables()->speed[i];
        if ((row + i) % 2 == 0) {
            f32 &angle = self->angleTables(row * 2 + i)->angle[0];
            angle = angle >= 3.14f ? angle - 6.28f : angle + step;
        } else {
            f32 &angle = self->angleTables(row * 2 + i)->angle[0];
            angle = angle <= -3.14f ? angle + 6.28f : angle - step;
        }
    }
}
