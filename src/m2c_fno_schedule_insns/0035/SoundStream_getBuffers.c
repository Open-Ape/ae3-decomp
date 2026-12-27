/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

extern int D_00742C48[];

/* Tells the demos with their own sound which buffers they may share with the sound streams. */
void SoundStream_getBuffers(int *a, int *b, int *c, int *d)
{
    int *p = D_00742C48;
    register int x asm("$13") = p[1];
    register int y asm("$14") = p[2];
    /* matching device: keep both source words ahead of the output stores */
    asm("" : "+r"(x), "+r"(y));
    *a = x;
    *b = y;
    int z = p[4];
    int w = p[3];
    *c = z;
    *d = w;
}
