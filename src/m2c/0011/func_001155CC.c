#include "common.h"
typedef struct {
    int padding[18];
    s8 *cues;
} CueTable;

void func_001155CC(CueTable *track, int frame, int cue)
{
    track->cues[frame] = cue;
}
