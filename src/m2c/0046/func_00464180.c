#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                      /* extern */
M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010A360();                      /* extern */
M2C_UNK func_0010ACA8();                      /* extern */
M2C_UNK func_0010CD9C();                      /* extern */
M2C_UNK func_0010CE28();                     /* extern */
M2C_UNK func_0010D608();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_00443348();                      /* extern */
M2C_UNK func_004623A0();                      /* extern */
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A4540;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_s2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A4540;
    M2C_FIELD(arg0, void **, 0x124) = (void *) ((u8 *)&D_006A4540 + 0x88);
    M2C_FIELD(arg0, void **, 0x128) = (void *) ((u8 *)&D_006A4540 + 0xB4);
    M2C_FIELD(arg0, void **, 0x12C) = (void *) ((u8 *)&D_006A4540 + 0xD8);
    temp_s2 = arg0 + 0x28C0;
    func_00103DD8();
    func_0010ACA8(arg0 + 0x150);
    func_0010CD9C(temp_s2);
    M2C_FIELD(arg0, M2C_UNK **, 0x2D64) = &D_006A3280;
    M2C_FIELD(arg0, M2C_UNK **, 0x2A84) = &D_006A3280;
    M2C_FIELD(arg0, M2C_UNK **, 0x2A70) = &D_006A3280;
    func_00443348(arg0 + 0x2A30);
    M2C_FIELD(arg0, M2C_UNK **, 0x29E0) = &D_006A3280;
    func_0010A360(arg0 + 0x29C0);
    func_0010D608(arg0 + 0x2940);
    func_0010D608(temp_s2);
    func_0010D608(arg0 + 0x2840);
    func_0010D608(arg0 + 0x27C0);
    func_0010D608(arg0 + 0x2740);
    func_0010D608(arg0 + 0x26C0);
    func_0010D608(arg0 + 0x2640);
    func_0010D608(arg0 + 0x25C0);
    func_0010D608(arg0 + 0x2540);
    func_0010D608(arg0 + 0x24C0);
    func_0010D608(arg0 + 0x2440);
    func_0010D608(arg0 + 0x23C0);
    func_0010D608(arg0 + 0x2340);
    func_0010D608(arg0 + 0x22C0);
    func_0010D608(arg0 + 0x2240);
    func_0010D608(arg0 + 0x21C0);
    func_0010D608(arg0 + 0x2140);
    func_0010D608(arg0 + 0x20C0);
    func_0010D608(arg0 + 0x2040);
    func_0010D608(arg0 + 0x1FC0);
    func_0010D608(arg0 + 0x1F40);
    func_0010D608(arg0 + 0x1EC0);
    func_0010D608(arg0 + 0x1E40);
    func_0010D608(arg0 + 0x1DC0);
    func_0010D608(arg0 + 0x1D40);
    func_0010D608(arg0 + 0x1CC0);
    func_0010D608(arg0 + 0x1C40);
    func_0010D608(arg0 + 0x1BC0);
    func_0010D608(arg0 + 0x1B40);
    func_0010D608(arg0 + 0x1AC0);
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
    func_0010CE28(arg0 + 0xCE0);
    func_0010CE28(arg0 + 0xC00);
    func_0010CE28(arg0 + 0xB20);
    func_0010CE28(arg0 + 0xA40);
    func_0010CE28(arg0 + 0x960);
    func_0010CE28(arg0 + 0x880);
    func_0010CE28(arg0 + 0x7A0);
    func_0010CE28(arg0 + 0x6C0);
    func_0010CE28(arg0 + 0x5E0);
    func_0010CE28(arg0 + 0x500);
    func_004623A0(arg0 + 0x4D0);
    M2C_FIELD(arg0, M2C_UNK **, 0x410) = &D_006A32A8;
    func_0010CE28(arg0 + 0x320);
    func_0010CE28(arg0 + 0x240);
    func_0010CE28(arg0 + 0x160);
    func_00103CE8(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00463EA8(void *arg0) {
    destroy(arg0, 0);
}

void func_00464180(void *arg0) {
    destroy(arg0, 1);
}
