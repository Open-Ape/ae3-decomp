#include "common.h"

/* Sg2 track reader: reads a MIDI-style variable-length quantity. */
typedef struct {
    u8 pad[0x30];
    u8 *ptr;
} Sg2Trk;

s32 sh_isValid(s32);
Sg2Trk *sh_getPointer(s32);

/* Reads a number of variable length from the sequence data, mostly the ticks to wait until the next event. */
s64 Sg2Sep_readVariableLength(s32 arg0) {
    Sg2Trk *t;
    s64 v;
    s64 c;

    if (sh_isValid(arg0) != 0) {
        t = sh_getPointer(arg0);
        v = 0;
        for (;;) {
            c = *t->ptr;
            t->ptr++;
            v = (v << 7) + (c & 0x7F);
            if (!(c & ~0x7F)) {
                return v;
            }
        }
    }
    return 0;
}
