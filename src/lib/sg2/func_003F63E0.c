#include "common.h"

typedef struct {
    void (*func)(void);
    s32 arg;
} Sg2Handler;

extern u8 D_00727460[];
extern Sg2Handler D_00746E40[16];
void func_003F61B0(void);
s32 func_004387C8(void *);
s32 func_003F63C8(s32);

s32 func_003F63E0(void) {
    s32 i;
    func_004387C8(D_00727460);
    for (i = 0; i < 16; i++) {
        D_00746E40[i].func = func_003F61B0;
        D_00746E40[i].arg = 0;
    }
    func_003F63C8(0);
    return 0;
}
