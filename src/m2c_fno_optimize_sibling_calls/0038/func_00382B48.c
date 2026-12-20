#include "common.h"

/* Each lookup writes a byte pointer at offset 0x4C. */
typedef struct { u8 pad[0x4C]; u8 *value; } Entry;
extern const char D_0071C6B8[], D_0071C6C0[], D_0071C6C8[], D_0071C6D0[];
/* matching device: independent references keep the three adjacent byte addresses distinct. */
extern u8 D_006999F4, D_006999F5, D_006999F6;
s32 func_001E11E8(const char *);
Entry *func_003704E8(s32);
void func_001E0D74(Entry *, const char *);

/* matching device: -fno-optimize-sibling-calls retains the final call and return. */
void func_00382B48(void)
{
    func_003704E8(func_001E11E8(D_0071C6B8))->value = &D_006999F4;
    func_003704E8(func_001E11E8(D_0071C6C0))->value = &D_006999F5;
    func_003704E8(func_001E11E8(D_0071C6C8))->value = &D_006999F6;
    func_001E0D74(func_003704E8(func_001E11E8(D_0071C6C0)), D_0071C6D0);
    func_001E0D74(func_003704E8(func_001E11E8(D_0071C6B8)), D_0071C6D0);
}
