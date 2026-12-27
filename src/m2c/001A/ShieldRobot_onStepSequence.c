#include "common.h"
#include "game/enemies/ShieldRobot.h"

s32 shieldRobot_sequenceCharLength(char *);
int strncmp(const char *, const char *, unsigned int);
extern char *D_006A6658[];

/* Reads the next symbol of the sequence text, wrapping at its end, and returns 0 for Approach, 1 Escape, 2 Impulse, 3
 * Test, or -1 if none matches. */
s32 ShieldRobot_onStepSequence(ShieldRobot *obj) {
    char *s = obj->unknown_6B4;
    s32 len;
    s32 i;

    if (*s == 0) {
        s = obj->unknown_6B4 = (char *)obj->param + 0x1A0;
    }
    len = shieldRobot_sequenceCharLength(obj->unknown_6B4);
    obj->unknown_6B4 += len;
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
