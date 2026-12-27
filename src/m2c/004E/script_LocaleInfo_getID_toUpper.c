#include "common.h"

typedef struct Rep { s32 length; s32 capacity; s32 refcount; } Rep;
typedef struct String { char *p; } String;
typedef struct Alloc { char pad; } __attribute__((aligned(16))) Alloc;

extern Rep D_00772900;
extern char D_006E34D0[];
void allocator_destruct_Char(Alloc *a);
s32 string_M_leak(String *s);
s32 std_throw_out_of_range(const char *msg);
s32 islower(s32 c);
s32 toupper(s32 c);
s32 string_replaceRepeatedChar(String *s, char *i1, char *i2, u32 n, char c);

static inline u32 str_size(String *s) { return ((Rep *)s->p - 1)->length; }

static inline char str_at(String *s, u32 i)
{
    if (!(i < str_size(s))) std_throw_out_of_range(D_006E34D0);
    string_M_leak(s);
    return s->p[i];
}

static inline void push_back(String *s, char c)
{
    string_replaceRepeatedChar(s, s->p + str_size(s), s->p + str_size(s), 1, c);
}

/* Copy of a text in capital letters; used for the code of the language that the scripts ask for. */
String *script_LocaleInfo_getID_toUpper(String *out, void *self, String *in)
{
    u32 i;
    {
        Alloc a;
        Rep *r = &D_00772900;
        out->p = (char *)(r + 1);
        r->refcount++;
        allocator_destruct_Char(&a);
    }
    for (i = 0; i < str_size(in); i++) {
        if (islower(str_at(in, i)))
            push_back(out, toupper(str_at(in, i)));
        else
            push_back(out, str_at(in, i));
    }
    return out;
}
