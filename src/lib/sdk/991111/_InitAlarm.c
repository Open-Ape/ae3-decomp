#include "common.h"

typedef struct Node {
    struct Node *next;
    s32 pad[3];
} Node;

extern Node D_00770E80[64];
extern Node *D_00771280;

s32 _InitAlarm(void) {
    s32 i;

    D_00771280 = D_00770E80;
    for (i = 63; i >= 0; i--) {
        D_00770E80[i].next = &D_00770E80[i + 1];
    }
    D_00770E80[63].next = 0;
    return 0;
}
