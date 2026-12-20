#include "common.h"

/* Group and entry strides are inferred from the two index calculations. */
struct Name { u128 a, b; Name() : a(0), b(0) {} };
struct Entry { u8 data[0x70]; };
struct Group { u8 pad[0x20]; Entry *entries; int count; u8 tail[0x18]; };
struct Cursor { int delay, group, index; };

extern "C" {
extern Group *D_00691FD8;
extern int D_00691FDC;
void func_004D8464();
void *func_0020C3F8(Entry *, const Name &);
void func_00270DA8();
void func_00203660();
void *func_0020C378(Entry *, const Name &);
void *func_0015958C();

void *func_004D833C(Cursor *p)
{
    void *result = 0;
    /* matching device: restrict the initial result to the no-call path. */
    asm("" : "+r"(result));
    if (p->delay <= 0)
        return result;
    if (--p->delay > 0) {
        func_004D8464();
        return 0;
    }

    ++p->index;
    Group *group = &D_00691FD8[p->group];
    if (p->index < group->count) {
        Entry *entry = &group->entries[p->index];
        p->delay = 120;
        u128 zero;
        /* matching device: clear the name after updating the delay. */
        asm("por %0,$0,$0" : "=r"(zero) : "m"(p->delay));
        Name name;
        name.a = name.b = zero;
        result = func_0020C3F8(entry, name);
    } else {
        func_00270DA8();
        if (++p->group < D_00691FDC) {
            p->delay = 120;
            p->index = 0;
            Entry *entry = ((Group *)((u8 *)D_00691FD8 + ((u32)p->group << 6)))->entries;
            func_00203660();
            result = func_0020C378(entry, Name());
        } else {
            func_00203660();
            result = func_0015958C();
        }
    }
    return result;
}
}
