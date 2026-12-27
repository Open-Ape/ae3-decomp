#include "common.h"
#include "game/enemies/GroundBehavior.h"

s32 GroundBehavior_sequenceCharLength(s32, u8 *);
s32 strncmp(const char *, const char *, u32);
extern const char *D_006A6658[];

/* Reads the next character of the behavior sequence, wrapping at the end, and returns its index from zero through four
 * or -1 if unrecognized. */
s32 GroundBehavior_onStepSequence(struct GroundBehavior *self)
{
    char *p = (char *)self->last;
    s32 i, n;
    if (!*p)
        p = *(char **)&self->last = (char *)self->first;
    n = GroundBehavior_sequenceCharLength((s32)self, (u8 *)(char *)self->last);
    *(char **)&self->last += n;
    for (i = 0; i < 5; ++i) {
        if (strncmp(p, D_006A6658[i], n) == 0) {
            switch (i) {
            case 0: return 0;
            case 1: return 1;
            case 2: return 2;
            case 3: return 3;
            case 4: return 4;
            }
        }
    }
    return -1;
}
