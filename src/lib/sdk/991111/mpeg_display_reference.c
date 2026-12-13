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
    s64 pts, dts, flags;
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
    u8 reserved12C[0x708];
    int displayed;
    u8 reserved838[0x30];
    Mpeg *mpeg;
} Decoder;

s64 __muldi3(s64, s64);
extern const u32 fieldCounts[] __asm__("D_0069E378");
extern const char badDimensions[] __asm__("D_00728488");
int sceSnprintf(char *, int, const char *, ...);
void _sceMpegError(Decoder *, const char *);
void _sceMpegCscStoreRefImage(Decoder *, Picture *);
void _cpr8(Decoder *, Picture *);

void _dispRefImage(Decoder *s, Picture *p, int field)
{
    char error[256];
    Mpeg *mpeg = s->mpeg;
    s64 *pts = &mpeg->pts, *dts = &mpeg->dts, *flags = &mpeg->flags;
    int fits;

    if (s->interpolatePts && p->pts < 0 && s->previousPts >= 0) {
        int fields = (int)s->fields;
        s64 period = s->period;
        s64 oddTimestamp = s->fractional & 1;
        s64 oddPeriod = period & 1;
        int oddFields = fields & 1;
        int carry = (oddFields & oddTimestamp) & oddPeriod;

        mpeg->pts = s->previousPts + ((int)(__muldi3(period, fields) >> 1) + carry);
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
        int outputHeight = s->outputHeight;
        s64 pictureFlags;
        register int timestamp __asm__("$3") = (int)s->mpeg->pts;
        s64 fieldCount;
        int width, height;

        pictureFlags = s->mpeg->flags;
        s->previousPts = timestamp;
        fieldCount = fieldCounts[(int)((s64)((u64)pictureFlags << 27) >> 32) & 15];
        s->fields = fieldCount;
        width = p->displayWidth;
        __asm__("" : "+r"(width) : "r"(fieldCount));
        s->displayWidth = width;
        height = p->displayHeight;
        __asm__ volatile("" : "+r"(height) : : "memory");
        s->displayHeight = height;
        s->horizontal[0] = p->horizontal[0];
        s->horizontal[1] = p->horizontal[1];
        s->horizontal[2] = p->horizontal[2];
        s->vertical[0] = p->vertical[0];
        s->vertical[1] = p->vertical[1];
        s->vertical[2] = p->vertical[2];
        if (outputHeight)
            fits = s->outputWidth >= p->width && outputHeight >= p->height;
        else
            fits = s->outputBlocks >= p->mbWidth * p->mbHeight;
    }
    if (!fits) {
        sceSnprintf(error, sizeof(error), badDimensions, p->width, p->height);
        _sceMpegError(s, error);
        __asm__("" : "+r"(fits));
    }
    if (fits && p->decoded == 1) {
        if (s->convertColor)
            _sceMpegCscStoreRefImage(s, p);
        else
            _cpr8(s, p);
        if (s->hasReference != 2) {
            s->hasReference = 2;
            s->frameOffset = s->frameNumber;
        }
        s->displayed = 1;
    }
}
