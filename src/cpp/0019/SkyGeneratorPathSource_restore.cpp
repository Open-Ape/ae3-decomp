#include "common.h"
#include "game/enemies/SkyGeneratorPathSource.h"
struct Name { u128 a, b; };
/* Restores both indices and rotations after a trial step and consumes the snapshot, returning zero if none exists. */
extern "C" int SkyGeneratorPathSource_restore(SkyGeneratorPathSource *p) {
    if (!p->valid) return 0;
    *(Name *)((u8 *)p->owner + 0x9A0) = *(Name *)&p->saved;
    p->index = p->savedA;
    p->next = p->savedB;
    p->valid = false;
    return 1;
}
