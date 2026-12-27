#include "common.h"

extern "C" {
s32 characterSets_usesRanges(void);
void characterSet_getRange(s32 block, u16 *first, u16 *last);
void characterSets_addMissing(s32 code);
s32 textCode_unicodeToJis(u16 code);
s32 textCode_jisToIndex(s32 entry);
void LetterSpriteLists_add(void *lists, void *glyph, u32 page);
void *buttonPicture_get(void);
}

/* Layouts inferred from the fields used here. */
struct Glyph {
    s32 unk0;
    union { u16 code; s32 word; };
    s32 unk8;
    s32 cell;
};
struct Font {
    void *lists;
    s32 cellsPerPage;
};

/* The four codes that select a pad button picture. */
inline bool isButton(s32 code) { return code >= 0xFFEB && code <= 0xFFEE; }

/* Finds the texture page and cell of a glyph and adds the glyph to that page. */
extern "C" void Font_addLetter(Font *self, Glyph *glyph)
{
#ifdef VERSION_SCPS_15096
    /* This version has one kind of font. */
    s32 entry = textCode_unicodeToJis(glyph->code);
    if (entry != 0) {
        s32 index = textCode_jisToIndex(entry);
        glyph->cell = index % self->cellsPerPage;
        LetterSpriteLists_add(self->lists, glyph, index / self->cellsPerPage);
    } else {
        buttonPicture_get();
        if (isButton(glyph->code))
            LetterSpriteLists_add(self->lists, glyph, 0);
    }
#else
    if (characterSets_usesRanges() == 0) {
        s32 entry = textCode_unicodeToJis(glyph->code);
        if (entry != 0) {
            s32 index = textCode_jisToIndex(entry);
            glyph->cell = index % self->cellsPerPage;
            LetterSpriteLists_add(self->lists, glyph, index / self->cellsPerPage);
        } else {
            buttonPicture_get();
            if (isButton(glyph->code))
                LetterSpriteLists_add(self->lists, glyph, 0);
        }
    } else if (characterSets_usesRanges() == 1) {
        if (glyph->word != 0) {
            u16 index;
            u16 first0, last0, first1, last1, first2, last2, first3, last3, first4, last4;
            /* matching device: each range is fetched and tested in one chained condition. */
            if ((characterSet_getRange(6, &first0, &last0), (u16)(last0 - first0) >= (index = glyph->code - first0)) ||
                (characterSet_getRange(3, &first1, &last1), (u16)(last1 - first1) >= (index = glyph->code - first1)) ||
                (characterSet_getRange(1, &first2, &last2), (u16)(last2 - first2) >= (index = glyph->code - first2)) ||
                (characterSet_getRange(7, &first3, &last3), (u16)(last3 - first3) >= (index = glyph->code - first3)) ||
                (characterSet_getRange(2, &first4, &last4), (u16)(last4 - first4) >= (index = glyph->code - first4))) {
                glyph->cell = index % self->cellsPerPage;
                LetterSpriteLists_add(self->lists, glyph, index / self->cellsPerPage);
            } else {
                characterSets_addMissing(glyph->code);
            }
        }
    }
#endif
}
