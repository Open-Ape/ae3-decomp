#include "common.h"

s32 srb_sequenceCharLength(char *);
int strncmp(const char *, const char *, unsigned int);
extern char *D_006A6658[];

typedef struct {
    u8 pad0[0x34];
    char *unk34;
    u8 pad38[0x7A4 - 0x38];
    char *unk7A4;
} Obj;

/* Reads the next character of the action sequence, wrapping at the end, and returns its code from zero through three
 * or minus one if unrecognized. */
s32 enemy_MonkeyRobot_stepSequence(Obj *obj) {
    char *s = obj->unk7A4;
    s32 len;
    s32 i;

    if (*s == 0) {
        s = obj->unk7A4 = obj->unk34 + 0x1A0;
    }
    len = srb_sequenceCharLength(obj->unk7A4);
    obj->unk7A4 += len;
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
