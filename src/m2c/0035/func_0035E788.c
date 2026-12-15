#include "common.h"

typedef struct { u8 pad[0x20]; void *f20; } G;
extern G D_00742C48;
extern s32 D_00742C68;
void func_003F7848(void *);
void func_0035F418(void);

s32 func_0035E788(void *cb) {
    if (cb == NULL) {
        D_00742C68 = 0;
        func_003F7848(func_0035F418);
    } else {
        if (D_00742C48.f20 != NULL) {
            return 0;
        }
        D_00742C48.f20 = cb;
        func_003F7848(cb);
    }
    return 1;
}
