#include "common.h"

/* The two lookups take keys from the same object. The entry and result
   layouts are inferred from slot two and the float read at offset 0x10. */
typedef struct Key Key;
typedef struct Entry Entry;
typedef struct {
    u8 pad[0x10];
    f32 value;
} Result;
struct Entry {
    Result *(**vt)(Entry *, s128);
};
typedef struct {
    u8 pad[0x14];
    u8 *keys;
} Object;

extern "C" Entry *entities_find_0020B130(const Key *);
extern "C" Entry *entities_find_0020B150(const Key *);
extern s128 D_0071B200;

extern "C" f32 func_00604C38(Object *self)
{
    f32 values[2];
    f32 *out = values;
    s32 index = 0;

    values[0] = values[1] = 0.0f;
    do {
        Entry *entry = NULL;
        if (index == 0)
            entry = entities_find_0020B150((const Key *)(self->keys + 0x180));
        else if (index == 1)
            entry = entities_find_0020B130((const Key *)(self->keys + 0x1A0));
        if (entry) {
            Result *result = entry->vt[2](entry, D_0071B200);
            if (result)
                *out = result->value;
        }
        ++index;
        ++out;
    } while (index < 2);

    return values[1] >? values[0];
}
