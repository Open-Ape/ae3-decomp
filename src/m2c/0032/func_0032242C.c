#include "common.h"
#include "m2c_macros.h"

void func_0015C0B4();
s32 func_0015C19C();
void *func_0015C1E8(void);
int sprintf(char *, const char *, ...);
extern u8 *D_00697060;
extern s32 D_0069706C;
extern u8 D_00697078;
extern const char D_007096D8[];
extern const char D_007096E8[];

void func_0032242C(void)
{
    char text[0x40] __attribute__((aligned(16)));
    s32 index = 0;
    s32 offset = D_0069706C * 0x100;
    u8 *entry;

    if (D_0069706C >= 0)
        entry = D_00697060 + offset;
    else
        entry = NULL;
    if (entry == NULL) {
        sprintf(text, D_007096E8);
    } else {
        sprintf(text, D_007096D8, entry + 0x70);
        index = M2C_FIELD(entry, s32 *, 0xF4) + 1;
    }
    text[0x1F] = 0;
    func_0015C0B4(func_0015C1E8(), text);
    if (D_00697078 != 0) {
        func_0015C19C(func_0015C1E8(), index);
        D_00697078 = 0;
    }
}
