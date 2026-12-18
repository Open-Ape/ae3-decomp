#include "quadword_pair.h"

/* Partial layout inferred from the two selection modes and the row limit. */
typedef struct {
    u8 pad00[0x30];
    s32 choice;
    u8 pad34[0x20];
    s32 mode;
    s32 page;
    s32 row;
    s32 scroll;
} Selection;

s32 func_0012FF24(s32, s32);
s32 func_00362178(const QuadwordPair *);
s32 func_0038AA78(void *, s32);
s32 func_00499010(Selection *, s32);

extern s32 D_00699D38;
extern s32 D_006A5AAC;
extern QuadwordPair D_006CA700, D_006CA720, D_006CA740, D_006CA760;
extern QuadwordPair D_006CA780, D_006CA7A0, D_006CA7C0, D_006CA7E0;

void func_00499344(Selection *self)
{
    QuadwordPair key;
    s32 count;
    s32 *input = &D_00699D38;

    if (self->mode == 0) {
        if (func_0038AA78(input, 0) == 1) {
            if (self->choice != 0) {
                key = D_006CA700;
                func_00362178(&key);
            }
            self->choice = 0;
        } else if (func_0038AA78(input, 0) == 2) {
            if (self->choice != 1) {
                key = D_006CA720;
                func_00362178(&key);
            }
            self->choice = 1;
        }
        return;
    }

    /* matching device: reuse the same comparison value in both page controls. */
    s32 one = 1;
    if (func_0038AA78(input, 4) == 3) {
        if (self->page != one) {
            self->row = 0;
            self->page--;
            self->scroll = 0;
            func_00499010(self, self->page);
            key = D_006CA740;
            func_00362178(&key);
        }
    } else if (func_0038AA78(input, 4) == 4) {
        s32 last = func_0012FF24(D_006A5AAC, 20) ? 7 : 6;
        if (last != self->page) {
            self->row = 0;
            self->page++;
            self->scroll = 0;
            func_00499010(self, self->page);
            key = D_006CA760;
            func_00362178(&key);
        }
    } else if (func_0038AA78(input, 4) == one) {
        if (self->row == 0) {
            if (self->scroll != 0) {
                self->scroll--;
                func_00499010(self, self->page);
                key = D_006CA780;
                func_00362178(&key);
            }
        } else {
            self->row--;
            key = D_006CA7A0;
            func_00362178(&key);
        }
    } else if (func_0038AA78(input, 4) == 2) {
        count = 0;
        switch (self->page) {
        case 1: count = 26; break;
        case 2: count = 15; break;
        case 3: count = 7; break;
        case 4: count = 11; break;
        case 5: count = 6; break;
        case 6: count = 18; break;
        case 7: count = 8; break;
        }
        if (self->row >= 5) {
            if (self->scroll + self->row >= count - 1) {
                self->scroll = count - self->row - 1;
            } else {
                self->scroll++;
                func_00499010(self, self->page);
                key = D_006CA7C0;
                func_00362178(&key);
            }
        } else if (self->row >= count) {
            self->row = count;
        } else {
            self->row++;
            key = D_006CA7E0;
            func_00362178(&key);
        }
    }
}
