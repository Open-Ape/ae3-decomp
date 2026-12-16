#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 mode;
    u8 pad24, flag;
    f32 value;
} Group;

typedef struct {
    u8 active, a, b, c;
    void *motion;
    Group *items;
    Group *labels;
    s32 index;
    f32 time;
} Menu;

extern const char *D_006B0178[];
extern char D_006F21B0[], D_006F21B8[], D_006F21C0[];
void func_002B4DE0(Group *, const char *, f32, f32, f32);
void func_005310D8(Menu *, u8);

void func_00530F64(Menu *m, u8 enable)
{
    s32 i;
    if (enable) {
        for (i = 0; i < 3; i++) {
            /* matching device: share the brightness across all three colour arguments. */
            f32 level = 1.0f;
            asm("" : "+f"(level));
            func_002B4DE0(m->items, D_006B0178[i], level, level, level);
        }
        m->time = 0.0f;
        func_005310D8(m, 1);
    } else {
        for (i = 0; i < 3; i++) {
            /* matching device: share the brightness across all three colour arguments. */
            f32 level = 0.5f;
            asm("" : "+f"(level));
            func_002B4DE0(m->items, D_006B0178[i], level, level, level);
        }
    }
    if (!m->a)
        func_002B4DE0(m->items, D_006F21B0, 0.5f, 0.5f, 0.5f);
    if (!m->b)
        func_002B4DE0(m->items, D_006F21B8, 0.5f, 0.5f, 0.5f);
    if (!m->c)
        func_002B4DE0(m->items, D_006F21C0, 0.5f, 0.5f, 0.5f);
}
