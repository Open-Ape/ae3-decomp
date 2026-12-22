#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                      /* extern */
M2C_UNK func_0010A360();                      /* extern */
M2C_UNK func_0010C83C();                     /* extern */
M2C_UNK func_0010CE28();                     /* extern */
M2C_UNK func_0010D608();                      /* extern */
M2C_UNK func_0023F9A0();                      /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                     /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_00443348();                      /* extern */
M2C_UNK func_0048565C();                      /* extern */
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A34F0;
extern u8 D_006A5220[];
extern M2C_UNK D_006C1480;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    u8 sp[0x20];
    s32 temp_s1;

    M2C_FIELD(arg0, void **, 0) = D_006A5220;
    M2C_FIELD(arg0, void **, 0x124) = D_006A5220 + 0x5C;
    M2C_FIELD(arg0, void **, 0x128) = D_006A5220 + 0x80;
    temp_s1 = func_00281870();
    func_0035AB88(sp, &D_006C1480);
    func_002801EC(func_0028197C(temp_s1, sp), M2C_FIELD(arg0, s32 *, 0x190));
    M2C_FIELD(arg0, M2C_UNK **, 0x2250) = &D_006A3280;
    M2C_FIELD(arg0, M2C_UNK **, 0x1B20) = &D_006A3280;
    func_00443348(arg0 + 0x1AE0);
    func_0010A360(arg0 + 0x1AC0);
    func_0010D608(arg0 + 0x1A40);
    func_0010D608(arg0 + 0x19C0);
    func_0010D608(arg0 + 0x1940);
    func_0010D608(arg0 + 0x18C0);
    func_0010D608(arg0 + 0x1840);
    func_0010D608(arg0 + 0x17C0);
    func_0010D608(arg0 + 0x1740);
    func_0010D608(arg0 + 0x16C0);
    func_0010D608(arg0 + 0x1640);
    func_0010D608(arg0 + 0x15C0);
    func_0010D608(arg0 + 0x1540);
    func_0010D608(arg0 + 0x14C0);
    func_0010D608(arg0 + 0x1440);
    func_0010D608(arg0 + 0x13C0);
    func_0010D608(arg0 + 0x1340);
    func_0010D608(arg0 + 0x12C0);
    func_0010D608(arg0 + 0x1240);
    func_0010D608(arg0 + 0x11C0);
    func_0010D608(arg0 + 0x1140);
    func_0010D608(arg0 + 0x10C0);
    func_0010D608(arg0 + 0x1040);
    func_0010D608(arg0 + 0xFC0);
    func_0010D608(arg0 + 0xF40);
    func_0010D608(arg0 + 0xEC0);
    func_0010D608(arg0 + 0xE40);
    func_0010D608(arg0 + 0xDC0);
    func_0010D608(arg0 + 0xD40);
    func_0010D608(arg0 + 0xCC0);
    func_0010D608(arg0 + 0xC40);
    func_0010D608(arg0 + 0xBC0);
    func_0010D608(arg0 + 0xB40);
    M2C_FIELD(arg0, M2C_UNK **, 0xAF0) = &D_006A34F0;
    func_0010C83C(arg0 + 0xAF0);
    func_0010CE28(arg0 + 0xA10);
    func_0010CE28(arg0 + 0x930);
    func_0010CE28(arg0 + 0x850);
    func_0010CE28(arg0 + 0x770);
    func_0010CE28(arg0 + 0x690);
    func_0010CE28(arg0 + 0x5B0);
    func_0010CE28(arg0 + 0x4D0);
    func_0010CE28(arg0 + 0x3F0);
    func_0010CE28(arg0 + 0x310);
    func_0010CE28(arg0 + 0x230);
    func_0048565C(arg0 + 0x200);
    func_0023F9A0(arg0 + 0x1AC);
    func_00103CE8(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00482C24(void *arg0) {
    destroy(arg0, 0);
}

void func_00482E2C(void *arg0) {
    destroy(arg0, 1);
}
