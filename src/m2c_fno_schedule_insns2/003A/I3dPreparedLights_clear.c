/* matching device: -fno-schedule-insns2 for instruction selection and scheduling */
#include "common.h"

typedef struct { s128 key; u32 a[11]; } State;

/* Sets a new prepared set of lights to zeros before its parts are filled in. */
void I3dPreparedLights_clear(State *self)
{
    /* matching device: clear the quadword directly with the zero register */
    asm("sq $0,%0" : "=m"(self->key));
    self->a[0] = 0;
    self->a[1] = 0;
    self->a[2] = 0;
    self->a[3] = 0;
    self->a[4] = 0;
    self->a[5] = 0;
    self->a[6] = 0;
    self->a[7] = 0;
    self->a[8] = 0;
    self->a[9] = 0;
    self->a[10] = 0;
}
