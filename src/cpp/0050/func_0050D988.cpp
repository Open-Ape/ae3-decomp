#include "common.h"

struct Name { u128 a, b; Name() {} Name(const char *) throw(); };
struct Attr { void *src; s32 index; };
struct Entry { Name name; s32 value, key, id; };
struct State { u8 pad[16]; Name a, b; u8 entries[12]; };

extern "C" {
extern char D_006EBC90[], D_006EBC98[], D_006EBCA0[], D_006EBCA8[], D_006EBCB0[], D_006EBCB8[];
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
s32 func_004FDD54(Attr *, const char *);
s32 func_0050E110(State *, const char *);
s32 func_0050E1F8(State *, const char *);
void func_0050DCB0(void *, const Entry &);
}

extern "C" void func_0050D988(State *s, const char *tag, void *src)
{
    Attr attr;
    attr.src = src;
    attr.index = -1;
    if (!strcmp(tag, D_006EBC90)) {
        s->a = Name((const char *)func_004FDD54(&attr, D_006EBC98));
    } else if (!strcmp(tag, D_006EBCA0)) {
        s->b = Name((const char *)func_004FDD54(&attr, D_006EBC98));
    } else if (!strcmp(tag, D_006EBCA8)) {
        s32 value = atoi((const char *)func_004FDD54(&attr, D_006EBCB0));
        s32 key = func_0050E110(s, (const char *)func_004FDD54(&attr, D_006EBCB8));
        s32 id = func_0050E1F8(s, (const char *)func_004FDD54(&attr, D_006EBCA0));
        Entry e;
        e.name = s->b;
        e.value = value;
        e.key = key;
        e.id = id;
        func_0050DCB0(s->entries, e);
    }
}
