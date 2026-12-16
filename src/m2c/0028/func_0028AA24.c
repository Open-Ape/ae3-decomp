#include "common.h"
#include "m2c_macros.h"

void func_0036D610(void *, const void *, s32);
void *memmove(void *, const void *, u32);

void func_0028AA24(void **arg)
{
    u32 index = 0;
    void *owner = *arg;
    void *list = M2C_FIELD(owner, void **, 0x24);
    void **start;
    void **end;
    void **handle;
    void *entry;
    void *item;
    u8 *table;
    u32 offset;
    s32 count;

next:
    start = M2C_FIELD(list, void ***, 0xC);
    end = M2C_FIELD(list, void ***, 0x10);
    count = end - start;
    if (index < (u32)count)
        goto visit;

    memmove(start, end, 0);
    handle = M2C_FIELD(owner, void ***, 0x24);
    M2C_FIELD(list, void ***, 0x10) -= count;
    if (handle)
        M2C_FIELD(*handle, void (**)(void **), 8)(handle);
    return;

visit:
    offset = index * 4;
    item = *(void **)((u8 *)start + offset);
    ++index;
    func_0036D610(M2C_FIELD(list, void **, 8), item, (s32)item);
    entry = *(void **)(M2C_FIELD(list, u8 **, 0xC) + offset);
    table = *M2C_FIELD(list, u8 ***, 4);
    table += M2C_FIELD(entry, s32 *, 0x24) * 16;
    *(void **)table = entry;
    goto next;
}
