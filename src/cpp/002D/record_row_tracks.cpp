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
void func_002D148C(void *, Tracks *, s32, s32);
void func_002D15A8(void *, Tracks *, s32, s32);
void func_002D1620(void *, Tracks *, s32, s32);
void func_0038DA38(void *, s32, u32);
void func_0038F180(void *, s32, f32);
void func_0038F440(void *, s32, f32);
void func_002D1648(void *ui, Tracks *tracks, Menu *menu);
}

static inline void setFrame(void *ui, Track& track, s32 frame)
{
    func_0038F180(ui, track.id, (f32)frame);
    func_0038F440(ui, track.id, (f32)frame);
    track.frame = frame;
}

/* matching device: shifts the whole layout by byte offsets, so that a cell becomes the first one of its table. */
static inline Tracks *cellAt(Tracks *tracks, s32 rowOffset, s32 columnOffset)
{
    u8 *row = (u8 *)tracks + rowOffset;
    return (Tracks *)(row + columnOffset);
}

static inline void setTime(void *ui, Tracks *cell, s32 frame)
{
    func_0038F180(ui, cell->times[0][0].id, (f32)frame);
    func_0038F440(ui, cell->times[0][0].id, (f32)frame);
    cell->times[0][0].frame = frame;
}

static inline void setCount(void *ui, Tracks *cell, s32 frame)
{
    func_0038F180(ui, cell->counts[0][0].id, (f32)frame);
    func_0038F440(ui, cell->counts[0][0].id, (f32)frame);
    cell->counts[0][0].frame = frame;
}

static inline void setMedal(void *ui, Tracks *cell, s32 frame)
{
    func_0038F180(ui, cell->medals[0][0].id, (f32)frame);
    func_0038F440(ui, cell->medals[0][0].id, (f32)frame);
    cell->medals[0][0].frame = frame;
}

void func_002D1648(void *ui, Tracks *tracks, Menu *menu)
{
    for (s32 line = 0; line < 12; line++)
        func_0038DA38(ui, tracks->lines[line].id, 8);
    func_0038DA38(ui, tracks->title.id, 8);
    for (s32 i = 0; i < 5; i++) {
        if (menu->records[i].used) {
            func_002D148C(ui, tracks, i, menu->records[i].ticks);
            func_002D15A8(ui, tracks, i, menu->records[i].count);
            func_002D1620(ui, tracks, i, menu->records[i].rank);
            for (s32 j = 0; j < 6; j++) {
                setTime(ui, cellAt(tracks, i * sizeof(tracks->times[0]), j * sizeof(Track)), 15);
                func_0038DA38(ui, tracks->times[i][j].id, 8);
                if (j < 2) {
                    if (menu->records[i].count) {
                        setCount(ui, cellAt(tracks, i * sizeof(tracks->counts[0]), j * sizeof(Track)), 15);
                        func_0038DA38(ui, tracks->counts[i][j].id, 8);
                    }
                    setMedal(ui, cellAt(tracks, i * sizeof(tracks->medals[0]), j * sizeof(Track)), 15);
                    func_0038DA38(ui, tracks->medals[i][j].id, 8);
                }
            }
            setFrame(ui, tracks->ranks[i], 15);
            func_0038DA38(ui, tracks->ranks[i].id, 8);
        }
    }
}
