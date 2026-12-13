#include "common.h"

typedef int (*Handler)(void *, void *, void *);
typedef struct { Handler handler; void *argument, *gp; } Callback;
typedef struct {
    int flushed, delayed, hasReference;
    Callback callbacks[7];
    u8 reserved60[0x60];
    int frameOffset;
    u8 reservedC4[0x24];
    int firstField;
    u8 reservedEC[0x3c];
    int frameNumber, invalidCode, fieldPending;
    u8 reserved134[0x50];
    int pictureStructure;
    u8 reserved188[0x6f0];
    int endOfStream;
} Decoder;
typedef struct { u8 reserved[8]; int frameNumber; u8 reservedC[0x34]; Decoder *state; } Mpeg;

int _updateRefImage(Decoder *, int);
int _decPicture(Decoder *);
void _sceMpegOutputFrame(Decoder *, int, int);
int _sceMpegNextHeader(Decoder *);
int _sceMpegFlush(Mpeg *);

static inline void *setGp(void *gp)
{
    void *old;
    __asm__ volatile("move %0,$gp\n\tmove $gp,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

static inline int noData(Mpeg *mpeg)
{
    struct { int type; u8 payload[20]; } event;
    Decoder *s;
    Handler handler;
    event.type = 1;
    if (mpeg && (s = mpeg->state) && (handler = s->callbacks[event.type].handler)) {
        void *saved = setGp(s->callbacks[event.type].gp);
        handler(mpeg, &event, s->callbacks[event.type].argument);
        setGp(saved);
    }
    return 1;
}

int _decodeOrSkipFrame(Mpeg *mpeg, int index, int limit)
{
    Decoder *s = mpeg->state;
    int skipped = 0;
    int result;
    if (limit == -1 || index < limit) {
        if (!s->hasReference) {
            mpeg->frameNumber = 0;
            s->hasReference = 1;
        }
        {
            int ready = _updateRefImage(s, 0);
            int decoded = 0;
            if (ready)
                decoded = _decPicture(s) != 0;
            result = decoded;
        }
    } else {
        result = _updateRefImage(s, 0);
        skipped = noData(mpeg);
    }
    if (s->endOfStream) return 0;
    _sceMpegOutputFrame(s, s->frameNumber, s->delayed);
    if (s->pictureStructure != 3 && !skipped)
        s->fieldPending = !s->fieldPending;
    mpeg->frameNumber = s->frameNumber - s->frameOffset;
    if (!s->fieldPending) {
        s->frameNumber++;
        s->delayed++;
    }
    return result;
}

int _decodeOrSkipField(Mpeg *mpeg, int index, int limit)
{
    Decoder *s = mpeg->state;
    int decode = 0, result, expected;
    s->fieldPending = 0;
    if (limit == -1 || index < limit)
        decode = 1;
    if (!s->hasReference) {
        mpeg->frameNumber = 0;
        s->hasReference = 1;
    }
    if (_updateRefImage(s, 0) && decode)
        _decPicture(s);
    if (s->endOfStream)
        return 0;
    s->fieldPending = 1;
    if (!_sceMpegNextHeader(s)) {
        _sceMpegFlush(mpeg);
        s->flushed = 1;
        return 0;
    }
    expected = 2;
    if (s->firstField != 1) expected = 1;
    if (s->pictureStructure != expected)
        return -1;
    {
        int updated = 0;
        if (_updateRefImage(s, 1))
            updated = 1;
        result = 0;
        if (updated && decode && _decPicture(s))
            result = 1;
    }
    if (s->endOfStream) return 0;
    _sceMpegOutputFrame(s, s->frameNumber, s->delayed);
    s->fieldPending = 0;
    mpeg->frameNumber = s->frameNumber - s->frameOffset;
    s->frameNumber++;
    s->delayed++;
    if (!decode) noData(mpeg);
    return result;
}
