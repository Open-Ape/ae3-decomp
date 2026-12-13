#include "common.h"
#include "m2c_macros.h"

void *_Znaj(s32);

void func_004B4CA4(void *arg0, s32 count, u8 flag34, u8 flag35) {
    s32 index;
    u8 *record;

    M2C_FIELD(arg0, s32 *, 0x24) = count;
    record = _Znaj(count * 8);
    M2C_FIELD(arg0, void **, 0x20) = record;
    if (count > 0) {
        index = 0;
        do {
            M2C_FIELD(record, s32 *, 0) = 0;
            index += 1;
            M2C_FIELD(record, s8 *, 4) = 0;
            record += 8;
        } while (index < count);
    }
    M2C_FIELD(arg0, u8 *, 0x34) = flag34;
    M2C_FIELD(arg0, u8 *, 0x35) = flag35;
}
