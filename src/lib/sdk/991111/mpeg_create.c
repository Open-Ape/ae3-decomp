#include "common.h"

typedef struct {
    u8 data[0x68];
} RefPicture;

typedef struct {
    int (*handler)(void *, void *, void *);
    void *argument, *gp;
} MpegCallback;

typedef struct {
    int state, flags, frameCount;
    s64 pts, dts, flags0, prevPts, prevDts, flags1;
    void *decoder;
} Mpeg;

typedef struct {
    u8 reserved000[0x0c];
    MpegCallback callbacks[7];
    void *streams;
    int streamCount;
    u8 reserved068[0x24];
    int field08C;
    s64 field090;
    int field098, field09C;
    s64 field0A0;
    int field0A8, field0AC, field0B0;
    u8 reserved0B4[0x0c];
    int frameOffset, convertColor;
    int field0C8[8];
    int firstPictureStructure;
    void *output;
    int outputWidth, outputHeight, outputBlocks, picturePending;
    s64 field100;
    int outputState, field10C, field110, field114;
    u8 arena[0x10];
    u8 reserved128[0xa0];
    RefPicture *frame[4], *top[4], *bottom[4];
    RefPicture pictures[9];
    u8 reserved5A0[0x2bc];
    int groupBase, lastPicture, newGroup;
    Mpeg *mpeg;
} Decoder;

void *memset(void *, int, unsigned int);
void _sceMpegError(Decoder *, const char *);
void _sceMpegError1(Decoder *, const char *, int);
extern const char workError[] __asm__("D_00728348");
extern const char tagError[] __asm__("D_007282F8");
extern const char idctError[] __asm__("D_00728320");
void _sceMpegAlalcInit(void *, void *, int);
void _sceMpegAlalcSetDynamic(void *);
void *_sceMpegAlalcAlloc(Decoder *, void *, unsigned int, unsigned int);
int _sceMpegDefaultStopDMA(void *, void *, void *);
int _sceMpegDefaultRestartDMA(void *, void *, void *);
void _clearOnce(Decoder *);
int sceMpegReset(Mpeg *);
int sceMpegClearRefBuff(Mpeg *);

#define DECODER_WORK_SIZE 0x19a0

int sceMpegCreate(Mpeg *mpeg, u8 *work, int size)
{
    Decoder *s;
    int misalignment;
    int remaining;

    memset(work, 0, size);
    s = (Decoder *)((((u32)work + 3) >> 2) << 2);
    remaining = size - ((u8 *)s - work);
    if (remaining < DECODER_WORK_SIZE) {
        _sceMpegError(s, workError);
        return 0;
    }
    mpeg->decoder = s;
    _sceMpegAlalcInit(s->arena, (u8 *)s + DECODER_WORK_SIZE, remaining - DECODER_WORK_SIZE);
    mpeg->state = 0;
    mpeg->flags = 0;
    mpeg->frameCount = 0;
    mpeg->pts = -1;
    mpeg->dts = -1;
    mpeg->flags0 = 0;
    mpeg->prevPts = -1;
    mpeg->prevDts = -1;
    mpeg->flags1 = 0;
    s->field0C8[0] = 0;
    s->field0C8[1] = 0;
    s->field0C8[2] = 0;
    s->field0C8[3] = 0;
    s->field0C8[4] = 0;
    s->field0C8[5] = 0;
    s->field0C8[6] = 0;
    s->field0C8[7] = 0;
    s->firstPictureStructure = 0;
    s->output = 0;
    s->outputWidth = 0;
    s->outputHeight = 0;
    s->outputBlocks = 0;
    s->picturePending = 0;
    s->outputState = 0;
    s->callbacks[0].handler = 0;
    s->callbacks[1].handler = 0;
    s->callbacks[4].handler = 0;
    s->callbacks[5].handler = 0;
    s->callbacks[6].handler = 0;
    s->field100 = -1;
    s->callbacks[2].handler = _sceMpegDefaultStopDMA;
    s->callbacks[3].handler = _sceMpegDefaultRestartDMA;
    s->streams = _sceMpegAlalcAlloc(s, s->arena, 0x800, 8);
    s->streamCount = 0;
    s->field10C = 0;
    s->field110 = 0;
    s->field114 = 0;
    s->field08C = 0;
    s->field090 = 0;
    s->field098 = -1;
    s->field0A0 = 0;
    s->field09C = 0;
    s->frameOffset = 0;
    s->field0A8 = -1;
    s->field0AC = -1;
    s->field0B0 = -1;
    s->mpeg = mpeg;
    s->convertColor = 1;

    _clearOnce(s);
    sceMpegReset(mpeg);
    sceMpegClearRefBuff(mpeg);
    {
        RefPicture *second = &s->pictures[1];
        register RefPicture *first __asm__("$3") = &s->pictures[0];
        s->frame[0] = first;
        s->frame[1] = second;
    }
    s->frame[3] = &s->pictures[2];
    s->top[0] = &s->pictures[3];
    s->top[1] = &s->pictures[4];
    s->top[3] = &s->pictures[5];
    s->bottom[0] = &s->pictures[6];
    s->bottom[1] = &s->pictures[7];
    s->bottom[3] = &s->pictures[8];
    _sceMpegAlalcSetDynamic(s->arena);
    s->lastPicture = -1;
    s->groupBase = 0;
    s->newGroup = 0;

    misalignment = (u32)((u8 *)s + 0x1180) & 63;
    if (misalignment) {
        _sceMpegError1(s, tagError, misalignment);
        return 0;
    }
    misalignment = (u32)((u8 *)s + 0x880) & 63;
    if (misalignment) {
        _sceMpegError1(s, idctError, misalignment);
        return 0;
    }
    return 1;
}
