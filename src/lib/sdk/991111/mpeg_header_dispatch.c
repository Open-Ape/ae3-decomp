#include "common.h"

typedef struct Decoder Decoder;
void _sceMpegError(Decoder *s, const char *message);
extern const char sequenceScalable[] __asm__("D_007287D0");
extern const char unknownExtension[] __asm__("D_00728800");
extern const char pictureSpatial[] __asm__("D_00728818");
extern const char pictureTemporal[] __asm__("D_00728850");

void _sequenceScalableExtension(Decoder *s)
{
    _sceMpegError(s, sequenceScalable);
}

void _unknown_extension(Decoder *s)
{
    _sceMpegError(s, unknownExtension);
}

void _pictureSpatialScalableExtension(Decoder *s)
{
    _sceMpegError(s, pictureSpatial);
}

void _pictureTemporalScalableExtension(Decoder *s)
{
    _sceMpegError(s, pictureTemporal);
}


void _flushBuf_00412140(Decoder *s, int bits);
void flushBuf32(Decoder *s)
{
    _flushBuf_00412140(s, 32);
}
