/* matching device: -Os -G0 -mno-check-zero-division --param max-pending-list-length=1 preserves instruction ordering and register allocation. */
#include "common.h"

typedef struct RangeCameraEntity {
    u8 pad0[0xF70];
    _Bool active;
    u8 padF71[0x10AC - 0xF71];
    u8 listA[0xC];
    u8 listB[0xC];
    u8 listC[0x18];
    u8 enabled;
} RangeCameraEntity;

typedef struct Key { s32 id; } Key;
s32 func_0037A8AC(void *);
void func_0048C0C0(void *, Key *);

void RangeCameraEntity_onTouch(RangeCameraEntity *p, void *key, s32 unused, Key k)
{
    if (!p->enabled) {
        p->active = 0;
        return;
    }
    if (func_0037A8AC(key)) {
        p->active = 1;
        if (k.id == 99) {
            func_0048C0C0(p->listB, &k);
        } else {
            func_0048C0C0(p->listA, &k);
        }
    } else if (k.id / 10 == 8) {
        func_0048C0C0(p->listC, &k);
    }
}
