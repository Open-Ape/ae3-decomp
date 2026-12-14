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
    int last = 15;
    func_0038F028(ui, track->id, (float)track->frame);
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
            func_0038DA38(ui, tracks[i].id, 8);
        } else {
            Track *reset = tracks + __builtin_expect(i, 0);
            reset->frame = 0;
        }
    }
    return 0;
}

int func_002D0F18(void *ui, Track *tracks, int selected) {
    return update(ui, tracks, selected);
}

int func_002D80FC(void *ui, Track *tracks, int selected) {
    return update(ui, tracks, selected);
}
