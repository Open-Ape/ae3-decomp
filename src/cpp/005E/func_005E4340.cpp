#include "common.h"

/* Inferred from the pointer range, event tests and two 32-byte name buffers. */
struct Name { u128 lo, hi; };
struct List { void **start, **end; };
struct Object {
    u8 pad[0x16C];
    List items;
    u8 pad174[0x34];
    u8 event[1];
};

extern "C" {
extern const char D_00719130[], D_00719140[];
s32 func_0037E060(void *, const char *);
void func_005E4478(List *, u32);
void func_0035AB88(Name *, const char *);
void func_0037EE78(void *, const Name &);

void func_005E4340(Object *self)
{
    Name secondName, firstName;
    const char *one = D_00719130;
    const char *two;
    const char *first;
    const char *second;
    u32 i, j;
    if (!func_0037E060(self->event, one))
        goto other;
    first = one;
    i = 0;
check:
    if (i < (u32)(self->items.end - self->items.start))
        goto body;
done:
    /* matching device: keep the shared exit before the two loop bodies. */
    __asm__ volatile("");
    return;
body:
    {
        Name *slot = &firstName;
        func_005E4478(&self->items, i);
        /* matching device: form the name address in the call delay slot. */
        __asm__ volatile("" : : "r"(slot));
        /* matching device: use byte offsets in both loops to keep the base in t7. */
        void *item = *(void **)((u8 *)self->items.start + (i++ << 2));
        func_0035AB88(slot, first);
        func_0037EE78(item, *slot);
    }
    goto check;
other:
    two = D_00719140;
    if (!func_0037E060(self->event, two))
        goto done;
    second = two;
    j = 0;
check2:
    if (j >= (u32)(self->items.end - self->items.start))
        goto done;
    func_005E4478(&self->items, j);
    void *item = *(void **)((u8 *)self->items.start + (j++ << 2));
    func_0035AB88(&secondName, second);
    func_0037EE78(item, secondName);
    goto check2;
}
}
