#ifndef GAME_SYSTEM_ZLIB_STREAM_H
#define GAME_SYSTEM_ZLIB_STREAM_H

#include "common.h"

/*
 * The part of zlib.h 1.2.1 that the game uses. The library itself is in src/lib/zlib-1.2.1. A long has 64 bits here.
 */
typedef void *(*alloc_func)(void *opaque, unsigned int items, unsigned int size);
typedef void (*free_func)(void *opaque, void *address);

struct z_stream {
    unsigned char *next_in;     /* 0x00 */
    unsigned int avail_in;      /* 0x04 */
    unsigned long total_in;     /* 0x08 */
    unsigned char *next_out;    /* 0x10 */
    unsigned int avail_out;     /* 0x14 */
    unsigned long total_out;    /* 0x18 */
    char *msg;                  /* 0x20 */
    void *state;                /* 0x24 */
    alloc_func zalloc;          /* 0x28 */
    free_func zfree;            /* 0x2C */
    void *opaque;               /* 0x30 */
    int data_type;              /* 0x34 */
    unsigned long adler;        /* 0x38 */
    unsigned long reserved;     /* 0x40 */
};

#define ZLIB_VERSION "1.2.1"

#define Z_SYNC_FLUSH 2
#define Z_FINISH 4
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_DEFLATED 8
#define Z_DEFAULT_STRATEGY 0
#define MAX_WBITS 15            /* negative: a stream without the header of zlib */

extern "C" {
int inflateInit2_(z_stream *stream, int windowBits, const char *version, int size);
int inflate(z_stream *stream, int flush);
int inflateEnd(z_stream *stream);
int deflateInit2_(z_stream *stream, int level, int method, int windowBits, int memLevel, int strategy, const char *version,
                  int size);
int deflate(z_stream *stream, int flush);
int deflateEnd(z_stream *stream);
}

#endif
