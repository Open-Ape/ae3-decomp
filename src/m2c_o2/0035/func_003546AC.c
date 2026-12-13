#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void free(void *);

void func_003546AC(void **owner) {
    u8 *begin;
    u8 *end;
    u8 *cursor;
    void *object;

    object = *owner;
    if (object == NULL) {
        return;
    }
    begin = M2C_FIELD(object, u8 **, 0);
    end = M2C_FIELD(object, u8 **, 4);
    if (begin != end) {
        cursor = begin;
        do {
            cursor += 0x30;
        } while (cursor != end);
    }
    if ((((s32) (M2C_FIELD(object, u8 **, 8) - begin) >> 4) * 0xAAAAAAAB) != 0) {
        free(begin);
    }
    _ZdlPv(object);
}
