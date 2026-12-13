#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036F178(void *);
void _ZdlPv(void *);
void free(void *);

void func_0027906C(void **owner) {
    u8 *buffer;
    u8 *begin;
    u8 *end;
    u8 *cursor;
    void *object;

    object = *owner;
    if (object == NULL) {
        return;
    }
    func_0036F178(object + 0x18);
    buffer = M2C_FIELD(object, u8 **, 0xC);
    if (((s32) (M2C_FIELD(object, u8 **, 0x14) - buffer) >> 2) != 0) {
        free(buffer);
    }
    begin = M2C_FIELD(object, u8 **, 0);
    end = M2C_FIELD(object, u8 **, 4);
    if (begin != end) {
        cursor = begin;
        do {
            cursor += 0x10;
        } while (cursor != end);
    }
    if (((s32) (M2C_FIELD(object, u8 **, 8) - begin) >> 4) != 0) {
        free(begin);
    }
    _ZdlPv(object);
}
