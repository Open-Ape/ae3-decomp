#include "common.h"

typedef struct {
    u32 addr;
    u32 value;
} PatchEntry;

extern PatchEntry D_006A2658[];
extern u8 D_006A1EB0[];

s32 PatchIsNeeded(void);
void setup_0043FEB0(u32, u32);
void Copy_0043FEC0(u32, void *, u32);
void FlushCache(s32);
u32 GetEntryAddress_0043FF08(u32);

void InitExecPS2(void)
{
    u32 i;

    if (PatchIsNeeded()) {
        setup_0043FEB0(D_006A2658[0].addr, D_006A2658[0].value);
        Copy_0043FEC0(0x80074000, D_006A1EB0, 0x7A8);
        FlushCache(0);
        FlushCache(2);
        setup_0043FEB0(D_006A2658[1].addr, D_006A2658[1].value);
        for (i = 2; i < 3; i++) {
            setup_0043FEB0(D_006A2658[i].addr, GetEntryAddress_0043FF08(D_006A2658[i].addr));
        }
    }
}
