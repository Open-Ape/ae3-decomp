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
    int last = 5;
    Layout_setPictureFrame(ui, track->id, (float)track->frame);
    if (++track->frame > last) {
        track->frame = last;
        return 1;
    }
    return 0;
}

static inline __attribute__((always_inline)) int advancePairs(void *ui, Track *tracks) {
    int i, done;
    for (i = 0; i < 2; ++i) {
        done = tick(ui, &tracks[2 * i]);
        tick(ui, &tracks[2 * i + 1]);
        Layout_setPictureFlags(ui, tracks[2 * i].id, 8);
        Layout_setPictureFlags(ui, tracks[2 * i + 1].id, 8);
    }
    return done;
}

/* Plays the short appearance of the answers yes and no; returns 1 when it is finished. */
int mgsMemoryCheck_openAnswers(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

/* Lets the answers yes and no appear, one frame per call; returns 1 when the animation is over. */
int mgsPauseMenu_openAnswers(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

/* Lets the answers yes and no appear below a question within five frames; returns 1 when they are complete. */
int mgsSaveScreen_openAnswers(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

/* Lets the answers yes and no appear, one frame per call; returns 1 when the five frames are over. */
int mgsTitleMenu_openAnswers(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

static inline __attribute__((always_inline)) void advanceSelected(void *ui, Track *tracks, int selected) {
    int i;
    for (i = 0; i < 2; ++i) {
        Track *reset;
        Layout_setPictureFlags(ui, tracks[2 * i].id, 8);
        Layout_setPictureFlags(ui, tracks[2 * i + 1].id, 8);
        // Keep the reset address separate from the advancing highlight pointer in EE-GCC.
        reset = tracks + __builtin_expect(i, 0);
        if (i == selected) {
            tick(ui, &tracks[4 + i]);
            Layout_setPictureFlags(ui, tracks[4 + i].id, 8);
        } else {
            reset[4].frame = 0;
        }
    }
}

/* Draws the answers yes and no and plays the highlight of the one that is selected. */
void mgsMemoryCheck_drawAnswers(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}

/* Shows the answers yes and no with the highlight on the selected one while the player decides. */
void mgsPauseMenu_drawAnswers(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}

/* Shows the answers yes and no while a question is open and lights up the selected one. */
void mgsSaveScreen_drawAnswers(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}

/* Shows the answers yes and no with the light effect on the selected one while the player decides. */
void mgsTitleMenu_drawAnswers(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}
