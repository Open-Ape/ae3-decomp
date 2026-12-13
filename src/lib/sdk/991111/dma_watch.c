#include "common.h"

typedef struct {
    u32 control, reserved[3];
    volatile u32 memoryAddress;
} DmaChannel;
int WatchDma(DmaChannel *channel, u32 address, int timeout);

int func_004132B8(DmaChannel *channel, u32 address, int poll, int timeout)
{
    if (poll == 1)
        return channel->memoryAddress < address;
    WatchDma(channel, address, timeout);
    return 0;
}
