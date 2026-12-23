#include "text_panel.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

/* A name occupies two aligned quadwords at each comparison and copy. */
struct RecordName {
    s128 lo, hi;
    RecordName() {}
    /* matching device: keep a separate copy for by-value name arguments. */
    RecordName(const RecordName &n) { *this = n; }
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(RecordName n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

/* A style as it stands in the file font_desc.exdb. The later versions do not read the second scale any more. */
struct StyleRecord {
    TextName name;
    TextName nextPagePlace;
    RecordName motion;
    f32 readingY, readingSpacing, readingX, leading, height, sizeY, readingScale, rate;
#ifndef VERSION_SCPS_15096
    f32 gap; /* not in the Japanese version */
#endif
    f32 spacing, width, sizeX, nextPageX, offsetX, scaleX, nextPageY, offsetY, scaleY;
    s32 fadeStart, fadeStep;
};

extern "C" {
extern RecordName D_006DB7F0;
extern char D_006DB810[];
s32 func_001CAC60();
s32 func_00246F88(void *, s32);
s32 func_001CAC1C(u8 **, const RecordName &);
s32 func_001ECE88(RecordName);
void func_001E3A4C(void *);
}

/* Fills in the style of a given name. */
extern "C" void func_001E3CE4(TextStyle *style, const RecordName &input)
{
    RecordName key;
    s128 lo = input.lo;
    key.lo = lo;
    /* matching device: complete the first store before testing the low half. */
    __asm__("" : "+r"(lo) :: "memory");
    s128 hi = input.hi;
    key.hi = hi;
    RecordName *saved = &key;
    /* matching device: preserve the address of the local name. */
    __asm__("" : "+r"(saved));
    s32 empty = equalHalf(lo, 0) && equalHalf(hi, 0);
    if (!(u8)empty) {
        s32 table = func_00246F88(D_006DB810, func_001CAC60());
        if (table) {
            StyleRecord *record = (StyleRecord *)func_001CAC1C((u8 **)table, key);
            if (record) {
                /* The Japanese version reads the second scale too, and the sizes in the other order. */
#ifdef VERSION_SCPS_15096
                style->scaleY = record->scaleY;
                style->scaleX = record->scaleX;
                style->nextPagePlace = record->nextPagePlace;
                style->sizeY = record->sizeY;
                style->sizeX = record->sizeX;
#else
                style->sizeX = record->sizeX;
                style->sizeY = record->sizeY;
                style->nextPagePlace = record->nextPagePlace;
#endif
                style->leading = record->leading;
                style->spacing = record->spacing;
                style->height = record->height;
                style->width = record->width;
                style->rate = record->rate;
                style->readingY = record->readingY;
                style->readingX = record->readingX;
                style->readingSpacing = record->readingSpacing;
                style->offsetX = record->offsetX;
                style->offsetY = record->offsetY;
                style->nextPageX = record->nextPageX;
                style->nextPageY = record->nextPageY;
                style->readingScale = record->readingScale;
                style->fadeStart = record->fadeStart;
                style->fadeStep = record->fadeStep;
#ifndef VERSION_SCPS_15096
                style->gap = record->gap;
#endif
                style->motion = func_001ECE88(record->motion);
                func_001E3A4C(style);
            } else {
                style->fadeStep = 0;
                style->fadeStart = 255;
            }
        }
    }

    if (!(*saved == D_006DB7F0))
        *(RecordName *)&style->name = *saved;
}
