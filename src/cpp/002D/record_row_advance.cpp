#include "common.h"

typedef struct {
    s32 id;
    s32 unk4;
    s32 frame;
    s32 unkC;
} Track;

typedef struct {
    Track lines[12];
    Track title;
    Track medals[5][2];
    Track ranks[5];
    Track counts[5][2];
    Track times[5][6];
} Tracks;

typedef struct {
    s32 used;
    s32 ticks;
    s32 count;
    s16 rank;
    s16 unkE;
} Record;

typedef struct {
    u8 pad0[0x580];
    Record records[5];
} Menu;

extern "C" {
void func_0038DA38(void *, s32, u32);
void func_0038F028(void *, s32, f32);
void func_0038F180(void *, s32, f32);
void func_0038F440(void *, s32, f32);
s32 func_002D1164(void *ui, Tracks *tracks, Menu *menu);
}

/* matching device: shifts the whole layout by byte offsets, so that a cell becomes the first one of its table. */
static inline Tracks *cellAt(Tracks *tracks, s32 rowOffset, s32 columnOffset)
{
    u8 *row = (u8 *)tracks + rowOffset;
    return (Tracks *)(row + columnOffset);
}

static inline s32 advanceTrack(void *ui, Track& track, s32 last)
{
    func_0038F440(ui, track.id, (f32)track.frame);
    func_0038F180(ui, track.id, (f32)track.frame);
    if (++track.frame > last) {
        track.frame = last;
        return 1;
    }
    return 0;
}

static inline s32 advanceTime(void *ui, Tracks *cell, s32 last)
{
    func_0038F440(ui, cell->times[0][0].id, (f32)cell->times[0][0].frame);
    func_0038F180(ui, cell->times[0][0].id, (f32)cell->times[0][0].frame);
    if (++cell->times[0][0].frame > last) {
        cell->times[0][0].frame = last;
        return 1;
    }
    return 0;
}

static inline s32 advanceCount(void *ui, Tracks *cell, s32 last)
{
    func_0038F440(ui, cell->counts[0][0].id, (f32)cell->counts[0][0].frame);
    func_0038F180(ui, cell->counts[0][0].id, (f32)cell->counts[0][0].frame);
    if (++cell->counts[0][0].frame > last) {
        cell->counts[0][0].frame = last;
        return 1;
    }
    return 0;
}

static inline s32 advanceMedal(void *ui, Tracks *cell, s32 last)
{
    func_0038F440(ui, cell->medals[0][0].id, (f32)cell->medals[0][0].frame);
    func_0038F180(ui, cell->medals[0][0].id, (f32)cell->medals[0][0].frame);
    if (++cell->medals[0][0].frame > last) {
        cell->medals[0][0].frame = last;
        return 1;
    }
    return 0;
}

static inline s32 advanceLine(void *ui, Track& track, s32 last)
{
    func_0038F028(ui, track.id, (f32)track.frame);
    if (++track.frame > last) {
        track.frame = last;
        return 1;
    }
    return 0;
}

static inline s32 advanceTitle(void *ui, Tracks *tracks, s32 last)
{
    func_0038F440(ui, tracks->title.id, (f32)tracks->title.frame);
    if (++tracks->title.frame > last) {
        tracks->title.frame = last;
        return 1;
    }
    return 0;
}

s32 func_002D1164(void *ui, Tracks *tracks, Menu *menu)
{
    s32 done;

    for (s32 line = 0; line < 12; line++) {
        done = advanceLine(ui, tracks->lines[line], 30);
        func_0038DA38(ui, tracks->lines[line].id, 8);
    }
    advanceTitle(ui, tracks, 30);
    func_0038DA38(ui, tracks->title.id, 8);
    for (s32 i = 0; i < 5; i++) {
        if (menu->records[i].used) {
            for (s32 j = 0; j < 6; j++) {
                advanceTime(ui, cellAt(tracks, i * sizeof(tracks->times[0]), j * sizeof(Track)), 30);
                func_0038DA38(ui, tracks->times[i][j].id, 8);
                if (j < 2) {
                    if (menu->records[i].count) {
                        advanceCount(ui, cellAt(tracks, i * sizeof(tracks->counts[0]), j * sizeof(Track)), 30);
                        func_0038DA38(ui, tracks->counts[i][j].id, 8);
                    }
                    advanceMedal(ui, cellAt(tracks, i * sizeof(tracks->medals[0]), j * sizeof(Track)), 30);
                    func_0038DA38(ui, tracks->medals[i][j].id, 8);
                }
            }
            advanceTrack(ui, tracks->ranks[i], 30);
            func_0038DA38(ui, tracks->ranks[i].id, 8);
        }
    }
    return done;
}
