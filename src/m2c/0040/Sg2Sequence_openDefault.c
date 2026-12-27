#include "common.h"

void Sg2Sequence_open(s32, s32, s32);

/* Opens a MIDI file with the usual choice of voices, probably those of both SPU cores; nothing calls this. */
void Sg2Sequence_openDefault(s32 a0, s32 a1) {
    Sg2Sequence_open(a0, a1, 2);
}
