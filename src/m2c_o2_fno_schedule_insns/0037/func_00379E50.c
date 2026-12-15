/* matching device: -O2 -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

typedef s128 Q;
void func_0037A1CC();

void func_00379E50(Q *self, const Q *src)
{
    self[0] = src[0];
    Q y = src[1];
    Q z = src[2];
    self[1] = y;
    self[2] = z;
    /* matching device: separate the copy and the tail call */
    asm volatile("");
    func_0037A1CC(self);
}
