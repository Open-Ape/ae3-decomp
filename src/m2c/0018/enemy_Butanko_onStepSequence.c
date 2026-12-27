#include "common.h"
#include "game/enemies/enemy_Butanko.h"

s32 butanko_sequenceCharLength(char *);
int strncmp(const char *, const char *, unsigned int);
extern char *D_006A6658[];

/* Reads the next letter of the sequence text, wrapping at its end, and returns 0 for approach, 1 escape, 2 impulse, 3
 * test or -1. */
s32 enemy_Butanko_onStepSequence(enemy_Butanko *obj) {
    char *s = obj->unknown_7A4;
    s32 len;
    s32 i;

    if (*s == 0) {
        s = obj->unknown_7A4 = (char *)obj->param + 0x1A0;
    }
    len = butanko_sequenceCharLength(obj->unknown_7A4);
    obj->unknown_7A4 += len;
    for (i = 0; i < 5; i++) {
        if (strncmp(s, D_006A6658[i], len) == 0) {
            switch (i) {
            case 0: return 0;
            case 1: return 1;
            case 2: return 2;
            case 3: return 3;
            }
        }
    }
    return -1;
}
