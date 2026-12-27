#include "common.h"

typedef struct Obj {
    u8 on;
    u8 ready;
    u8 alt;
    u8 swap;
    u8 pad4[0xC];
    u8 a[0x30];
    u8 b[0x30];
} Obj;

extern void transmitters_add(s32, void *, void *);

/* Reports the monkey in or on the object to the radar for this frame; called in the preDraw of the object. */
void InfTransmitter_transmit(Obj *o)
{
    if (!o->ready || !o->on)
        return;
    if (o->swap)
        transmitters_add(2, o->a, o->b);
    else
        transmitters_add(o->alt ? 1 : 2, o->a, o->b);
}
