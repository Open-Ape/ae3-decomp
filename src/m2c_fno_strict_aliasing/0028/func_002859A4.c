#include "common.h"

/* Layout inferred from the 0xA0 allocation and paired quadword stores. */
typedef struct {
    const void *vtable;
    u8 pad[12];
    s128 name[4];
    s32 type, index, id, unused;
    s128 row[4];
} Item;

typedef struct {
    void **start, **end, **limit;
} List;

void *_Znwj(u32);
void func_0051F0AC(List *, void **, void *const *);

extern u8 D_006AF8A0[];

s32 func_002859A4(List **owner, s32 id, const s128 *first, const s128 *other, const s128 *rows)
{
    void *item;
    /* matching device: preserve the second name in s2 through allocation. */
    register const s128 *second asm("s2") = other;
    List *list = *owner;
    Item *p = _Znwj(sizeof(Item));

    s128 name0 = first[0];
    /* matching device: -fno-strict-aliasing and the dependency keep the first two loads together. */
    s128 row0 = rows[0];
    asm("" : "+r"(row0) : "r"(name0));
    p->name[0] = name0;
    p->row[0] = row0;
    p->id = id;

    s128 name1 = first[1];
    /* matching device: alternate the name and row registers at the second pair. */
    register s128 row1 asm("t7") = rows[1];
    p->name[1] = name1;
    p->row[1] = row1;
    item = p;

    s128 name2 = second[0];
    s128 row2 = rows[2];
    p->name[2] = name2;
    p->row[2] = row2;

    s128 name3 = second[1];
    /* matching device: finish both loads with the last matrix row in t6. */
    register s128 row3 asm("t6") = rows[3];
    p->name[3] = name3;
    p->row[3] = row3;
    p->type = 0;
    p->index = -1;

    void **end = list->end;
    void **next = (void **)((u32)end + sizeof(*end));
    /* matching device: form the next cursor before publishing the table pointer. */
    asm("" : "+r"(p) : "r"(next));
    p->vtable = D_006AF8A0;
    void **limit = list->limit;
    /* matching device: reserve a1 for the original cursor in the branch delay slot. */
    asm("" : "+r"(limit) : : "a1");
    if (end != limit) {
        if (end)
            *end = p;
        list->end = next;
    } else {
        func_0051F0AC(list, end, &item);
    }
    return (list->end - list->start) - 1;
}
