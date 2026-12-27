#include "common.h"

typedef struct {
    u32 addr;
    u32 value;
} PatchEntry;

extern PatchEntry D_006A2658[];
extern u8 D_006A1EB0[];

s32 PatchIsNeeded(void);
void setup_execPS2(u32, u32);
void Copy_execPS2(u32, void *, u32);
void FlushCache(s32);
u32 GetEntryAddress_execPS2(u32);

void InitExecPS2(void)
{
    u32 i;

    if (PatchIsNeeded()) {
        setup_execPS2(D_006A2658[0].addr, D_006A2658[0].value);
        Copy_execPS2(0x80074000, D_006A1EB0, 0x7A8);
        FlushCache(0);
        FlushCache(2);
        setup_execPS2(D_006A2658[1].addr, D_006A2658[1].value);
        for (i = 2; i < 3; i++) {
            setup_execPS2(D_006A2658[i].addr, GetEntryAddress_execPS2(D_006A2658[i].addr));
        }
    }
}
