#include "common.h"

void TrackList_update(s32, s32, s32);

typedef struct {
    s32 f0, f4, f8;
} Inner;

/* Moves all named values of an object on by one frame. */
void ValueInterfaceMap_update(Inner **self)
{
    Inner *in = *self;
    TrackList_update(in->f4, in->f8, 0);
}

