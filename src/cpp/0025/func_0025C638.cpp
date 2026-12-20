#include "common.h"
#include "mmi.h"

/* Inferred from the name comparison, 48-byte stride and flag lookup. */
struct Name { u128 a, b; };
static inline bool eq(const Name &n, const Name &o)
{
    /* matching device: compare each pair of quadwords with the packed equality helper. */
    return EQ128(n.a, o.a) && EQ128(n.b, o.b);
}
struct Entry { Name name; s32 index; u8 pad24[12]; };
struct List { Entry *ptr; int count; };

extern "C" {
extern u8 D_00649910[];
extern s8 D_0072D450;
extern u8 D_0072D458[];
void func_0036D498(void *);
void func_0025D474();
int atexit(void (*)());
List *func_0036D6F4(void *, void *);
int func_0025C358();
int func_0050D7B8(Entry *, int, int);
}

struct Info { u8 pad[0x68]; void *key; };
extern "C" void *func_00290F68(s32);

extern "C" s32 func_0025C638(const Name *name)
{
    Info *info = static_cast<Info *>(func_00290F68((s32)name));
    u8 *flags = D_00649910;
    if (!D_0072D450) {
        func_0036D498(D_0072D458);
        D_0072D450 = 1;
        atexit(func_0025D474);
    }

    List *list = func_0036D6F4(D_0072D458, info->key);
    if (!list)
        return 0;

    /* matching device: keep the count in s1 across the filter call, even for an empty list. */
    register int count asm("s1") = 0;
    int filter = func_0025C358();
    for (int i = 0; i < list->count; ++i) {
        Entry *e = list->ptr + i;
        /* matching device: form the flag address with index before base. */
        if (eq(e->name, *name) && func_0050D7B8(e, filter, 0) &&
            ((u8 *)((u32)e->index + (u32)flags))[0xcc])
            ++count;
    }
    return count;
}
