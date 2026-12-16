#include "common.h"

typedef struct {
    s32 index, unk4, frame, unkC;
} Entry;

typedef struct {
    Entry top[2], items[6], arrows[2];
} Panel;

typedef struct UiGroup UiGroup;
extern void func_0038F028(UiGroup *, s32, f32);
extern void func_0038F5D4(UiGroup *, s32, f32);
extern void func_0038D9CC(UiGroup *, s32);
extern void func_0038DAC8(UiGroup *, s32, u32);

static inline int advance(UiGroup *group, Entry *entry)
{
    int limit = 15;
    func_0038F028(group, entry->index, entry->frame);
    if (++entry->frame > limit) {
        entry->frame = limit;
        return 1;
    }
    return 0;
}

s32 func_002C0C7C(UiGroup *group, Panel *panel, int offset, int count)
{
    int done;
    int i, j, k;
    for (i = 0; i < 2; ++i) {
        advance(group, &panel->top[i]);
    }
    for (j = 0; j < 6; ++j) {
        int item = (offset + j) % 18;
        advance(group, &panel->items[j]);
        if (item < count) {
            func_0038F5D4(group, panel->items[j].index, item);
        } else {
            func_0038F5D4(group, panel->items[j].index, 18.0f);
        }
    }
    for (k = 0; k < 2; ++k) {
        done = advance(group, &panel->arrows[k]);
    }
    func_0038D9CC(group, 8);
    if (offset == 0) {
        func_0038DAC8(group, panel->arrows[0].index, 8);
    } else if (offset == 12) {
        func_0038DAC8(group, panel->arrows[1].index, 8);
    }
    return done;
}
