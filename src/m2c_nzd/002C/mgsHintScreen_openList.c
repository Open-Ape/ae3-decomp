#include "common.h"

typedef struct {
    s32 index, unk4, frame, unkC;
} Entry;

typedef struct {
    Entry top[2], items[6], arrows[2];
} Panel;

typedef struct UiGroup UiGroup;
extern void Layout_setPictureFrame(UiGroup *, s32, f32);
extern void Layout_setPictureTextureFrame(UiGroup *, s32, f32);
extern void Layout_setFlags(UiGroup *, s32);
extern void Layout_clearPictureFlags(UiGroup *, s32, u32);

static inline int advance(UiGroup *group, Entry *entry)
{
    int limit = 15;
    Layout_setPictureFrame(group, entry->index, entry->frame);
    if (++entry->frame > limit) {
        entry->frame = limit;
        return 1;
    }
    return 0;
}

/* Lets the list of hints appear with six of its 18 entries; entries that are not free yet show the locked picture. */
s32 mgsHintScreen_openList(UiGroup *group, Panel *panel, int offset, int count)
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
            Layout_setPictureTextureFrame(group, panel->items[j].index, item);
        } else {
            Layout_setPictureTextureFrame(group, panel->items[j].index, 18.0f);
        }
    }
    for (k = 0; k < 2; ++k) {
        done = advance(group, &panel->arrows[k]);
    }
    Layout_setFlags(group, 8);
    if (offset == 0) {
        Layout_clearPictureFlags(group, panel->arrows[0].index, 8);
    } else if (offset == 12) {
        Layout_clearPictureFlags(group, panel->arrows[1].index, 8);
    }
    return done;
}
