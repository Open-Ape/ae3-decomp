#include "common.h"

typedef struct { u8 pad[8]; f32 limit; } Record;
typedef struct { Record *record; } Item;
typedef struct {
    u8 pad[0x44];
    Item *items[8];
    u8 active[8];
    u8 pad6C[0x20];
    f32 value[8];
} State;

void func_002B19D4(State *s)
{
    int i;

    /* matching device: split the item and value offsets into a base adjustment and an indexed load. */
    for (i = 0; i < 8; i++) {
        u32 items = (u32)s + 4;
        if (!s->active[i] || !*(Item **)(i * 4 + items + 0x40))
            continue;
        switch (i) {
        case 2: {
            Item *obj = *(Item **)(i * 4 + items + 0x40);
            u32 values = (u32)s + 12;
            f32 *v = (f32 *)(i * 4 + values + 0x80);
            if (*v >= obj->record->limit - 1.0f)
                *v = obj->record->limit - 1.0f;
            else
                *v += 1.0f;
            break;
        }
        case 3:
        case 4:
        case 5:
        case 6:
        case 7: {
            Item *obj = *(Item **)(i * 4 + items + 0x40);
            u32 values = (u32)s + 12;
            f32 *v = (f32 *)(i * 4 + values + 0x80);
            if (*v >= obj->record->limit - 1.0f)
                *v = 0.0f;
            else
                *v += 1.0f;
            break;
        }
        case 0:
        case 1:
        default:
            break;
        }
    }
}
