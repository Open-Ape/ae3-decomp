#include "common.h"

unsigned char *D_0072C618;
void *D_0072C614;
void func_003F9118(void *);
void func_003F81C8(void *);
void func_003F82A0(void *);

void func_003FAB08(void)
{
    switch (D_0072C618[1]) {
    case 0x3F:
        func_003F9118(D_0072C614);
        break;
    case 0x2F:
        func_003F81C8(D_0072C614);
        break;
    case 0x41:
        func_003F82A0(D_0072C614);
        func_003F9118(D_0072C614);
        break;
    case 0x40:
        func_003F81C8(D_0072C614);
        func_003F9118(D_0072C614);
        break;
    }
}
