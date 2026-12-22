#include "common.h"

extern "C" {
s32 func_001DFC2C(void);
void func_001DF98C(s32 block, u16 *first, u16 *last);
void func_001DFB80(s32 code);
s32 func_001F1258(u16 code);
s32 func_001F1210(s32 entry);
void func_001EACDC(void *lists, void *glyph, u32 page);
void *func_001DE4FC(void);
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
extern "C" void func_001EB0D8(Font *self, Glyph *glyph)
{
#ifdef VERSION_SCPS_15096
    /* This version has one kind of font. */
    s32 entry = func_001F1258(glyph->code);
    if (entry != 0) {
        s32 index = func_001F1210(entry);
        glyph->cell = index % self->cellsPerPage;
        func_001EACDC(self->lists, glyph, index / self->cellsPerPage);
    } else {
        func_001DE4FC();
        if (isButton(glyph->code))
            func_001EACDC(self->lists, glyph, 0);
    }
#else
    if (func_001DFC2C() == 0) {
        s32 entry = func_001F1258(glyph->code);
        if (entry != 0) {
            s32 index = func_001F1210(entry);
            glyph->cell = index % self->cellsPerPage;
            func_001EACDC(self->lists, glyph, index / self->cellsPerPage);
        } else {
            func_001DE4FC();
            if (isButton(glyph->code))
                func_001EACDC(self->lists, glyph, 0);
        }
    } else if (func_001DFC2C() == 1) {
        if (glyph->word != 0) {
            u16 index;
            u16 first0, last0, first1, last1, first2, last2, first3, last3, first4, last4;
            /* matching device: each range is fetched and tested in one chained condition. */
            if ((func_001DF98C(6, &first0, &last0), (u16)(last0 - first0) >= (index = glyph->code - first0)) ||
                (func_001DF98C(3, &first1, &last1), (u16)(last1 - first1) >= (index = glyph->code - first1)) ||
                (func_001DF98C(1, &first2, &last2), (u16)(last2 - first2) >= (index = glyph->code - first2)) ||
                (func_001DF98C(7, &first3, &last3), (u16)(last3 - first3) >= (index = glyph->code - first3)) ||
                (func_001DF98C(2, &first4, &last4), (u16)(last4 - first4) >= (index = glyph->code - first4))) {
                glyph->cell = index % self->cellsPerPage;
                func_001EACDC(self->lists, glyph, index / self->cellsPerPage);
            } else {
                func_001DFB80(glyph->code);
            }
        }
    }
#endif
}
