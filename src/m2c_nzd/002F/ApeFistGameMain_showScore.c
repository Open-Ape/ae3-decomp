#include "common.h"

/* Refreshes the counters shown on a panel: which marks are lit and the two-digit numbers.
   Field names are inferred. ApeThrowGame_setScore uses the same panel layout. */

typedef struct {
    u8 pad0[0x80];
    s32 flags[128];
    f32 frames[128];
    u8 pad480[0x88];
} Panel;

typedef struct {
    s32 kind;
    s32 numbers[2];
} Contest;

typedef struct {
    u8 pad0[0x240];
    Panel panel;
    u8 pad748[0x57C];
    Contest *contest;
    u8 padCC8[0x58];
    s32 number;
    s32 unkD24;
    s32 mode;
    s32 marks[2];
} Self;

static inline void SetFlag(Panel *panel, s32 i, s32 flag) { panel->flags[i] = flag; }
static inline void SetFrame(Panel *panel, s32 i, f32 frame) { panel->frames[i] = frame; }

/* Lights the marks for won rounds of both sides and shows the number of victories: the present series for one player,
 * each side's wins for two. */
void ApeFistGameMain_showScore(Self *self) {
    s32 i;
    Contest *contest;

    for (i = 0; i < 2; i++) {
        /* matching device: a variable keeps the zero ahead of the panel address. */
        f32 off = 0.0f;
        s32 mark;
        SetFrame(&self->panel, 14 + i * 2, off);
        mark = self->marks[i];
        SetFrame(&self->panel, 15 + i * 2, off);
        if (mark >= 1) SetFrame(&self->panel, 14 + i * 2, 1.0f);
        if (mark >= 2) SetFrame(&self->panel, 15 + i * 2, 1.0f);
    }
    if (self->mode == 1) {
        SetFlag(&self->panel, 15, 4);
        SetFlag(&self->panel, 17, 4);
    }
    contest = self->contest;
    if (contest->kind == 1) {
        s32 number = self->number;
        s32 place;
        SetFlag(&self->panel, 10, 0);
        SetFrame(&self->panel, 8, number % 10);
        SetFrame(&self->panel, 9, number / 10);
        for (place = 11; place < 14; place++) SetFlag(&self->panel, place, 4);
    } else {
        s32 side;
        for (side = 0; side < 2; side++) {
            /* matching device: the array pointer is formed inside the loop. */
            s32 *numbers = contest->numbers;
            s32 number = numbers[side];
            SetFrame(&self->panel, 8 + side * 3, number % 10);
            SetFrame(&self->panel, 9 + side * 3, number / 10);
            SetFlag(&self->panel, 10 + side * 3, 0);
        }
    }
}
