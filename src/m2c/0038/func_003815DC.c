#include "common.h"

typedef struct Entry Entry;
typedef struct { u8 pad[4]; u8 flag; } Status;
typedef struct { u8 pad[8]; Status *(*get)(Entry *, s128); } Ops;
struct Entry { Ops *vt; };
typedef struct { u8 skip; u8 pad[79]; Entry *list[16]; Entry *current; } Data;
typedef struct { u8 pad[4]; Data *data; } Object;
extern s128 D_0071AD70;

s32 func_003815DC(Object *self)
{
    u8 result = 0;
    s32 i;
    if (self->data->skip != 1) {
        i = 0;
        do {
            Entry *entry = self->data->list[i];
            if (entry && entry->vt->get(entry, D_0071AD70)->flag == 1)
                goto found;
            ++i;
        } while (i < 16);
        self->data->current = NULL;
        result = 0;
    }
done:
    return result;
found:
    self->data->current = self->data->list[i];
    result = 1;
    goto done;
}
