#include "common.h"

typedef struct {
    void *pixels;
    int width, height, mbWidth, mbHeight;
    s64 pts, dts;
    int decoded, pictureType, structure, progressiveSequence, progressiveFrame;
    int topFieldFirst, repeatFirstField, horizontal[3], vertical[3], displayWidth, displayHeight;
} Picture;
typedef struct {
    u8 reserved[0x10];
    s64 pts, dts, flags, secondPts, secondDts, secondFlags;
} Mpeg;
typedef struct {
    u8 reserved[8];
    int hasReference;
    u8 reserved00C[0x80];
    int interpolatePts;
    s64 period;
    int previousPts, fractional;
    s64 fields;
    u8 reserved0A8[0x18];
    int frameOffset, convertColor;
    int horizontal[3], vertical[3], displayWidth, displayHeight;
    int firstPictureStructure;
    void *output;
    int outputWidth, outputHeight, outputBlocks, picturePending;
    s64 overridePts;
    int outputState;
    u8 reserved10C[0x1c];
    int frameNumber;
    u8 reserved12C[0x58];
    int structure;
    u8 reserved188[0x6ac];
    int displayed;
    u8 reserved838[0x30];
    Mpeg *mpeg;
} Decoder;

s64 __muldi3(s64, s64);
extern const char badDimensions[] __asm__("D_00728488");
int sceSnprintf(char *, int, const char *, ...);
void _sceMpegError(Decoder *, const char *);
void _sceMpegCscStoreRefImage(Decoder *, Picture *);
void _cpr8(Decoder *, Picture *);

static inline void saveTiming(Decoder *s, Picture *p, int second)
{
    Mpeg *mpeg = s->mpeg;
    s64 *pts = second ? &mpeg->secondPts : &mpeg->pts;
    s64 *dts = second ? &mpeg->secondDts : &mpeg->dts;
    s64 *flags = second ? &mpeg->secondFlags : &mpeg->flags;
    register int previous __asm__("$3");

    if (second)
        previous = s->previousPts;
    if (s->interpolatePts && p->pts < 0 && (second ? previous : s->previousPts) >= 0) {
        int fields = second ? 1 : (int)s->fields;
        s64 period = s->period;
        s64 oddTimestamp = s->fractional & 1;
        s64 oddPeriod = period & 1;
        int oddFields = fields & 1;
        int carry = (oddFields & oddTimestamp) & oddPeriod;
        s64 product = second ? period : __muldi3(period, fields);
        if (second)
            mpeg->secondPts = previous + ((int)(product >> 1) + carry);
        else
            mpeg->pts = s->previousPts + ((int)(product >> 1) + carry);
        if (second)
            __asm__("" ::: "memory");
        if (oddFields & s->period)
            s->fractional++;
    } else {
        *pts = p->pts;
    }
    if (s->outputState == 2 && s->overridePts >= 0) {
        *pts = s->overridePts;
        s->outputState = 0;
        s->overridePts = -1;
    }
    *dts = p->dts;
    *flags = ((s64)p->progressiveSequence << 8) | ((s64)p->progressiveFrame << 7) |
             ((s64)p->topFieldFirst << 6) | ((s64)p->repeatFirstField << 5) |
             ((s64)p->structure << 3) | (s64)p->pictureType;
    {
        register int timestamp __asm__("$3") = second ? (int)s->mpeg->secondPts : (int)s->mpeg->pts;
        s->previousPts = timestamp;
    }
    s->fields = 1;

}

void _dispRefImageField(Decoder *s, Picture *top, Picture *bottom, int field)
{
    char error[256];
    Picture *first, *second;
    int order = 0, fits;
    Mpeg *mpeg;

    if (s->structure == 2) {
        first = top;
        second = bottom;
        order = 64;
    } else {
        first = bottom;
        second = top;
    }
    saveTiming(s, first, 0);
    saveTiming(s, second, 1);
    mpeg = s->mpeg;
    mpeg->flags |= order;
    mpeg->secondFlags |= order;
    s->displayWidth = first->displayWidth;
    s->displayHeight = first->displayHeight;
    s->horizontal[0] = first->horizontal[0];
    s->horizontal[1] = second->horizontal[1];
    s->vertical[0] = first->vertical[0];
    s->vertical[1] = second->vertical[1];
    if (s->outputHeight)
        fits = s->outputWidth >= top->width && s->outputHeight >= top->height;
    else
        fits = s->outputBlocks >= top->mbWidth * top->mbHeight;
    if (!fits) {
        sceSnprintf(error, sizeof(error), badDimensions, top->width, top->height);
        _sceMpegError(s, error);
        __asm__("" : "+r"(fits));
    }
    if (fits && top->decoded == 1 && bottom->decoded == 1) {
        top->mbHeight <<= 1;
        if (s->convertColor)
            _sceMpegCscStoreRefImage(s, top);
        else
            _cpr8(s, top);
        top->mbHeight >>= 1;
        if (s->hasReference != 2) {
            s->hasReference = 2;
            s->frameOffset = s->frameNumber;
        }
        s->displayed = 1;
    }
}
