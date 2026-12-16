#include "common.h"

typedef struct { f32 x, y, z, w; u8 pad[88]; } View;

extern u8 *D_00697060;
extern View D_00697080;
extern f32 D_006970E8, D_006970EC;
void **func_0032161C(void);

void func_00322268(s32 index)
{
    View *src;
    if (index) {
        src = (View *)(D_00697060 + ((index - 1) << 8));
    } else {
        void **host = func_0032161C();
        u8 *base = (*(u8 *(**)(void **))*host)(host);
        src = (View *)(base + 0x26C);
    }
    D_00697080 = *src;
    D_006970EC = D_00697080.w;
    D_006970E8 = D_00697080.x;
}
