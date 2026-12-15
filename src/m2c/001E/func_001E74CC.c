#include "common.h"

typedef struct { u8 pad[0x28]; s32 h28; } X;
typedef struct { u8 pad[0x18]; X *x; } S;

void func_001E74CC(S *p, s32 id) {
    switch (id) {
    case 101:
        p->x->h28 = id;
        break;
    case 102:
        p->x->h28 = id;
        break;
    case 103:
        p->x->h28 = id;
        break;
    case 104:
        p->x->h28 = id;
        break;
    case 105:
        p->x->h28 = id;
        break;
    }
}
