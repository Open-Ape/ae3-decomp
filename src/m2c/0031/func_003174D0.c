#include "common.h"

/* On the (1, 0xFFFF) event, sets the two state slots: the first to mode 2, the second to mode 1, both enabled. */
typedef struct {
    s32 mode;
    u8 enabled;
    u8 busy;
} Slot;

extern Slot D_00696CA0;
extern Slot D_00696CD0;

void func_003174D0(s32 kind, s32 id)
{
    if (((id ^ 0xFFFF) | (kind ^ 1)) == 0) {
        D_00696CA0.mode = 2;
        D_00696CA0.enabled = 1;
        D_00696CA0.busy = 0;
        s32 on = 1;
        Slot *b = &D_00696CD0;
        D_00696CD0.mode = on;
        b->enabled = on;
        b->busy = 0;
    }
}
