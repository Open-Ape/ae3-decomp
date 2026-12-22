#include "common.h"
#include "m2c_macros.h"

s32 func_001EC440(s32);
void func_001EAE70(s32, s32);
void *func_001DE4FC(void);
void func_001E2664(void *, s32, s32, s32, s32, f32);
s32 func_001EB0D8(s32, void *);

#ifndef VERSION_SCPS_15096 /* the Japanese version is in src/jp/001E/text_entry_create.cpp */
void *func_001E2750(void *self, s32 id) {
    s32 code;
    s32 found;
    s32 item;
    u32 count;
    void *entry;
    void *result;

    code = id & 0xFFFF;
    found = func_001EC440(code);
    item = found;
    if (found != 0) {
        if ((u32) (id - 0x2000) < 0x10FFU) {
            func_001EAE70(found, id);
        }
    } else {
        func_001DE4FC();
        u32 special = (u32)(code - 0xFFEB) < 4U;
        if ((u8)special) {
            item = func_001EC440(0x20);
        }
    }
    count = M2C_FIELD(self, u32 *, 4);
    result = NULL;
    if ((count < 0x3E8U) && (item != 0)) {
        entry = M2C_FIELD(self, u8 **, 0) + (count * 0x34);
        M2C_FIELD(entry, f32 *, 0x18) = 16.0f;
        M2C_FIELD(entry, s32 *, 0) = 2;
        M2C_FIELD(entry, s32 *, 4) = id;
        M2C_FIELD(entry, s32 *, 8) = item;
        M2C_FIELD(entry, s8 *, 0x32) = 0;
        M2C_FIELD(entry, s32 *, 0x10) = 0;
        M2C_FIELD(entry, f32 *, 0x1C) = 16.0f;
        M2C_FIELD(entry, s32 *, 0x14) = 0;
        M2C_FIELD(entry, s32 *, 0x28) = 0;
        func_001E2664(entry, 0x80, 0x80, 0x80, 0x80, 1.0f);
        M2C_FIELD(entry, f32 *, 0x24) = 1.0f;
        M2C_FIELD(entry, s32 *, 0xC) = 0;
        M2C_FIELD(entry, f32 *, 0x20) = 1.0f;
        func_001EB0D8(M2C_FIELD(entry, s32 *, 8), entry);
        result = entry;
        M2C_FIELD(self, u32 *, 4) = (u32) (M2C_FIELD(self, u32 *, 4) + 1);
    }
    return result;
}
#endif
