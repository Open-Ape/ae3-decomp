#include "common.h"

typedef struct Decoder Decoder;
void _sceMpegWaitIpuIdle(Decoder *);

static inline int ipuBusyWithoutError(void)
{
    u32 control = *(volatile u32 *)0x10002010;
    return (control & 0x80004000) == 0x80000000;
}

void mpeg_waitIpuIdle_picture(Decoder *s)
{
    if (ipuBusyWithoutError())
        _sceMpegWaitIpuIdle(s);
}

void mpeg_waitIpuIdle_header(Decoder *s)
{
    if (ipuBusyWithoutError())
        _sceMpegWaitIpuIdle(s);
}
