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
s32 func_003F6250(s32, void *);
void func_00401950(void);

s32 func_00401C28(void) {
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
    func_003F6250(0, func_00401950);
    return 0;
}
