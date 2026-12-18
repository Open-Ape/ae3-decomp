/* matching device: -fno-strict-aliasing and --param max-pending-list-length=9
 * interleave the name and matrix copies in pairs. */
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
void func_0051FCC0(List *, void *const *);
/* matching device: keep the vtable address calculation beside the final stores. */
extern u8 D_006AF860[] __attribute__((weak));

s32 func_00285B68(List **owner, s32 id, const s128 *first, const s128 *other, const s128 *rows)
{
    void *item;
    /* matching device: preserve the second name in s3 through allocation. */
    register const s128 *second asm("s3") = other;
    List *list = *owner;
    Item *p = _Znwj(sizeof(Item));

    s128 name0 = first[0];
    /* matching device: load the first matrix row into t6. */
    register s128 row0 asm("t6") = rows[0];
    /* matching device: issue both reads before either write. */
    asm("" : "+r"(row0) : "r"(name0));
    p->name[0] = name0;
    p->row[0] = row0;
    /* matching device: delay the ID write until the first pair is stored. */
    asm("" : "+r"(p) : "r"(row0));
    p->id = id;

    s128 name1 = first[1];
    /* matching device: alternate the destination registers for the second pair. */
    register s128 row1 asm("t7") = rows[1];
    p->name[1] = name1;
    p->row[1] = row1;
    item = p;
    /* matching device: save the pointer slot between the two name copies. */
    asm("" : "+m"(item));

    /* matching device: reuse t7 for the second name. */
    register s128 name2 asm("t7") = second[0];
    s128 row2 = rows[2];
    p->name[2] = name2;
    p->row[2] = row2;

    s128 name3 = second[1];
    /* matching device: load the final matrix row into t6. */
    register s128 row3 asm("t6") = rows[3];
    /* matching device: finish the last two loads before updating the header. */
    asm("" : "+r"(row3) : "r"(name3));
    p->name[3] = name3;
    p->row[3] = row3;
    p->type = 2;
    p->index = -1;
    p->vtable = D_006AF860;
    func_0051FCC0(list, &item);
    return (list->end - list->start) - 1;
}
