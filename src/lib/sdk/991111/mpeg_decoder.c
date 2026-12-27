#include "common.h"

typedef int (*MpegHandler)(void *mpeg, void *event, void *argument);
typedef struct {
    MpegHandler handler;
    void *argument;
    void *gp;
} MpegCallback;

typedef struct {
    u64 id, mask;
    MpegHandler handler;
    void *argument;
    void *gp;
} StreamCallback;

typedef struct { u8 reserved[0x28]; int decoded; } RefPicture;
typedef struct {
    int reserved000, delayed, hasReference;
    MpegCallback callbacks[7];
    StreamCallback *streams;
    int streamCount;
    u8 reserved068[0x58];
    int frameOffset;
    s32 convertColor;
    u8 reserved0C8[0x20];
    s32 firstPictureStructure;
    void *output;
    s32 outputWidth;
    s32 outputHeight;
    s32 outputBlocks;
    s32 picturePending;
    u8 reserved100[8];
    int outputState;
    u8 reserved10C[0x1c];
    int frameNumber, reserved12C, fieldPending;
    s32 width, height;
    u8 reserved13C[8];
    s32 bitRate, vbvSize;
    s32 progressiveSequence;
    s32 chromaFormat;
    s32 matrixCoefficients;
    s32 displayWidth;
    s32 displayHeight;
    int pictureType;
    s32 fullPelForward, forwardFCode, fullPelBackward, backwardFCode;
    s32 fCode[2][2];
    s32 pictureStructure;
    s32 topFieldFirst;
    s32 framePredFrameDct, concealmentMotionVectors;
    s32 repeatFirstField;
    s32 progressiveFrame;
    s32 centerHorizontal[3];
    s32 centerVertical[3];
    s32 closedGroup;
    s32 brokenLink;
    int pictureIndex;
    int macroblockSeen;
    u32 reserved1C4;
    RefPicture *frame[4], *topField[4], *bottomField[4];
    u8 reserved1F8[0x3a8];
    struct { u8 reserved[0x13c]; int skipped; } macroblocks[2];
    int activeBlock;
    u32 reserved824;
    s32 ipuPending;
    s32 ipuCommand;
    u8 reserved830[8];
    s64 pts, dts;
    u32 bitWindow;
    int bitCount;
    s32 hasIntraMatrix;
    s32 hasNonIntraMatrix;
    s32 mpeg2;
    s32 groupBase;
    s32 lastPicture;
    s32 newGroup;
    void *mpeg;
    u8 reserved86C[12];
    int endOfStream;
} Decoder;
typedef struct { u8 reserved[8]; int frameNumber; u8 reserved00C[0x34]; Decoder *state; } Mpeg;

u32 _sceMpegNextBit(Decoder *state, int count);
void _extensionAndUserData(Decoder *state);
void mpeg_waitIpuIdle_header(Decoder *state);
void _sceMpegError(Decoder *state, const char *message);
extern const char unsupportedChroma[] __asm__("D_00728730");
extern const char unsupportedProfile[] __asm__("D_00728758");
extern const char intraChromaError[] __asm__("D_00728778");
extern const char nonIntraChromaError[] __asm__("D_007287A0");
int _getpic(Mpeg *);
int _decodeOrSkipField(Mpeg *, int, int);
int _decodeOrSkipFrame(Mpeg *, int, int);
#define IPU_CONTROL (*(volatile u32 *)0x10002010)
#define IPU_COMMAND (*(volatile u32 *)0x10002000)

int sceSnprintf(char *, int, const char *, ...);
int DIntr(void);
int EIntr(void);
int sceIpuSync(int, int);
extern const char invalidSkippedMb[] __asm__("D_00728640");
void _sequenceHeader(Decoder *);
extern const char bdecError[] __asm__("D_00728530");
#define REG32(address) (*(volatile u32 *)(address))
typedef struct { int type; const char *message; } ErrorEvent;
int _sceMpegDispatchMpegCallback(Mpeg *mpeg, void *event);
void _ErrMessage(const char *message);

void mpeg_waitIpuIdle_picture(Decoder *);
u64 _sceMpegWaitIpuIdle64(Decoder *);
void mpeg_flushBuf_header(Decoder *, int);

void _motionVector(Decoder *, int *, int *, int, int, int, int, int);
void _dispRefImage(Decoder *, RefPicture *, int);
void _dispRefImageField(Decoder *, RefPicture *, RefPicture *, int);
int _sceMpegPictureData0(Decoder *);
extern const char unfinishedField[] __asm__("D_00728428");
extern const char invalidStructure[] __asm__("D_00728448");
extern const char cannotFlush[] __asm__("D_007284B8");


static inline void *set_gp(void *gp) {
    void *old;
    __asm__ volatile("move %0,$gp\n\tmove $gp,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}


void _clearEach(Decoder *s)
{
    int enabled;
    s->ipuPending = 1;
    s->macroblockSeen = 0;
    enabled = DIntr();
    REG32(0x1000f590) = REG32(0x1000f520) | 0x10000;
    REG32(0x1000b000) = 0;
    REG32(0x1000b400) = 0;
    REG32(0x1000d400) = 0;
    REG32(0x1000f590) = REG32(0x1000f520) & ~0x10000u;
    if (enabled)
        EIntr();
    REG32(0x1000b020) = 0;
    REG32(0x1000b420) = 0;
    REG32(0x1000d420) = 0;
    IPU_CONTROL = 0x40000000;
    sceIpuSync(0, 0);
}

void _sequenceExtension(Decoder *s)
{
    u32 header;
    u32 width, height, rate, profile, vbv;
    s->mpeg2 = 1;
    *(u32 *)0x10002010 = IPU_CONTROL & ~(1u << 23);
    header = _sceMpegNextBit(s, 28);
    rate = (header >> 1) & 0xfff;
    height = (header >> 13) & 3;
    width = (header >> 15) & 3;
    s->chromaFormat = (header >> 17) & 3;
    if (s->chromaFormat != 1)
        _sceMpegError(s, unsupportedChroma);
    s->progressiveSequence = (header >> 19) & 1;
    profile = header >> 20;
    vbv = _sceMpegNextBit(s, 16) >> 8;
    if (profile != 0x48 && profile != 0x58 && profile != 0x44)
        _sceMpegError(s, unsupportedProfile);
    s->width = (width << 12) | (s->width & 0xfff);
    s->height = (height << 12) | (s->height & 0xfff);
    s->bitRate += rate << 18;
    s->vbvSize += vbv << 10;
}

void _sequenceDisplayExtension(Decoder *s)
{
    _sceMpegNextBit(s, 3);
    if (_sceMpegNextBit(s, 1)) {
        _sceMpegNextBit(s, 8);
        _sceMpegNextBit(s, 8);
        s->matrixCoefficients = _sceMpegNextBit(s, 8);
    }
    s->displayWidth = _sceMpegNextBit(s, 14);
    _sceMpegNextBit(s, 1);
    s->displayHeight = _sceMpegNextBit(s, 14);
}

void _groupOfPicturesHeader(Decoder *s)
{
    s->picturePending = 0;
    s->newGroup = 1;
    s->groupBase = s->lastPicture + 1;
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 5);
    _sceMpegNextBit(s, 6);
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 6);
    _sceMpegNextBit(s, 6);
    s->closedGroup = _sceMpegNextBit(s, 1);
    s->brokenLink = _sceMpegNextBit(s, 1);
    _extensionAndUserData(s);
}

void _quantMatrixExtension(Decoder *s)
{
    if ((s->hasIntraMatrix = _sceMpegNextBit(s, 1)) != 0) {
        mpeg_waitIpuIdle_header(s);
        IPU_COMMAND = 0x50000000;
        s->ipuCommand = 0x50000000;
        s->ipuPending = 1;
        mpeg_waitIpuIdle_header(s);
    }
    if ((s->hasNonIntraMatrix = _sceMpegNextBit(s, 1)) != 0) {
        mpeg_waitIpuIdle_header(s);
        IPU_COMMAND = 0x58000000;
        s->ipuCommand = 0x50000000;
        s->ipuPending = 1;
        mpeg_waitIpuIdle_header(s);
    }
    if (_sceMpegNextBit(s, 1))
        _sceMpegError(s, intraChromaError);
    if (_sceMpegNextBit(s, 1))
        _sceMpegError(s, nonIntraChromaError);
}

void _pictureDisplayExtension(Decoder *s)
{
    int count, i;
    if (s->progressiveSequence) {
        if (s->repeatFirstField)
            count = s->topFieldFirst ? 3 : 2;
        else
            count = 1;
    } else if (s->pictureStructure != 3) {
        count = 1;
    } else {
        count = s->repeatFirstField ? 3 : 2;
    }
    for (i = 0; i < count; i++) {
        s->centerHorizontal[i] = _sceMpegNextBit(s, 16);
        _sceMpegNextBit(s, 1);
        s->centerVertical[i] = _sceMpegNextBit(s, 16);
        _sceMpegNextBit(s, 1);
    }
}

void flushByteBoundary(Decoder *s)
{
    int count;
    mpeg_waitIpuIdle_header(s);
    count = (0 - (REG32(0x10002020) & 7)) & 7;
    if (count)
        mpeg_flushBuf_header(s, count);
}

int sceMpegGetPicture(Mpeg *mpeg, void *output, int blocks)
{
    Decoder *s = mpeg->state;
    s->output = (void *)(((u32)output & 0x0fffffff) | 0x20000000);
    s->outputBlocks = blocks;
    s->outputWidth = 0;
    s->outputHeight = 0;
    s->convertColor = 1;
    return _getpic(mpeg);
}

int sceMpegGetPictureRAW8(Mpeg *mpeg, void *output, int blocks)
{
    Decoder *s = mpeg->state;
    s->output = (void *)(((u32)output & 0x0fffffff) | 0x20000000);
    s->outputBlocks = blocks;
    s->convertColor = 0;
    s->outputHeight = 0;
    s->outputWidth = 0;
    return _getpic(mpeg);
}

int sceMpegGetPictureRAW8xy(Mpeg *mpeg, void *output, int width, int height)
{
    Decoder *s = mpeg->state;
    s->output = (void *)(((u32)output & 0x0fffffff) | 0x20000000);
    s->outputBlocks = width * height;
    s->outputWidth = width * 16;
    s->convertColor = 0;
    s->outputHeight = height * 16;
    return _getpic(mpeg);
}

int _decodeOrSkip(Mpeg *mpeg, int picture, int limit)
{
    if (mpeg->state->pictureStructure != 3)
        return _decodeOrSkipField(mpeg, picture, limit);
    return _decodeOrSkipFrame(mpeg, picture, limit);
}

void _sceMpegError(Decoder *s, const char *message)
{
    ErrorEvent event;
    void *mpeg = s->mpeg;
    if (mpeg && s && s->callbacks[0].handler) {
        event.type = 0;
        event.message = message;
        _sceMpegDispatchMpegCallback(mpeg, &event);
    } else {
        _ErrMessage(message);
    }
}

void _sceMpegError1(Decoder *s, const char *format, int value)
{
    char message[256];
    sceSnprintf(message, sizeof(message), format, value);
    _sceMpegError(s, message);
}

/* Consume the MPEG-2 copyright extension, including its three marker bits. */
int _copyrightExtension(Decoder *s)
{
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 8);
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 7);
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 20);
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 22);
    _sceMpegNextBit(s, 1);
    return _sceMpegNextBit(s, 22);
}

u32 _sceMpegPeepBit(Decoder *s, int count)
{
    if (s->ipuPending || s->bitCount < count) {
        mpeg_waitIpuIdle_picture(s);
        IPU_COMMAND = 0x40000000;
        s->ipuPending = 0;
        s->ipuCommand = 0x40000000;
        s->bitWindow = (s32)_sceMpegWaitIpuIdle64(s);
        s->bitCount = 32;
    }
    return s->bitWindow >> (32 - count);
}

void _sceMpegFlushBuf(Decoder *s, int count)
{
    u32 command;
    mpeg_waitIpuIdle_picture(s);
    command = count | 0x40000000u;
    IPU_COMMAND = command;
    s->ipuCommand = command & 0xf0000000;
    if (s->ipuCommand == 0x20000000 || s->ipuCommand == 0x30000000 || s->ipuCommand == 0x40000000)
        s->ipuPending = 0;
    else
        s->ipuPending = 1;
    s->bitWindow = (s32)_sceMpegWaitIpuIdle64(s);
    s->bitCount = 32;
}

int _decPicture(Decoder *s)
{
    RefPicture *ref;
    int result;
    if (s->pictureStructure == 3 && s->fieldPending) {
        _sceMpegError(s, unfinishedField);
        s->fieldPending = 0;
    }
    switch (s->pictureStructure) {
    case 3:
        ref = s->frame[2];
        break;
    case 1:
        ref = s->topField[2];
        break;
    case 2:
        ref = s->bottomField[2];
        break;
    default:
        ref = s->frame[2];
        _sceMpegError(s, invalidStructure);
        break;
    }
    result = _sceMpegPictureData0(s);
    if (result)
        ref->decoded = 1;
    return result;
}

void _sceMpegOutputFrame(Decoder *s, int frameNumber, int display)
{
    if (display) {
        if (s->pictureStructure == 3) {
            _dispRefImage(s, s->pictureType == 3 ? s->frame[3] : s->frame[0], frameNumber - 1);
        } else {
            RefPicture *top, *bottom;
            if (s->pictureType == 3) {
                top = s->topField[3];
                bottom = s->bottomField[3];
            } else {
                top = s->topField[0];
                bottom = s->bottomField[0];
            }
            _dispRefImageField(s, top, bottom, frameNumber - 1);
        }
    }
    if (s->outputState == 1)
        s->outputState = 2;
}

int _sceMpegFlush(Mpeg *mpeg)
{
    Decoder *s = mpeg->state;
    int result = 0;
    if (s->delayed && s->hasReference) {
        int frame = s->frameNumber;
        if (s->fieldPending)
            _sceMpegError(s, cannotFlush);
        else if (s->pictureStructure == 3)
            _dispRefImage(s, s->frame[1], frame - 1);
        else
            _dispRefImageField(s, s->topField[1], s->bottomField[1], frame - 1);
        s->fieldPending = 0;
        mpeg->frameNumber = s->frameNumber - s->frameOffset;
        s->delayed = 0;
        result = 1;
    }
    return result;
}

MpegHandler sceMpegAddCallback(Mpeg *mpeg, int type, MpegHandler handler, void *argument)
{
    Decoder *s = mpeg->state;
    MpegHandler old = s->callbacks[type].handler;
    void *gp;
    s->callbacks[type].handler = handler;
    s->callbacks[type].argument = argument;
    __asm__ volatile("move %0,$gp" : "=r"(gp));
    s->callbacks[type].gp = gp;
    return old;
}

int _sceMpegDispatchMpegCallback(Mpeg *mpeg, void *event)
{
    Decoder *s;
    MpegHandler handler;
    int result = 0;
    if (mpeg && (s = mpeg->state) && (handler = s->callbacks[*(int *)event].handler)) {
        void *saved = set_gp(s->callbacks[*(int *)event].gp);
        result = handler(mpeg, event, s->callbacks[*(int *)event].argument);
        set_gp(saved);
    }
    return result;
}

int _sceMpegDispatchMpegCbNodata(Mpeg *mpeg)
{
    struct { int type; u8 payload[20]; } event;
    Decoder *s;
    MpegHandler handler;
    event.type = 1;
    if (mpeg && (s = mpeg->state) && (handler = s->callbacks[event.type].handler)) {
        void *saved = set_gp(s->callbacks[event.type].gp);
        handler(mpeg, &event, s->callbacks[event.type].argument);
        set_gp(saved);
    }
    return 1;
}

typedef struct { u32 start, size, next; } MpegArena;
extern const char exhaustedArena[] __asm__("D_00728468");
void *_sceMpegAlalcAlloc(Decoder *s, MpegArena *arena, u32 size, u32 align)
{
    u32 address = ((arena->next + align - 1) / align) * align;
    if (address + size <= arena->start + arena->size) {
        arena->next = address + size;
    } else {
        _sceMpegError(s, exhaustedArena);
        address = 0;
    }
    return (void *)address;
}

typedef struct { u64 id, mask; } StreamType;
extern StreamType streamTypes[10] __asm__("D_0069E3B8");

inline u64 _sceMpegType2id(unsigned type, int channel)
{
    u64 result = 0;
    int shift = 0;
    if (type < 10) {
        switch (streamTypes[type].mask) {
        case 0xffffffffffULL: shift = 0; break;
        case 0xffff000000ULL: shift = 24; break;
        case 0xff00000000ULL: shift = 32; break;
        default: return 0;
        }
        result = streamTypes[type].id | ((u64)channel << shift);
    }
    return result;
}

MpegHandler sceMpegAddStrCallback(Mpeg *mpeg, unsigned type, int channel, MpegHandler handler, void *argument)
{
    Decoder *s = mpeg->state;
    StreamCallback *streams = s->streams;
    MpegHandler previous = 0;
    u64 id = _sceMpegType2id(type, channel);
    int i;
    for (i = 0; i < s->streamCount; i++) {
        if (id == streams[i].id) {
            previous = streams[i].handler;
            break;
        }
    }
    if (i < 64) {
        void *gp;
        streams[i].id = id;
        streams[i].mask = streamTypes[type].mask;
        streams[i].handler = handler;
        streams[i].argument = argument;
        __asm__ volatile("move %0,$gp" : "=r"(gp) : : "memory");
        streams[i].gp = gp;
        s->streamCount++;
    }
    return previous;
}

void receiveDataFromIPU(void *dest, int bytes)
{
    u32 address = (u32)dest;
    int enabled = DIntr();
    if (address >> 28 == 7) {
        address &= 0x0fffffff;
        address |= 0x80000000;
    } else
        address &= 0x0fffffff;
    REG32(0x1000b010) = address;
    REG32(0x1000b020) = bytes >> 4;
    REG32(0x1000b000) = 0x100;
    if (enabled)
        EIntr();
}

void sceIpuInit(void);

int sceMpegInit(void)
{
    int enabled = DIntr();
    REG32(0x1000f590) = REG32(0x1000f520) | 0x10000;
    REG32(0x1000b000) &= ~0x100u;
    REG32(0x1000b400) &= ~0x100u;
    REG32(0x1000f590) = REG32(0x1000f520) & ~0x10000u;
    if (enabled)
        EIntr();
    {
        volatile u32 *fromIpu = (volatile u32 *)0x1000b020;
        u32 *toIpu = (u32 *)0x1000b420;
        __asm__ volatile("" : "+r"(fromIpu));
        __asm__ volatile("" : "+r"(toIpu));
        *fromIpu = 0;
        *toIpu = 0;
    }
    sceIpuInit();
    return 1;
}

void _sceMpegStopIpuDma(void)
{
    int enabled = DIntr();
    REG32(0x1000f590) = REG32(0x1000f520) | 0x10000;
    REG32(0x1000b000) = 0;
    REG32(0x1000b400) = 0;
    REG32(0x1000f590) = REG32(0x1000f520) & ~0x10000u;
    if (enabled)
        EIntr();
    REG32(0x1000b020) = 0;
    REG32(0x1000b420) = 0;
    IPU_CONTROL = 0x40000000;
}

void _sceMpegErrorBdec(Decoder *s)
{
    struct { int type; u8 payload[28]; } event;
    int enabled;
    _sceMpegError(s, bdecError);
    event.type = 2;
    _sceMpegDispatchMpegCallback(s->mpeg, &event);
    IPU_CONTROL = 0x40000000;
    event.type = 3;
    _sceMpegDispatchMpegCallback(s->mpeg, &event);
    enabled = DIntr();
    REG32(0x1000f590) = REG32(0x1000f520) | 0x10000;
    REG32(0x1000b000) = 0;
    REG32(0x1000f590) = REG32(0x1000f520) & ~0x10000u;
    if (enabled)
        EIntr();
    REG32(0x1000b020) = 0;
}

u32 _sceMpegNextBit(Decoder *s, int count)
{
    u32 result, command;
    mpeg_waitIpuIdle_picture(s);
    if (s->ipuPending || s->bitCount < count) {
        IPU_COMMAND = 0x40000000;
        s->ipuPending = 0;
        s->ipuCommand = 0x40000000;
        s->bitWindow = (s32)_sceMpegWaitIpuIdle64(s);
    }
    result = s->bitWindow >> (32 - count);
    s->bitCount = 32;
    command = count | 0x40000000u;
    IPU_COMMAND = command;
    s->ipuCommand = command & 0xf0000000;
    if (s->ipuCommand == 0x20000000 || s->ipuCommand == 0x30000000 || s->ipuCommand == 0x40000000)
        s->ipuPending = 0;
    else
        s->ipuPending = 1;
    s->bitWindow = (s32)_sceMpegWaitIpuIdle64(s);
    return result;
}

static inline u32 bufferedIpuBits(void)
{
    u32 pointer = REG32(0x10002020);
    return ((pointer & 0xff00) >> 1) + ((pointer & 0x30000) >> 9) - (pointer & 0x7f);
}

void _sceMpegWaitIpuIdle(Decoder *s)
{
    int polls = 0;
    while ((IPU_CONTROL & 0x80004000) == 0x80000000) {
        u32 available = bufferedIpuBits();
        if ((s->ipuCommand == 0x20000000 || s->ipuCommand == 0x30000000 || s->ipuCommand == 0x40000000) &&
            available < 32 && !REG32(0x1000b420)) {
            _sceMpegDispatchMpegCbNodata(s->mpeg);
            polls = 0;
            if (s->endOfStream) {
                _sceMpegStopIpuDma();
                break;
            }
        }
        if (polls++ > 5000) {
            _sceMpegDispatchMpegCbNodata(s->mpeg);
            polls = 0;
            if (s->endOfStream) {
                _sceMpegStopIpuDma();
                break;
            }
        }
    }
    s->ipuCommand = 0;
}

u64 _sceMpegWaitIpuIdle64(Decoder *s)
{
    int polls = 0;
    s64 command;
    while ((command = *(volatile s64 *)0x10002000) < 0 && !(IPU_CONTROL & 0x4000)) {
        u32 available = bufferedIpuBits();
        if ((s->ipuCommand == 0x20000000 || s->ipuCommand == 0x30000000 || s->ipuCommand == 0x40000000) &&
            available < 32 && !REG32(0x1000b420)) {
            _sceMpegDispatchMpegCbNodata(s->mpeg);
            polls = 0;
            if (s->endOfStream) {
                _sceMpegStopIpuDma();
                break;
            }
        }
        if (polls++ > 500) {
            _sceMpegDispatchMpegCbNodata(s->mpeg);
            polls = 0;
            if (s->endOfStream) {
                _sceMpegStopIpuDma();
                break;
            }
        }
    }
    s->ipuCommand = 0;
    return command;
}

int _skipMB0(Decoder *s, int *motion, int *motionType, int *fieldSelect, int *flags)
{
    int ok = 1;
    s->macroblocks[s->activeBlock].skipped = 1;
    s->macroblockSeen = 1;
    if (s->pictureType == 2)
        motion[0] = motion[1] = motion[4] = motion[5] = 0;
    if (s->pictureStructure == 3) *motionType = 2;
    else {
        *motionType = 1;
        fieldSelect[0] = fieldSelect[1] = s->pictureStructure == 2;
    }
    if (s->pictureType == 1) {
        _sceMpegError(s, invalidSkippedMb);
        ok = 0;
    }
    *flags &= ~1;
    return ok;
}

static inline void setIpuPictureFlag(u32 bits, unsigned bit)
{
    u32 value = (IPU_CONTROL & ~(1u << bit)) | (bits << bit);
    /* The EE absolute store forms the register address after the read-modify-write value. */
    register u32 base __asm__("$1");
    __asm__("lui %0,0x1000" : "=r"(base) : "r"(value));
    *(u32 *)(base + 0x2010) = value;
}

void _pictureCodingExtension(Decoder *s)
{
    u32 bits;
    s->fCode[0][0] = _sceMpegNextBit(s, 4);
    s->fCode[0][1] = _sceMpegNextBit(s, 4);
    s->fCode[1][0] = _sceMpegNextBit(s, 4);
    s->fCode[1][1] = _sceMpegNextBit(s, 4);
    bits = _sceMpegNextBit(s, 2);
    *(u32 *)0x10002010 = (IPU_CONTROL & ~(3u << 16)) | (bits << 16);
    s->pictureStructure = _sceMpegNextBit(s, 2);
    if (!s->firstPictureStructure)
        s->firstPictureStructure = s->pictureStructure;
    s->topFieldFirst = _sceMpegNextBit(s, 1);
    s->framePredFrameDct = _sceMpegNextBit(s, 1);
    s->concealmentMotionVectors = _sceMpegNextBit(s, 1);
    __asm__ volatile(".set noat");
    bits = _sceMpegNextBit(s, 1);
    setIpuPictureFlag(bits, 22);
    bits = _sceMpegNextBit(s, 1);
    setIpuPictureFlag(bits, 21);
    bits = _sceMpegNextBit(s, 1);
    setIpuPictureFlag(bits, 20);
    s->repeatFirstField = _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 1); /* chroma_420_type */
    __asm__ volatile(".set at");
    s->progressiveFrame = _sceMpegNextBit(s, 1);
    if (_sceMpegNextBit(s, 1)) {
        /* Consume the optional composite display parameters. */
        _sceMpegNextBit(s, 1);
        _sceMpegNextBit(s, 3);
        _sceMpegNextBit(s, 1);
        _sceMpegNextBit(s, 7);
        _sceMpegNextBit(s, 8);
    }
    __asm__ volatile("" : : : "memory");
}

void _pictureHeader(Decoder *s)
{
    int temporal = _sceMpegNextBit(s, 10);
    int lastTemporal, wrapped;
    s->pictureType = _sceMpegNextBit(s, 3);
    _sceMpegNextBit(s, 16);
    if (s->pictureType == 2 || s->pictureType == 3) {
        s->fullPelForward = _sceMpegNextBit(s, 1);
        s->forwardFCode = _sceMpegNextBit(s, 3);
    }
    if (s->pictureType == 3) {
        s->fullPelBackward = _sceMpegNextBit(s, 1);
        s->backwardFCode = _sceMpegNextBit(s, 3);
    }
    while (_sceMpegNextBit(s, 1))
        mpeg_flushBuf_header(s, 8);
    _extensionAndUserData(s);
    lastTemporal = wrapped = 0;
    if (s->pictureType != 3 && temporal) {
        if (temporal < lastTemporal && !s->newGroup) wrapped = 1;
        s->newGroup = 0;
        lastTemporal = temporal;
    }
    s->pictureIndex = s->groupBase + temporal;
    if (wrapped && lastTemporal >= temporal) s->pictureIndex += 1024;
    s->lastPicture = s->lastPicture < s->pictureIndex ? s->pictureIndex : s->lastPicture;
}

int _sceMpegNextHeader(Decoder *s)
{
    struct { int type; s64 pts, dts; } event;
    for (;;) {
        if (s->endOfStream) return -1;
        flushByteBoundary(s);
        while (_sceMpegPeepBit(s, 24) != 1 && !s->endOfStream)
            mpeg_flushBuf_header(s, 8);
        switch (_sceMpegNextBit(s, 32)) {
        case 0x1b3:
            _sequenceHeader(s);
            break;
        case 0x1b8:
            _groupOfPicturesHeader(s);
            break;
        case 0x100:
            _pictureHeader(s);
            event.type = 5;
            event.dts = event.pts = -1;
            _sceMpegDispatchMpegCallback(s->mpeg, &event);
            s->pts = event.pts;
            s->dts = event.dts;
            return s->pictureType;
        case 0x1b7:
            return 0;
        }
    }
}

#define HALF_MOTION(v) (((v) + ((v) > 0)) >> 1)
#define THREE_HALVES_MOTION(v) ((3 * (v) + ((v) > 0)) >> 1)

void _dualPrimeVector(Decoder *s, int output[2][2], int delta[2], int x, int y)
{
    if (s->pictureStructure == 3) {
        if (s->topFieldFirst) {
            output[0][0] = HALF_MOTION(x) + delta[0];
            output[0][1] = HALF_MOTION(y) + delta[1] - 1;
            output[1][0] = THREE_HALVES_MOTION(x) + delta[0];
            output[1][1] = THREE_HALVES_MOTION(y) + delta[1] + 1;
        } else {
            output[0][0] = THREE_HALVES_MOTION(x) + delta[0];
            output[0][1] = THREE_HALVES_MOTION(y) + delta[1] - 1;
            output[1][0] = HALF_MOTION(x) + delta[0];
            output[1][1] = HALF_MOTION(y) + delta[1] + 1;
        }
    } else {
        output[0][0] = HALF_MOTION(x) + delta[0];
        output[0][1] = HALF_MOTION(y) + delta[1];
        if (s->pictureStructure == 1)
            --output[0][1];
        else
            ++output[0][1];
    }
}

void _motionVectors(Decoder *s, int pmv[2][2][2], int delta[2], int field[2][2],
                    int direction, int count, int format, int horizontal, int vertical, int dualPrime, int mvScale)
{
    if (count == 1) {
        if (format == 0 && !dualPrime)
            field[1][direction] = field[0][direction] = _sceMpegNextBit(s, 1);
        _motionVector(s, pmv[0][direction], delta, horizontal, vertical, dualPrime, mvScale, 0);
        pmv[1][direction][0] = pmv[0][direction][0];
        pmv[1][direction][1] = pmv[0][direction][1];
    } else {
        field[0][direction] = _sceMpegNextBit(s, 1);
        _motionVector(s, pmv[0][direction], delta, horizontal, vertical, dualPrime, mvScale, 0);
        field[1][direction] = _sceMpegNextBit(s, 1);
        _motionVector(s, pmv[1][direction], delta, horizontal, vertical, dualPrime, mvScale, 0);
    }
}
