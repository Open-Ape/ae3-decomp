#include "common.h"
#include "m2c_macros.h"

void func_002775FC(void *, s32);
M2C_UNK func_002767F4(void *);

void func_00276D7C(void *owner, s32 value, u32 index, s32 refresh) {
    void *slot;

    if (index < 2U) {
        slot = (void *)(index * 0x4C + (u32)owner);
        M2C_FIELD(slot, s32 *, 0xDC) = value;
        M2C_FIELD(slot, s32 *, 0xD8) = 0;
        M2C_FIELD(slot, s8 *, 0x120) = 0;
        M2C_FIELD(slot, s8 *, 0x11C) = 0;
        if (index != 0) {
            M2C_FIELD(owner, s32 *, 0x170) = 2;
        }
        if (refresh & 0xFF) {
            func_002775FC(owner, (s32) index);
            func_002767F4(owner);
        }
    }
}

void func_00276DF4(void *owner, s32 value, u32 index, s32 refresh) {
    void *slot;

    if (index < 2U) {
        slot = (void *)(index * 0x4C + (u32)owner);
        M2C_FIELD(slot, s8 *, 0x11C) = 1;
        M2C_FIELD(slot, s32 *, 0xE4) = value;
        M2C_FIELD(slot, s8 *, 0x120) = 0;
        M2C_FIELD(slot, s32 *, 0xE0) = 0;
        if (index != 0) {
            M2C_FIELD(owner, s32 *, 0x170) = 2;
        }
        if (refresh & 0xFF) {
            func_002775FC(owner, (s32) index);
            func_002767F4(owner);
        }
    }
}

void func_00276E70(void *owner, s32 value, u32 index, s32 refresh) {
    void *slot;

    if (index < 2U) {
        slot = (void *)(index * 0x4C + (u32)owner);
        M2C_FIELD(slot, s32 *, 0xDC) = value;
        M2C_FIELD(slot, s8 *, 0x120) = 1;
        M2C_FIELD(slot, s32 *, 0xD8) = 0;
        M2C_FIELD(slot, s8 *, 0x11C) = 0;
        if (index != 0) {
            M2C_FIELD(owner, s32 *, 0x170) = 2;
        }
        if (refresh & 0xFF) {
            func_002775FC(owner, (s32) index);
            func_002767F4(owner);
        }
    }
}

void func_00276EEC(void *owner, s32 value, u32 index, s32 refresh) {
    void *temp_t6;

    if (index < 2U) {
        temp_t6 = (void *)(index * 0x4C + (u32)owner);
        M2C_FIELD(temp_t6, s32 *, 0xE4) = value;
        M2C_FIELD(temp_t6, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_t6, s8 *, 0x120) = 1;
        M2C_FIELD(temp_t6, s8 *, 0x11C) = 1;
        if (index != 0) {
            M2C_FIELD(owner, s32 *, 0x170) = 2;
        }
        if (refresh & 0xFF) {
            func_002775FC(owner, (s32) index);
            func_002767F4(owner);
        }
    }
}
