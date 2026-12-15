#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } G;
typedef struct { u8 pad[0x68]; void *f68; } I;
extern s8 D_0072D3D0;
extern G D_00772100;
void *func_00207F78(void);
I *func_00290F68(void *);
s32 func_00290EC4(void *);

void func_002086A4(void) {
    G *g;
    if (!D_0072D3D0) {
        D_0072D3D0 = 1;
        D_00772100.f0 = 0;
    }
    g = &D_00772100;
    g->f0 = 1;
    g->f4 = func_00290EC4(func_00290F68(func_00207F78())->f68);
    g->f8 = -1;
}
