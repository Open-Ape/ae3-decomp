#include "common.h"

typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void func_0038F028(void *, int, float);
extern void func_0038DA38(void *, int, int);

static inline __attribute__((always_inline)) int tick(void *ui, Track *track) {
    int last = 5;
    func_0038F028(ui, track->id, (float)track->frame);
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
        func_0038DA38(ui, tracks[2 * i].id, 8);
        func_0038DA38(ui, tracks[2 * i + 1].id, 8);
    }
    return done;
}

int func_002C5178(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

int func_002CA974(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

int func_002D1924(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

int func_002D8398(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}

static inline __attribute__((always_inline)) void advanceSelected(void *ui, Track *tracks, int selected) {
    int i;
    for (i = 0; i < 2; ++i) {
        Track *reset;
        func_0038DA38(ui, tracks[2 * i].id, 8);
        func_0038DA38(ui, tracks[2 * i + 1].id, 8);
        // Keep the reset address separate from the advancing highlight pointer in EE-GCC.
        reset = tracks + __builtin_expect(i, 0);
        if (i == selected) {
            tick(ui, &tracks[4 + i]);
            func_0038DA38(ui, tracks[4 + i].id, 8);
        } else {
            reset[4].frame = 0;
        }
    }
}

void func_002C525C(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}

void func_002CAA58(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}

void func_002D1A08(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}

void func_002D847C(void *ui, Track *tracks, int selected) {
    advanceSelected(ui, tracks, selected);
}
