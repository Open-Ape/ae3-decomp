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
s32 MGSBombEntity_getCount();
void Layout_setPictureFlags(void *ui, s32 index, u32 flags);
void Layout_setPictureColor(void *ui, s32 index, u8 scale, f32 x, f32 y, f32 z);
void Layout_setPictureFrame(void *ui, s32 index, f32 time);
}

static inline void setColor(void *ui, s32 index, f32 c)
{
    Layout_setPictureColor(ui, index, 0, c, c, c);
}

/* matching device: moves the whole layout down by whole digit rows, so that a row becomes the first one of its table. */
static inline RankTracks *rowAt(RankTracks *tracks, s32 i)
{
    return (RankTracks *)((u8 *)tracks + i * sizeof(Track[3]));
}

/* Draws the four weapons at the direction buttons with their ammunition; the chosen one is bright, a blocked one or
 * one without ammunition gets the mark for not usable. */
extern "C" void mgsStatus_drawWeapons(void *ui, RankTracks *tracks, Rank *ranks, s32 selected)
{
    if (selected == 0)
        setColor(ui, tracks->names[0].id, 128.0f);
    else
        setColor(ui, tracks->names[0].id, 16.0f);
    Layout_setPictureFlags(ui, tracks->names[0].id, 8);
    Layout_setPictureFlags(ui, tracks->frames[0].id, 8);
    ranks++;
    for (s32 i = 1; i < 4; i++, ranks++) {
        if (selected == i) {
            Layout_setPictureColor(ui, tracks->names[i].id, 0, 128.0f, 128.0f, 128.0f);
            Layout_setPictureColor(ui, tracks->digits[i][0].id, 0, 128.0f, 128.0f, 128.0f);
            Layout_setPictureColor(ui, tracks->digits[i][1].id, 0, 128.0f, 128.0f, 128.0f);
            Layout_setPictureColor(ui, tracks->digits[i][2].id, 0, 128.0f, 128.0f, 128.0f);
        } else {
            Layout_setPictureColor(ui, tracks->names[i].id, 0, 16.0f, 16.0f, 16.0f);
            Layout_setPictureColor(ui, tracks->digits[i][0].id, 0, 64.0f, 64.0f, 64.0f);
            Layout_setPictureColor(ui, tracks->digits[i][1].id, 0, 64.0f, 64.0f, 64.0f);
            Layout_setPictureColor(ui, tracks->digits[i][2].id, 0, 64.0f, 64.0f, 64.0f);
        }
        Layout_setPictureFlags(ui, tracks->names[i].id, 8);
        Layout_setPictureFlags(ui, tracks->frames[i].id, 8);
        if (i != 0 && ranks->time < 0 && !ranks->hidden) {
            Layout_setPictureFrame(ui, rowAt(tracks, i)->digits[0][1].id, 10.0f);
            Layout_setPictureFrame(ui, rowAt(tracks, i)->digits[0][0].id, 10.0f);
            Layout_setPictureFlags(ui, rowAt(tracks, i)->digits[0][1].id, 8);
            Layout_setPictureFlags(ui, rowAt(tracks, i)->digits[0][0].id, 8);
        } else if (ranks->hidden || (i == 3 && ranks->score <= 0 && !MGSBombEntity_getCount())
                   || (i != 0 && i != 3 && ranks->score <= 0)) {
            Layout_setPictureFlags(ui, tracks->blanks[i].id, 8);
        } else {
            s32 value = ranks->score;
            for (s32 k = 0; k < 3; k++) {
                /* matching device: the column is added in a second step, to keep the retail operand order. */
                RankTracks *cell = rowAt(tracks, i);
                cell = (RankTracks *)((u8 *)cell + k * sizeof(Track));
                Layout_setPictureFrame(ui, cell->digits[0][0].id, value % 10);
                if (value != 0 || k == 0)
                    Layout_setPictureFlags(ui, tracks->digits[i][k].id, 8);
                value /= 10;
            }
        }
    }
}
