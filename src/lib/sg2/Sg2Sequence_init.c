#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad[0x7C];
} Sg2Slot;

extern Sg2Slot D_0074E440[8];
s32 D_0072C68C;
s32 D_0072C690;
s32 D_0072C69C;

void *memset(void *, s32, u32);
s32 Sg2Callbacks_setAt(s32, void *);
void Sg2Sequence_update(void);

s32 Sg2Sequence_init(void) {
    Sg2Slot *p = D_0074E440;
    s32 i = 7;
    do {
        i--;
        memset(p, -1, 0x80);
        p->unk0 = 0;
        p++;
    } while (i >= 0);
    D_0072C69C = 0;
    D_0072C68C = 1;
    D_0072C690 = 0;
    Sg2Callbacks_setAt(0, Sg2Sequence_update);
    return 0;
}
