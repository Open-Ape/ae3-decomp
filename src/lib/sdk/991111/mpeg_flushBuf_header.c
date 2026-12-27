#include "common.h"

/* libmpeg: hands the decoder and the number of bits on to _sceMpegFlushBuf (mpeg_decoder.c), which drops
 * them from the bit stream. Same body as mpeg_flushBuf_picture. Built with EE GCC 2.9-991111 -O2 -G0 like the rest of the
 * library; that compiler emits the sibling call as a frameless "j", which 3.2 and 2.96 do not. */
typedef struct Decoder Decoder;
extern void _sceMpegFlushBuf(Decoder *s, int count);



void mpeg_flushBuf_header(Decoder *s, int count) {
    _sceMpegFlushBuf(s, count);
}
