#include "common.h"
int Deci2Call(int op, void *arg);
int sceDeci2ExRecv(int s, void *buf, unsigned short len)
{
    int param[3];
    param[0] = s;
    param[1] = (int)buf;
    param[2] = len;
    return Deci2Call(-5, param);
}
