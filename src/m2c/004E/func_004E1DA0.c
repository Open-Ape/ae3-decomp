#include "common.h"

typedef struct Rep { s32 length; s32 capacity; s32 refcount; } Rep;
typedef struct String { char *p; } String;
typedef struct Alloc { char pad; } __attribute__((aligned(16))) Alloc;

extern Rep D_00772900;
extern char D_006E34D0[];
void func_00626C70(Alloc *a);
s32 func_00626C88(String *s);
s32 func_004159F8(const char *msg);
s32 func_0042A438(s32 c);
s32 func_0042EEC0(s32 c);
s32 func_00627A78(String *s, char *i1, char *i2, u32 n, char c);

static inline u32 str_size(String *s) { return ((Rep *)s->p - 1)->length; }

static inline char str_at(String *s, u32 i)
{
    if (!(i < str_size(s))) func_004159F8(D_006E34D0);
    func_00626C88(s);
    return s->p[i];
}

static inline void push_back(String *s, char c)
{
    func_00627A78(s, s->p + str_size(s), s->p + str_size(s), 1, c);
}

String *func_004E1DA0(String *out, void *self, String *in)
{
    u32 i;
    {
        Alloc a;
        Rep *r = &D_00772900;
        out->p = (char *)(r + 1);
        r->refcount++;
        func_00626C70(&a);
    }
    for (i = 0; i < str_size(in); i++) {
        if (func_0042A438(str_at(in, i)))
            push_back(out, func_0042EEC0(str_at(in, i)));
        else
            push_back(out, str_at(in, i));
    }
    return out;
}
