#include "common.h"
typedef struct {
    int padding[18];
    s8 *cues;
} CueTable;

int func_001155DC(CueTable *track, int frame)
{
    return track->cues[frame];
}
