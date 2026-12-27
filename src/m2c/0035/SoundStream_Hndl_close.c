#include "common.h"

/* Gives the stream free again, at once if it has ended, otherwise as soon as its update can stop it. */
int SoundStream_Hndl_close(int *p)
{
    if (*p == 13 || *p == 1)
        *p = 0;
    else
        ((u8 *)p)[888] = 1;
    return 1;
}
