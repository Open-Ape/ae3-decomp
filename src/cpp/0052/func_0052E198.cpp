#include "common.h"
#include "placeholder.h"

extern "C" s32 _ZdlPv__0052E198(void *) __asm__("_ZdlPv");
extern "C" s32 func_002A7AF8__0052E198(void *) __asm__("func_002A7AF8");
extern s32 D_006B0150;
extern "C" s32 func_002B5AB0(void *);
extern "C" s32 func_0038C18C(void *);
extern "C" s32 func_0038C7A0(void *);
extern "C" s32 func_0052E310(u8 *);
extern "C" s32 func_0052F9DC(void *);
extern s32 D_006AE568;
extern "C" s32 func_002B4490(u8 *);
extern "C" s32 func_002B5700(u8 *);
extern "C" s32 func_0038D4FC(u8 *);

extern "C" void func_0052E198(u8 *arg0) {
    u8 *temp_16;
    u8 *temp_16_2;
    u8 *temp_17;
    u8 *temp_18;
    u8 *temp_19;
    u8 *temp_20;
    u8 *temp_21;
    u8 *temp_22;
    u8 *temp_30;

    temp_16 = arg0 + 0x470;
    temp_17 = arg0 + 0x410;
    temp_18 = arg0 + 0x3B0;
    FIELD(arg0, s32 *, 0) = &D_006B0150;
    temp_19 = arg0 + 0x350;
    temp_20 = arg0 + 0x2F0;
    temp_21 = arg0 + 0x290;
    temp_22 = arg0 + 0x230;
    func_0052E310(arg0);
    temp_30 = arg0 + 0x110;
    func_0038C7A0(arg0 + 0x530);
    func_0038C18C(arg0 + 0x4D0);
    func_002B4490(temp_16);
    func_0038D4FC(temp_16);
    func_002B4490(temp_17);
    func_0038D4FC(temp_17);
    func_002B4490(temp_18);
    func_0038D4FC(temp_18);
    func_002B4490(temp_19);
    func_0038D4FC(temp_19);
    func_002B4490(temp_20);
    func_0038D4FC(temp_20);
    func_002B4490(temp_21);
    func_0038D4FC(temp_21);
    func_002B4490(temp_22);
    func_0038D4FC(temp_22);
    func_0052F9DC(arg0 + 0x188);
    temp_16_2 = FIELD(arg0, u8 *, 0x174);
    if (temp_16_2 != 0) {
        func_002A7AF8__0052E198(temp_16_2);
        _ZdlPv__0052E198(temp_16_2);
    }
    FIELD(arg0, u8 *, 0x174) = 0;
    func_002B5AB0(temp_30);
    if (FIELD(arg0, u8, 0xF0) != 0) {
        FIELD(arg0, u8, 0xF0) = 0U;
    }
    func_002B5700(temp_30);
    func_002B5700(arg0 + 0x80);
    func_002B5700(arg0 + 0x30);
    FIELD(arg0, s32 *, 0) = &D_006AE568;
    _ZdlPv__0052E198(arg0);
}
