#include "common.h"
#include "game/enemies/enemy_Thief.h"

s32 thief_sequenceCharLength(char *);
int strncmp(const char *, const char *, unsigned int);
extern char *D_006A6658[];

/* Reads the next character of the repeating sequence text and returns its state: 0 approach, 1 escape, 2 impulse, 3
 * test, or -1 if the character is unknown. */
s32 enemy_Thief_onStepSequence(enemy_Thief *obj) {
    char *s = obj->unknown_734;
    s32 len;
    s32 i;

    if (*s == 0) {
        s = obj->unknown_734 = (char *)obj->param + 0x1A0;
    }
    len = thief_sequenceCharLength(obj->unknown_734);
    obj->unknown_734 += len;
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
