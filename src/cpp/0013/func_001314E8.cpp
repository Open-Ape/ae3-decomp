#include "common.h"
#include "placeholder.h"

extern u8 *D_006A59F8;
extern s32 D_006C7EF0;
extern s32 D_006C7F10;
extern s32 D_006C7F18;
extern "C" s32 func_00131778__decl(void *) __asm__("func_00131778");
extern "C" s32 func_001317A4(void *, s32);
extern "C" s32 func_00252C18(s32);
extern "C" s32 func_00252C70(s32, void *, s32, s32, s32, s32);
extern "C" s32 func_00252CF0(s32, s32);
extern "C" u8 *func_00252D10(s32, s32);
extern "C" s32 func_00252D28(s32, s32, s32, s32, s32);
extern "C" s32 func_00252E1C(...);
extern "C" s32 func_0036EDAC(s32, void *, void *);

extern "C" void func_001314E8(u8 *arg0) {
    s32 temp_17;
    u8 *temp_2;

    FIELD(arg0, s32, 0xC) = func_0036EDAC(FIELD(D_006A59F8, s32, 0xC), &D_006C7F10, &D_006C7EF0);
    temp_17 = func_00252E1C();
    FIELD(arg0, s32, 4) = func_00252C70(temp_17, &D_006C7F18, func_00252C18(func_00252E1C()), 0x40, -1, -1);
    func_00252CF0(temp_17, 1);
    temp_2 = func_00252D10(temp_17, FIELD(arg0, s32, 4));
    func_00252D28(temp_17, FIELD(arg0, s32, 4), FIELD(temp_2, s32, 0x14), 1, FIELD(temp_2, s32, 0x18));
    FIELD(arg0, s32, 0) = 0;
    FIELD(arg0, s32, 8) = 0;
    func_001317A4(arg0, 0);
    func_00131778__decl(arg0);
}
