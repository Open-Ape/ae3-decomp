#include "common.h"

typedef struct {
    u8 pad[0xCA8];
    s32 slot[2];
} S_002F3040;

void func_002F2F78(S_002F3040 *p);
void func_002F4A04(S_002F3040 *p, s32 i);

void func_002F3040(S_002F3040 *p)
{
    s32 i;

    func_002F2F78(p);
    for (i = 0; i < 2; i++) {
        if (p->slot[i] == 0) {
            func_002F4A04(p, i);
        }
    }
}
