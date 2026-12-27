#include "common.h"

void SHandle_trace(void *, void *);
void *SHandle_h2p(void *);
void CTask_kill(void *);

extern u8 D_007140C0[];

/* Ends a task of the sound system by its handle; probably meant for the sound memory made just before it. Nothing
 * calls it. */
void Sound_killTask(void *unused, void *x)
{
    SHandle_trace(x, D_007140C0);
    CTask_kill(SHandle_h2p(x));
}
