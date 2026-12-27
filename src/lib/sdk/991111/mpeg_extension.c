#include "common.h"

typedef struct { u8 reserved[0x878]; int endOfStream; } Decoder;
typedef void (*ExtensionHandler)(Decoder *);
typedef struct { ExtensionHandler entries[11]; } ExtensionTable;
extern const ExtensionTable extensionHandlers __asm__("Mpeg_ExtensionHandlers");

void flushByteBoundary(Decoder *);
u32 _sceMpegPeepBit(Decoder *, int);
u32 _sceMpegNextBit(Decoder *, int);
void mpeg_flushBuf_header(Decoder *, int);
void flushBuf32(Decoder *);

static inline void findStartCode(Decoder *s)
{
    flushByteBoundary(s);
    while (_sceMpegPeepBit(s, 24) != 1 && !s->endOfStream)
        mpeg_flushBuf_header(s, 8);
}

void _extensionAndUserData(Decoder *s)
{
    ExtensionTable handlers = extensionHandlers;
    u32 code;
    findStartCode(s);
    while ((code = _sceMpegPeepBit(s, 32)) == 0x1b5 || code == 0x1b2) {
        if (code == 0x1b5) {
            u32 id;
            flushBuf32(s);
            id = _sceMpegNextBit(s, 4);
            id = id <= 10 ? id : 0;
            handlers.entries[id](s);
            findStartCode(s);
        } else {
            flushBuf32(s);
            findStartCode(s);
        }
    }
}
