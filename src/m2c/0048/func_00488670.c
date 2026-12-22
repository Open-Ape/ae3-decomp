#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                      /* extern */
M2C_UNK func_00103F8C();                         /* extern */
M2C_UNK func_0010A360();                      /* extern */
M2C_UNK func_0010C83C();                     /* extern */
M2C_UNK func_0010CE28();                     /* extern */
M2C_UNK func_0010D608();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_00443348();                      /* extern */
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A34F0;
extern M2C_UNK D_006A53C0;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A53C0;
    M2C_FIELD(arg0, void **, 0x124) = (void *) ((u8 *)&D_006A53C0 + 0x58);
    M2C_FIELD(arg0, void **, 0x128) = (void *) ((u8 *)&D_006A53C0 + 0x7C);
    func_00103F8C(arg0, M2C_FIELD(arg0, s32 *, 0x1B0));
    M2C_FIELD(arg0, M2C_UNK **, 0x23F0) = &D_006A3280;
    func_00443348(arg0 + 0x23B0);
    func_0010A360(arg0 + 0x238C);
    M2C_FIELD(arg0, M2C_UNK **, 0x2340) = &D_006A34F0;
    func_0010C83C(arg0 + 0x2340);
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
    func_0010D608(arg0 + 0xD40);
    func_0010D608(arg0 + 0xCC0);
    func_0010D608(arg0 + 0xC40);
    func_0010CE28(arg0 + 0xB60);
    func_0010CE28(arg0 + 0xA80);
    func_0010CE28(arg0 + 0x9A0);
    func_0010CE28(arg0 + 0x8C0);
    func_0010CE28(arg0 + 0x7E0);
    func_0010CE28(arg0 + 0x700);
    func_0010CE28(arg0 + 0x620);
    func_0010CE28(arg0 + 0x540);
    func_0010CE28(arg0 + 0x460);
    func_0010CE28(arg0 + 0x380);
    func_0010CE28(arg0 + 0x2A0);
    func_0010CE28(arg0 + 0x1C0);
    M2C_FIELD(arg0, M2C_UNK **, 0x140) = &D_006A32A8;
    func_00103CE8(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00488418(void *arg0) {
    destroy(arg0, 0);
}

void func_00488670(void *arg0) {
    destroy(arg0, 1);
}
