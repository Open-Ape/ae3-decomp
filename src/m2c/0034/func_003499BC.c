#include "common.h"
#include "voice_line.h"

int func_00350970(void);
int func_00350988(void);
void func_003497A8(void *, s32);
extern s8 D_00697648[];

void func_003499BC(void *p, s32 flag)
{
    if (!flag) {
        func_003497A8(p, VOICE_LINE(42));
    } else {
        int row = func_00350970();
        int col = func_00350988();
        if (D_00697648[row * 8 + col])
            func_003497A8(p, VOICE_LINE(43));
    }
}
