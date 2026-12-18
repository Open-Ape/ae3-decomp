#include "common.h"
#include "m2c_macros.h"

void func_0045CEAC(void *, f32);
void func_0045EE14(void *, s32);
void func_0045EF84(void *);
void func_0045F054(void *);
void func_0045F0BC(void *);
void func_0045F1BC(void *);
void func_0046090C(void *);
void func_00460954(void *);
void func_0046099C(void *);

void func_0045CF34(void *self) {
    f32 value;
    s32 index;
    /* matching device: keep the first loop index in s1 across the three updates. */
    register s32 i asm("s1");
    s32 j;
    void *entry;
    void *first;
    void *second;
    void *slot;

    i = 0;
    first = self + 0x3610;
    second = self + 0x3628;
    void *child = M2C_FIELD(self, void **, 0x134);
    void *source = M2C_FIELD(child, void **, 0x124);
    value = M2C_FIELD(source, f32 *, 0x24);
    func_0045CEAC(self + 0x3600, value);
    func_0045CEAC(first, value);
    func_0045CEAC(second, value);

    do {
        slot = self + (i * 0x14);
        M2C_FIELD(slot, s32 *, 0x3648) = (s32) (i + 2);
        i += 1;
        (*M2C_FIELD(slot, void (***)(void *, f32), 0x3640))(slot + 0x3640, value);
    } while (i < 6);

    if (M2C_FIELD(self, u8 *, 0x360C) != 0) {
        func_0045EF84(self);
    }
    if (M2C_FIELD(self, u8 *, 0x360D) != 0) {
        func_0045F054(self);
    }
    if (M2C_FIELD(self, u8 *, 0x361C) != 0) {
        M2C_FIELD(self, s32 *, 0x3620) = 0;
        M2C_FIELD(self, _Bool *, 0x3624) = 1;
        M2C_FIELD(self, _Bool *, 0x361E) = 0U;
    }
    if (M2C_FIELD(self, u8 *, 0x361D) != 0) {
        M2C_FIELD(self, _Bool *, 0x3624) = 0;
    }
    func_0046090C(first);
    if (M2C_FIELD(self, u8 *, 0x361E) != 0) {
        func_0045F1BC(self);
    }

    if (M2C_FIELD(self, u8 *, 0x3634) != 0) {
        M2C_FIELD(self, s32 *, 0x3638) = 0;
        M2C_FIELD(self, _Bool *, 0x363C) = 1;
        M2C_FIELD(self, _Bool *, 0x3636) = 0U;
    }
    if (M2C_FIELD(self, u8 *, 0x3635) != 0) {
        M2C_FIELD(self, _Bool *, 0x363C) = 0;
    }
    func_00460954(second);
    if (M2C_FIELD(self, u8 *, 0x3636) != 0) {
        func_0045F0BC(self);
    }

    j = 0;
    do {
        entry = self + (j * 0x14);
        if (M2C_FIELD(entry, u8 *, 0x364C) != 0) {
            M2C_FIELD(entry, _Bool *, 0x364E) = 1;
        }
        if (M2C_FIELD(entry, u8 *, 0x364D) != 0) {
            M2C_FIELD(entry, _Bool *, 0x364E) = 0;
        }
        func_0046099C(entry + 0x3640);
        index = j;
        j += 1;
        if (M2C_FIELD(entry, u8 *, 0x364F) != 0) {
            func_0045EE14(self, index);
        }
    } while (j < 6);
}
