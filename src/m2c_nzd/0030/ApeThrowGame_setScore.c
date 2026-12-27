#include "common.h"

/* Stores a time and shows it on a panel as five digits with two decimals.
   -2 hides the whole time; -1 shows only the "no time" picture.
   Field names are inferred. ApeFistGameMain_showScore uses the same panel layout. */

typedef struct {
    u8 pad0[0x80];
    s32 flags[128];
    f32 frames[128];
    u8 pad480[0x88];
} Panel;

typedef struct {
    u8 pad0[0xC50];
    Panel panels[2];
    u8 pad1660[0x10];
    f32 times[2][3];
} Self;

static inline void SetFlag(Panel *panel, s32 i, s32 flag) { panel->flags[i] = flag; }
static inline void SetFrame(Panel *panel, s32 i, f32 frame) { panel->frames[i] = frame; }

/* Stores the distance of one round and writes it on the player's score board with two decimals; -1 shows the sign for
 * a failed throw, -2 leaves the place empty. */
void ApeThrowGame_setScore(Self *self, s32 row, s32 column, f32 value) {
    s32 start = column * 8 + 1;

    self->times[row][column] = value;
    {
        /* matching device: a second name for the first slot gives the loop its own copy. */
        s32 first = start;
        s32 i;
        for (i = 0; i < 8; i++) SetFlag(&self->panels[row], first + i, 4);
    }
    if (value == -2.0f) return;
    if (value == -1.0f) {
        SetFlag(&self->panels[row], start + 7, 0);
    } else {
        s32 n = (s32)(value * 100.0f);
        s32 shown = 0;
        s32 place;
        f32 digits[5];

        digits[0] = n / 10000;
        n %= 10000;
        digits[1] = n / 1000;
        n %= 1000;
        digits[2] = n / 100;
        n %= 100;
        digits[3] = n / 10;
        digits[4] = n % 10;
        for (place = 0; place < 5; place++) {
            if (digits[place] == 0.0f && place < 2 && !shown) {
                SetFlag(&self->panels[row], start + place, 4);
            } else {
                shown = 1;
                SetFlag(&self->panels[row], start + place, 0);
                SetFrame(&self->panels[row], start + place, digits[place]);
            }
        }
        SetFlag(&self->panels[row], start + 5, 0);
        SetFlag(&self->panels[row], start + 6, 0);
    }
}
