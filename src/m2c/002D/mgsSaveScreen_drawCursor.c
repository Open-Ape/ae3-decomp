#include "common.h"

typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void Layout_setPictureFrame(void *, int, float);
extern void Layout_setPictureFlags(void *, int, int);

static inline __attribute__((always_inline)) int tick(void *ui, Track *track) {
    int last = 15;
    Layout_setPictureFrame(ui, track->id, (float)track->frame);
    if (++track->frame > last) {
        track->frame = last;
        return 1;
    }
    return 0;
}

static inline __attribute__((always_inline)) int update(void *ui, Track *tracks, int selected) {
    int i;
    for (i = 0; i < 5; ++i) {
        if (i == selected) {
            tick(ui, &tracks[i]);
            Layout_setPictureFlags(ui, tracks[i].id, 8);
        } else {
            Track *reset = tracks + __builtin_expect(i, 0);
            reset->frame = 0;
        }
    }
    return 0;
}

/* Shows the cursor on the selected save file and lets it appear within 15 frames; the cursors of the other four files
 * start again from the beginning. */
int mgsSaveScreen_drawCursor(void *ui, Track *tracks, int selected) {
    return update(ui, tracks, selected);
}

/* Shows the light effect on the selected line of the title menu and lets it appear within 15 frames; the other four
 * start again from the beginning. */
int mgsTitleMenu_drawCursor(void *ui, Track *tracks, int selected) {
    return update(ui, tracks, selected);
}
