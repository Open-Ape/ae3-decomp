#include "common.h"

/* The allocation size and 64-byte copy loop imply a block of 54 quadwords. */
typedef struct { u128 data[54]; } Block;
typedef struct { Block **begin, **end, **limit; } List;
typedef struct { u8 pad[0x58]; s32 busy; u8 gap[0x28]; List list; } Group;

Block *operator_new(u32);
void BreakableEntitySettings_construct(Block *);
void vector_insert_BreakableSettings(List *, Block **, Block **);

/* Remembers a copy of the settings of a breakable object, at most 20 and only before the first update of the stage;
 * every breakable object calls it when made. */
void ArgBreak_add(Group **self, const Block *source)
{
    Group *group = *self;
    if (!group->busy && (u32)(group->list.end - group->list.begin) < 20) {
        Block *item = operator_new(sizeof(Block));
        BreakableEntitySettings_construct(item);
        Block *copy = item;

        *copy = *source;
        /* matching device: retain the list address in t6 at the capacity test. */
        register List *list asm("t6") = &(*self)->list;
        Block **end = list->end;
        if (end != list->limit) {
            if (end)
                *end = copy;
            list->end = end + 1;
        } else {
            vector_insert_BreakableSettings(list, end, &copy);
        }
    }
}
