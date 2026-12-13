#include "common.h"

typedef struct Decoder Decoder;
void _sceMpegError(Decoder *s, const char *message);
extern const char sequenceScalable[] __asm__("D_007287D0");
extern const char unknownExtension[] __asm__("D_00728800");
extern const char pictureSpatial[] __asm__("D_00728818");
extern const char pictureTemporal[] __asm__("D_00728850");

void func_00411D10(Decoder *s)
{
    _sceMpegError(s, sequenceScalable);
}

void func_00411D20(Decoder *s)
{
    _sceMpegError(s, unknownExtension);
}

void func_00411F18(Decoder *s)
{
    _sceMpegError(s, pictureSpatial);
}

void func_00411F28(Decoder *s)
{
    _sceMpegError(s, pictureTemporal);
}


void func_00412140(Decoder *s, int bits);
void func_004122A0(Decoder *s)
{
    func_00412140(s, 32);
}
