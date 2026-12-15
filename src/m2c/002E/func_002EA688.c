#include "common.h"

typedef struct {
    u8 pad0[0x1DA];
    u8 f1DA;
    u8 pad1DB[5];
    u8 f1E0;
    u8 pad1E1[5];
    u8 f1E6;
    u8 pad1E7[0x708 - 0x1E7];
    s32 f708;
} S_2EA688;

extern S_2EA688 *D_00693D28;
void func_002E9D04(S_2EA688 *);

void func_002EA688(void) {
    S_2EA688 *p = D_00693D28;
    if (p != NULL) {
        p->f708 = 0;
        p->f1DA = 1;
        p->f1E0 = 1;
        p->f1E6 = 1;
        func_002E9D04(p);
    }
}
