#include "common.h"
#include "name_compare.h"

struct Name { u128 a, b; };
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));

extern "C" {
extern char D_006DBC20[];
extern char D_006DBD48[];
extern char D_006DBD50[];
extern char D_006DBD20[];
extern char D_006DBD60[];
extern char D_006DBD70[];
Name Octaword_fromText(const char *s) throw();
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
s32 string_findCharsN(String *s, const char *str, s32 pos, s32 n) throw();
u32 strlen(const char *s) throw();
void textFiles_addCommon(void) throw();
void textFiles_addFortune(void) throw();
void textFiles_addMonkeyText(Name n, void *a, void *b) throw();
void textFiles_addMgsHint(void) throw();
void textFiles_addMgsCodec(Name n) throw();
void textFiles_addCinema(void) throw();
}

static inline bool operator==(const Name &x, const Name &y)
{
    return sameName(x.a, y.a) && sameName(x.b, y.b);
}

static inline s32 find(String *s, const char *str)
{
    return string_findCharsN(s, str, 0, strlen(str));
}

static inline void destroy(String *s, Alloc *a)
{
    string_Rep_M_dispose((Rep *)s->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

/* Makes a group of texts available by its name when a scene or area begins; only the monkey texts need data and size. */
extern "C" void textFiles_add(Name name, void *a1, void *a2)
{
    String s;
    Alloc a;
    string_constructWithCString(&s, (const char *)&name, &a);
    if (name == Octaword_fromText(D_006DBC20)) {
        textFiles_addCommon();
    } else if (name == Octaword_fromText(D_006DBD48)) {
        textFiles_addFortune();
    } else if (name == Octaword_fromText(D_006DBD50)) {
        if (a1) {
            textFiles_addMonkeyText(name, a1, a2);
        }
    } else if (name == Octaword_fromText(D_006DBD20)) {
        textFiles_addMgsHint();
    } else if (~find(&s, D_006DBD60)) {
        textFiles_addMgsCodec(Octaword_fromText(D_006DBD60));
    } else if (~find(&s, D_006DBD70)) {
        textFiles_addCinema();
    }
    destroy(&s, &a);
}
