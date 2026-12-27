#include "common.h"

void TrackList_preDraw(s32, s32, s32);

typedef struct {
    s32 f0, f4, f8;
} Inner;

/* Runs the drawing step of all named values of an object, which only exists for debugging. */
void ValueInterfaceMap_preDraw(Inner **self)
{
    Inner *in = *self;
    TrackList_preDraw(in->f4, in->f8, 0);
}

