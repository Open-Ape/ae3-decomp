#include "common.h"
typedef struct { u8 *data; int width, height, cols, rows; u8 reserved[0x54]; } Image;
typedef struct { u32 start, size, next; } Arena;
typedef struct {
    u8 reserved0[0x10c];
    u8 *buffer[3];
    Arena arena;
    u8 reserved124[16];
    int width, height, cols, rows, bitRate, vbvSize, progressive, chroma, matrix;
    u8 reserved158[0x2c];
    int structure, topFirst, framePred;
    u8 reserved190[8];
    int progressiveFrame;
    u8 reserved19c[0x5c];
    Image frame[3], top[3], bottom[3];
    u8 reserved5A0[0x2b8];
    int mpeg2;
    u8 reserved85C[0x20];
    int mode;
} Decoder;
typedef struct { int width, height; u8 reserved[0x38]; Decoder *state; } Mpeg;
void resetArena(Arena *) __asm__("func_004092E8");
void *allocateAligned(Decoder *, Arena *, u32, u32) __asm__("func_004092F8");

static inline void sizeImage(Image *p, int width, int height)
{
    p->width = width;
    p->height = height;
    p->cols = width >> 4;
    p->rows = height >> 4;
}

static inline void pointImages(Decoder *s, Mpeg *m, u8 *a, u8 *b, u8 *c)
{
    int offset = (m->width * m->height / 512) * 384;
    s->frame[0].data = a;
    s->frame[1].data = b;
    s->frame[2].data = c;
    s->top[0].data = a;
    s->top[1].data = b;
    s->top[2].data = c;
    s->bottom[0].data = a + offset;
    s->bottom[1].data = b + offset;
    s->bottom[2].data = c + offset;
}

#define UNCACHED(p) ((u8 *)(((u32)(p) & 0xfffffff) | 0x20000000u))

void _initSeq(Mpeg *m)
{
    Decoder *s = m->state;
    int w, h;
    u32 bytes;
    if (!s->mpeg2) {
        s->structure = 3;
        s->progressive = 1;
        s->chroma = 1;
        s->progressiveFrame = 1;
        s->framePred = 1;
        s->matrix = 5;
    }
    s->cols = (s->width + 15) >> 4;
    s->rows = s->mpeg2 && !s->progressive ? ((s->height + 31) >> 5) << 1 : (s->height + 15) >> 4;
    h = s->rows << 4;
    w = s->cols << 4;
    if (w == m->width && h == m->height) return;
    m->width = w;
    m->height = h;
    bytes = (384u * w * h) >> 8;
    resetArena(&s->arena);
    s->buffer[0] = allocateAligned(s, &s->arena, bytes, 64);
    s->buffer[1] = allocateAligned(s, &s->arena, bytes, 64);
    s->buffer[2] = allocateAligned(s, &s->arena, bytes, 64);
    if (!s->mode)
        pointImages(s, m, UNCACHED(s->buffer[0]), UNCACHED(s->buffer[1]), UNCACHED(s->buffer[2]));
    else if (s->mode == 1)
        pointImages(s, m, s->buffer[0], s->buffer[1], s->buffer[2]);
    sizeImage(&s->frame[0], w, h);
    sizeImage(&s->frame[1], w, h);
    sizeImage(&s->frame[2], w, h);
    sizeImage(&s->top[0], w, h / 2);
    sizeImage(&s->top[1], w, h / 2);
    sizeImage(&s->top[2], w, h / 2);
    sizeImage(&s->bottom[0], w, h / 2);
    sizeImage(&s->bottom[1], w, h / 2);
    sizeImage(&s->bottom[2], w, h / 2);
}
