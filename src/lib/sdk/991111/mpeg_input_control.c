#include "common.h"

typedef struct {
    u8 reserved[0x8c];
    int interpolatePts;
    s64 period;
} Decoder;

typedef struct {
    u8 reserved[0x40];
    Decoder *decoder;
} Mpeg;

void _sendDataToIPU(Decoder *decoder, const void *data, int bytes);

int func_00408D30(Mpeg *mpeg, const void *data, int length)
{
    _sendDataToIPU(mpeg->decoder, data, ((length + 4 + 15) / 16) * 16);
    return 1;
}

int func_00409148(Mpeg *mpeg, s64 period)
{
    Decoder *decoder = mpeg->decoder;
    decoder->interpolatePts = 1;
    decoder->period = period;
    return 1;
}
