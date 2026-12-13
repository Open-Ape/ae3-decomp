#include "common.h"

typedef struct {
    void *destination;
    int offset, rows, extraRows, stride;
    const void *left, *right;
} MotionParams;
typedef void (*MotionCompensate)(MotionParams *);
typedef struct {
    void *work, *samples;
    u8 reserved8[0x20];
    MotionCompensate luma[4], chroma[4];
    MotionParams lumaParams[4], chromaParams[4];
    void *output;
    int count, intra, reserved134, motion, skipped;
} Macroblock;
typedef struct {
    u8 reserved[0x5a0];
    Macroblock block[2];
    u8 reserved820[0x10];
    void *scratch;
} Decoder;
void _sceMpegError(Decoder *, const char *);
extern const char invalidSkippedIntra[] __asm__("D_007285E8");
void copyPixels(void *, void *) __asm__("func_004101C8");
void _copyAddRefImage(void *, void *, void *);

void _doMC(Decoder *s, int index)
{
    int i;
    if (s->block[index].motion) {
        for (i = 0; i < s->block[index].count; i++) {
            s->block[index].luma[i](&s->block[index].lumaParams[i]);
            s->block[index].chroma[i](&s->block[index].chromaParams[i]);
        }
    }
    if (s->block[index].intra && s->block[index].skipped)
        _sceMpegError(s, invalidSkippedIntra);
    if (s->block[index].intra)
        copyPixels(s->block[index].output, s->block[index].samples);
    else if (s->block[index].skipped)
        copyPixels(s->block[index].output, s->scratch);
    else
        _copyAddRefImage(s->block[index].output, s->scratch, s->block[index].samples);
}
