#include "common.h"

typedef void (*Callback)(void);
typedef struct { Callback callback; s32 value; } Entry;
extern Entry D_00746E40[];
void Sg2Callbacks_empty(void);
s32 DIntr(void);
s32 EIntr(void);
s32 Sg2Callbacks_setAt(s32, s32);

/* Adds a function to the table of functions that run on every sound tick; at most 16 fit. */
s32 Sg2Callbacks_add(Callback cb)
{
    s32 ret = -1;
    s32 state = DIntr();
    s32 i;

    for (i = 0; i < 16; i++) {
        Entry *entry = &D_00746E40[i];
        if (entry->callback == Sg2Callbacks_empty) {
            Sg2Callbacks_setAt(i, (s32)cb);
            ret = 0;
            break;
        }
    }
    if (state)
        EIntr();
    return ret;
}
