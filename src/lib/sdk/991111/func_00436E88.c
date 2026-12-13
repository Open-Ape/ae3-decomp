#include "common.h"

int func_00435F10(int operation, void *args);

int func_00436E88(int channel, int first, int second)
{
    int args[5];
    args[0] = channel & 0xff;
    args[1] = first;
    args[2] = second;
    return func_00435F10(0x20, args);
}
