#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                      /* extern */
M2C_UNK func_0010A360();                      /* extern */
M2C_UNK func_0010C83C();                     /* extern */
M2C_UNK func_0010CE28();                     /* extern */
M2C_UNK func_0010D608();                      /* extern */
M2C_UNK func_00275BC4();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_00443348();                      /* extern */
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A34F0;
extern M2C_UNK D_006A5738;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5738;
    M2C_FIELD(arg0, void **, 0x124) = (void *) ((u8 *)&D_006A5738 + 0x84);
    temp_s0 = M2C_FIELD(arg0, void **, 0x144);
    M2C_FIELD(arg0, void **, 0x128) = (void *) ((u8 *)&D_006A5738 + 0xB0);
    M2C_FIELD(arg0, void **, 0x12C) = (void *) ((u8 *)&D_006A5738 + 0xD4);
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x3240) = &D_006A32A8;
    M2C_FIELD(arg0, M2C_UNK **, 0x26D0) = &D_006A3280;
    func_00443348(arg0 + 0x2690);
    func_0010A360(arg0 + 0x2670);
    M2C_FIELD(arg0, M2C_UNK **, 0x25F0) = &D_006A3280;
    func_0010D608(arg0 + 0x2570);
    func_0010D608(arg0 + 0x24F0);
    func_0010D608(arg0 + 0x2470);
    func_0010D608(arg0 + 0x23F0);
    func_0010D608(arg0 + 0x2370);
    func_0010D608(arg0 + 0x22F0);
    func_0010D608(arg0 + 0x2270);
    func_0010D608(arg0 + 0x21F0);
    func_0010D608(arg0 + 0x2170);
    func_0010D608(arg0 + 0x20F0);
    func_0010D608(arg0 + 0x2070);
    func_0010D608(arg0 + 0x1FF0);
    func_0010D608(arg0 + 0x1F70);
    func_0010D608(arg0 + 0x1EF0);
    func_0010D608(arg0 + 0x1E70);
    func_0010D608(arg0 + 0x1DF0);
    func_0010D608(arg0 + 0x1D70);
    func_0010D608(arg0 + 0x1CF0);
    func_0010D608(arg0 + 0x1C70);
    func_0010D608(arg0 + 0x1BF0);
    func_0010D608(arg0 + 0x1B70);
    func_0010D608(arg0 + 0x1AF0);
    func_0010D608(arg0 + 0x1A70);
    func_0010D608(arg0 + 0x19F0);
    func_0010D608(arg0 + 0x1970);
    func_0010D608(arg0 + 0x18F0);
    func_0010D608(arg0 + 0x1870);
    func_0010D608(arg0 + 0x17F0);
    func_0010D608(arg0 + 0x1770);
    func_0010D608(arg0 + 0x16F0);
    func_0010D608(arg0 + 0x1670);
    func_0010D608(arg0 + 0x15F0);
    func_0010D608(arg0 + 0x1570);
    func_0010D608(arg0 + 0x14F0);
    func_0010D608(arg0 + 0x1470);
    func_0010D608(arg0 + 0x13F0);
    func_0010D608(arg0 + 0x1370);
    func_0010D608(arg0 + 0x12F0);
    func_0010D608(arg0 + 0x1270);
    func_0010D608(arg0 + 0x11F0);
    M2C_FIELD(arg0, M2C_UNK **, 0x11A0) = &D_006A34F0;
    func_0010C83C(arg0 + 0x11A0);
    func_0010CE28(arg0 + 0x10C0);
    func_0010CE28(arg0 + 0xFE0);
    func_0010CE28(arg0 + 0xF00);
    func_0010CE28(arg0 + 0xE20);
    func_0010CE28(arg0 + 0xD40);
    func_0010CE28(arg0 + 0xC60);
    func_0010CE28(arg0 + 0xB80);
    func_0010CE28(arg0 + 0xAA0);
    func_0010CE28(arg0 + 0x9C0);
    func_0010CE28(arg0 + 0x8E0);
    func_0010CE28(arg0 + 0x800);
    func_0010CE28(arg0 + 0x720);
    func_0010CE28(arg0 + 0x640);
    func_0010CE28(arg0 + 0x560);
    func_0010CE28(arg0 + 0x480);
    func_0010CE28(arg0 + 0x390);
    func_0010CE28(arg0 + 0x2B0);
    func_0010CE28(arg0 + 0x1D0);
    func_00103CE8(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_004905C0(void *arg0) {
    destroy(arg0, 0);
}

void func_0049083C(void *arg0) {
    destroy(arg0, 1);
}
