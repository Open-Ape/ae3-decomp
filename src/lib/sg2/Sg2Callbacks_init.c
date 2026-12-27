#include "common.h"

typedef struct {
    void (*func)(void);
    s32 arg;
} Sg2Handler;

extern u8 D_00727460[];
extern Sg2Handler D_00746E40[16];
void Sg2Callbacks_empty(void);
void scePrintf(void *);
s32 sg2_setTickCount(s32);

s32 Sg2Callbacks_init(void) {
    s32 i;
    scePrintf(D_00727460);
    for (i = 0; i < 16; i++) {
        D_00746E40[i].func = Sg2Callbacks_empty;
        D_00746E40[i].arg = 0;
    }
    sg2_setTickCount(0);
    return 0;
}
