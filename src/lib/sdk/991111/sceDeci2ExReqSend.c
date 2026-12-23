#include "common.h"
int Deci2Call(int op, void *arg);



int sceDeci2ExReqSend(int s, char dest)
{
    int buf[2];
    buf[0] = s;
    buf[1] = dest;
    return Deci2Call(-7, buf);
}
