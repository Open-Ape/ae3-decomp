#include "common.h"

typedef struct {
    u8 reserved0[0x5a0];
    struct {
        void *work, *samples;
        u8 reserved[0x138];
    } blocks[2];
    int active;
    u8 reserved824[12];
    void *scratch;
    u8 reserved834[0x48];
    int mode;
    u8 samples[2][0x300];
    u8 scratchData[1];
} Decoder;

void _sceMpegError(Decoder *, const char *);
extern const char unsupportedMode[] __asm__("D_007282E0");

#define UNCACHED_ACCELERATED(p) ((void *)(((u32)(p) & 0x0fffffff) | 0x30000000))

void _clearOnce(Decoder *s)
{
    volatile u32 *control = (volatile u32 *)0x10002010;

    *control = (*control & ~0x800000u) | 0x800000;
    if (s->mode == 0) {
        void *scratchpadBase = (void *)0x70000000;

        s->scratch = (void *)0x70003600;
        s->blocks[0].work = scratchpadBase;
        s->blocks[0].samples = (void *)0x70001800;
        s->blocks[1].work = (void *)0x70001b00;
        s->blocks[1].samples = (void *)0x70003300;
        s->active = 0;
    } else if (s->mode == 1) {
        s->scratch = s->scratchData;
        s->blocks[0].samples = UNCACHED_ACCELERATED(s->samples[0]);
        s->blocks[1].samples = UNCACHED_ACCELERATED(s->samples[1]);
        s->blocks[0].work = 0;
        s->blocks[1].work = 0;
        s->active = 0;
    } else {
        _sceMpegError(s, unsupportedMode);
    }
}
