#include "common.h"

/* The allocation size and 64-byte copy loop imply a block of 54 quadwords. */
typedef struct { u128 data[54]; } Block;
typedef struct { Block **begin, **end, **limit; } List;
typedef struct { u8 pad[0x58]; s32 busy; u8 gap[0x28]; List list; } Group;

Block *func_0041B800(u32);
void func_00443378(Block *);
void func_005E75E0(List *, Block **, Block **);

void func_0037C8B4(Group **self, const Block *source)
{
    Group *group = *self;
    if (!group->busy && (u32)(group->list.end - group->list.begin) < 20) {
        Block *item = func_0041B800(sizeof(Block));
        func_00443378(item);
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
            func_005E75E0(list, end, &copy);
        }
    }
}
