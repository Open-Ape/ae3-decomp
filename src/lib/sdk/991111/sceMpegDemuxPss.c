#include "common.h"

s32 sceMpegDemuxPssRing(void *mpeg, void *stream, s32 length, s32 offset, s32 limit);

s32 sceMpegDemuxPss(void *mpeg, void *stream, s32 length)
{
    return sceMpegDemuxPssRing(mpeg, stream, length, 0, -1);
}
