#include "common.h"

typedef struct Decoder Decoder;
void _sceMpegWaitIpuIdle(Decoder *);

static inline int ipuBusyWithoutError(void)
{
    u32 control = *(volatile u32 *)0x10002010;
    return (control & 0x80004000) == 0x80000000;
}

void _waitIpuIdle_0040FFD8(Decoder *s)
{
    if (ipuBusyWithoutError())
        _sceMpegWaitIpuIdle(s);
}

void _waitIpuIdle_00412108(Decoder *s)
{
    if (ipuBusyWithoutError())
        _sceMpegWaitIpuIdle(s);
}
