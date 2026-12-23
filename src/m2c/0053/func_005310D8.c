#include "text_message.h"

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
    TextMessage *message;
    s32 index;
    f32 time;
} Menu;

extern char D_006F1CF0[], D_006F21E8[], D_006F2200[], D_006F2210[];
extern const char *D_006B0188[];
void func_002B5774(TextMessage *, const char *, const char *);
void func_002B4A98(Group *, const char *, f32);

void func_005310D8(Menu *m, u8 enable)
{
    m->time += 1.0f;
    if (m->time > 10.0f)
        m->time = 10.0f;

    switch (m->index) {
    case 0:
        if (enable) {
            func_002B5774(m->message, D_006F1CF0, D_006F21E8);
        } else {
            func_002B4A98(m->items, D_006B0188[0], m->time);
            func_002B4A98(m->items, D_006B0188[1], 0.0f);
            func_002B4A98(m->items, D_006B0188[2], 0.0f);
        }
        break;
    case 1:
        if (enable) {
            func_002B5774(m->message, D_006F1CF0, D_006F2210);
        } else {
            func_002B4A98(m->items, D_006B0188[0], 0.0f);
            func_002B4A98(m->items, D_006B0188[1], m->time);
            func_002B4A98(m->items, D_006B0188[2], 0.0f);
        }
        break;
    case 2:
        if (enable) {
            func_002B5774(m->message, D_006F1CF0, D_006F2200);
        } else {
            func_002B4A98(m->items, D_006B0188[0], 0.0f);
            func_002B4A98(m->items, D_006B0188[1], 0.0f);
            func_002B4A98(m->items, D_006B0188[2], m->time);
        }
        break;
    }
}
