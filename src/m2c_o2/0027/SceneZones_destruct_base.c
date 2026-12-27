#include "common.h"
#include "m2c_macros.h"

void MemoryPool_destruct(void *);
void _ZdlPv(void *);
void free(void *);

/* Frees the zones of a scene and the points that wake them. */
void SceneZones_destruct_base(void **owner) {
    u8 *buffer;
    u8 *begin;
    u8 *end;
    u8 *cursor;
    void *object;

    object = *owner;
    if (object == NULL) {
        return;
    }
    MemoryPool_destruct(object + 0x18);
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
