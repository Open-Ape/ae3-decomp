#include "common.h"
#include <string.h>

/* Both lists are pointer ranges. The field names follow the text decoder and list insertions. */
typedef struct { s32 type; const char *text; } Item;
typedef struct { Item **begin, **end; } Group;
typedef struct { Group **begin, **end; } Groups;
typedef struct { u8 pad[0x14]; Groups *list; } Resource;
typedef struct { u8 pad[12]; s32 handle; u8 gap[0x64]; u8 items[12], strings[12]; } Data;
typedef struct { u8 pad[24]; Data *data; } Self;

extern char D_006DB828[], D_006DB910[];
void _ZSt20__throw_out_of_rangePKc(const char *);
s32 func_003704E8(s32);
u32 func_001E1FA4(s32, const char *);
void func_001F12B0(const u8 *, s32, s16 *, s32);
void func_004CBD2C(void *, s16 **);
void func_004CBD84(void *, Item **);

void func_001E5A74(Self *self, u32 index)
{
    s16 *buffer;
    /* matching device: keep the byte capacity in s1 during allocation and decoding. */
    register s32 capacity asm("s1");
    /* matching device: save the original index in s2 across both calls. */
    register u32 position asm("s2") = index;
    /* matching device: end the incoming index lifetime before looking up the list. */
    asm("" : "+r"(position));
    index = position;
    Groups *groups = ((Resource *)func_003704E8(self->data->handle))->list;
    if (index >= (u32)(groups->end - groups->begin))
        _ZSt20__throw_out_of_rangePKc(D_006DB828);

    /* matching device: compute the byte offset separately in t6. */
    register u32 offset asm("t6") = index * 4;
    /* matching device: preserve the byte offset until the group load. */
    asm("" : "+r"(offset));
    Group *group = *(Group **)((u8 *)groups->begin + offset);
    Item **first = group->begin;
    /* matching device: use t5 for the cursor at the branch into the loop. */
    register Item **current asm("t5") = first;
    if (first != group->end) {
        Item **it = first;
        /* matching device: keep the saved iterator separate from the first test. */
        asm("" : "+r"(it) : : "memory");
        do {
            Item *item = *current;
            s32 type = item->type;
            /* matching device: keep the lower and upper tests separate for types 2 through 5. */
            if (type != 1) {
                if (type > 0) {
                    if (type < 6)
                        goto append;
                }
            } else {
                s32 size = strlen(item->text);
                capacity = size * 3;
                /* matching device: finish the capacity calculation before allocation. */
                asm("" : "+r"(capacity));
                buffer = (s16 *)func_001E1FA4(capacity, D_006DB910);
                func_001F12B0((const u8 *)(*it)->text, size, buffer, capacity);
                func_004CBD2C(self->data->strings, &buffer);
            append:
                func_004CBD84(self->data->items, it);
            }
            current = ++it;
        } while (it != group->end);
    }
}
