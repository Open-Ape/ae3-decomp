#include "common.h"

struct Track {
    s32 id;
    s32 length;
    s32 frame;
    s32 unkC;
};

struct RankTracks {
    Track names[4];     /* 00 */
    Track blanks[4];    /* 40 */
    Track frames[4];    /* 80 */
    Track digits[4][3]; /* C0 */
};

struct Rank {
    s16 score;
    s16 time;
    u8 hidden;
};

extern "C" {
s32 func_002BFE0C();
void func_0038DA38(void *ui, s32 index, u32 flags);
void func_0038DEB0(void *ui, s32 index, u8 scale, f32 x, f32 y, f32 z);
void func_0038F028(void *ui, s32 index, f32 time);
}

static inline void setColor(void *ui, s32 index, f32 c)
{
    func_0038DEB0(ui, index, 0, c, c, c);
}

/* matching device: moves the whole layout down by whole digit rows, so that a row becomes the first one of its table. */
static inline RankTracks *rowAt(RankTracks *tracks, s32 i)
{
    return (RankTracks *)((u8 *)tracks + i * sizeof(Track[3]));
}

extern "C" void func_002C24F0(void *ui, RankTracks *tracks, Rank *ranks, s32 selected)
{
    if (selected == 0)
        setColor(ui, tracks->names[0].id, 128.0f);
    else
        setColor(ui, tracks->names[0].id, 16.0f);
    func_0038DA38(ui, tracks->names[0].id, 8);
    func_0038DA38(ui, tracks->frames[0].id, 8);
    ranks++;
    for (s32 i = 1; i < 4; i++, ranks++) {
        if (selected == i) {
            func_0038DEB0(ui, tracks->names[i].id, 0, 128.0f, 128.0f, 128.0f);
            func_0038DEB0(ui, tracks->digits[i][0].id, 0, 128.0f, 128.0f, 128.0f);
            func_0038DEB0(ui, tracks->digits[i][1].id, 0, 128.0f, 128.0f, 128.0f);
            func_0038DEB0(ui, tracks->digits[i][2].id, 0, 128.0f, 128.0f, 128.0f);
        } else {
            func_0038DEB0(ui, tracks->names[i].id, 0, 16.0f, 16.0f, 16.0f);
            func_0038DEB0(ui, tracks->digits[i][0].id, 0, 64.0f, 64.0f, 64.0f);
            func_0038DEB0(ui, tracks->digits[i][1].id, 0, 64.0f, 64.0f, 64.0f);
            func_0038DEB0(ui, tracks->digits[i][2].id, 0, 64.0f, 64.0f, 64.0f);
        }
        func_0038DA38(ui, tracks->names[i].id, 8);
        func_0038DA38(ui, tracks->frames[i].id, 8);
        if (i != 0 && ranks->time < 0 && !ranks->hidden) {
            func_0038F028(ui, rowAt(tracks, i)->digits[0][1].id, 10.0f);
            func_0038F028(ui, rowAt(tracks, i)->digits[0][0].id, 10.0f);
            func_0038DA38(ui, rowAt(tracks, i)->digits[0][1].id, 8);
            func_0038DA38(ui, rowAt(tracks, i)->digits[0][0].id, 8);
        } else if (ranks->hidden || (i == 3 && ranks->score <= 0 && !func_002BFE0C())
                   || (i != 0 && i != 3 && ranks->score <= 0)) {
            func_0038DA38(ui, tracks->blanks[i].id, 8);
        } else {
            s32 value = ranks->score;
            for (s32 k = 0; k < 3; k++) {
                /* matching device: the column is added in a second step, to keep the retail operand order. */
                RankTracks *cell = rowAt(tracks, i);
                cell = (RankTracks *)((u8 *)cell + k * sizeof(Track));
                func_0038F028(ui, cell->digits[0][0].id, value % 10);
                if (value != 0 || k == 0)
                    func_0038DA38(ui, tracks->digits[i][k].id, 8);
                value /= 10;
            }
        }
    }
}
