#include "common.h"
#include "game/enemies/PowerLoader.h"

s32 powerLoader_sequenceCharLength(char *);
int strncmp(const char *, const char *, unsigned int);
extern char *D_006A6658[];

/* Reads the next symbol, wrapping at the end: 0 to 3 for the Japanese characters for move, evade, attack and search,
 * otherwise minus one. */
s32 PowerLoader_onStepSequence(PowerLoader *obj) {
    char *s = obj->unknown_6DC;
    s32 len;
    s32 i;

    if (*s == 0) {
        s = obj->unknown_6DC = (char *)obj->param + 0x1A0;
    }
    len = powerLoader_sequenceCharLength(obj->unknown_6DC);
    obj->unknown_6DC += len;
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
