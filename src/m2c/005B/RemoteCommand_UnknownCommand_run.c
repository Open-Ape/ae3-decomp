#include "common.h"

extern u8 D_0072BFB4, D_00713928[];
void RemoteCommand_printf(void *, void *, void *);

/* Answers that the received line is no known command. */
void RemoteCommand_UnknownCommand_run(void *p, u8 **src)
{
    u8 *q = *src;
    q[((int *)q)[-3]] = D_0072BFB4;
    RemoteCommand_printf(p, D_00713928, *src);
}
