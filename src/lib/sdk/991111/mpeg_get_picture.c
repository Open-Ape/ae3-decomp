#include "common.h"
typedef struct {
    int flushed;
    u8 reserved004[0xa4];
    int limit[3], count[3];
    u8 reserved0C0[0x28];
    int firstField;
    void *output;
    u8 reserved0F0[0x94];
    int pictureStructure;
    u8 reserved188[0x6ac];
    int pictureReady;
    u8 reserved838[0x20];
    int mpeg2;
    u8 reserved85C[0x1c];
    int endOfStream;
} Decoder;
typedef struct { u8 reserved[0x40]; Decoder *state; } Mpeg;
int _decodeOrSkip(Mpeg *, int, int);
int _sceMpegNextHeader(Decoder *);
int _sceMpegFlush(Mpeg *);
void _sceMpegError1(Decoder *, const char *, u32);
void logMessage(const char *) __asm__("func_004387C8");
extern const char misalignedImage[] __asm__("D_00728370");
extern const char abortedStream[] __asm__("D_007283B0");
extern const char abortedPicture[] __asm__("D_007283F0");

int _getpic(Mpeg *mpeg)
{
    Decoder *s = mpeg->state;
    int result = 0;
    int type = 1;
    s->flushed = 0;
    if ((u32)s->output & 63) {
        _sceMpegError1(s, misalignedImage, (u32)s->output);
        return -1;
    }
    if (s->endOfStream) {
        logMessage(abortedStream);
        return -1;
    }
    s->pictureReady = 0;
    for (;;) {
        if (result != -1) {
            do {
                type = _sceMpegNextHeader(s);
                if (type < 0) return -1;
            } while (type && s->pictureStructure != s->firstField && s->mpeg2);
        }
        switch (type) {
        case 0:
            _sceMpegFlush(mpeg);
            s->flushed = 1;
            break;
        case 1:
            s->count[0] = s->count[1] = s->count[2] = 0;
            result = _decodeOrSkip(mpeg, s->count[0], s->limit[0]);
            s->count[0]++;
            break;
        case 2:
            result = _decodeOrSkip(mpeg, s->count[1], s->limit[1]);
            s->count[1]++;
            break;
        case 3:
        case 4:
            result = _decodeOrSkip(mpeg, s->count[2], s->limit[2]);
            s->count[2]++;
            break;
        }
        if (s->endOfStream) {
            logMessage(abortedPicture);
            return -1;
        }
    if (s->pictureReady || s->flushed) break;
    }
    return 1;
}
