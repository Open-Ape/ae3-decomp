#include "common.h"

int Deci2Call(int operation, void *args);

int sceDeci2GrpOpen(int channel, int first, int second)
{
    int args[5];
    args[0] = channel & 0xff;
    args[1] = first;
    args[2] = second;
    return Deci2Call(0x20, args);
}
