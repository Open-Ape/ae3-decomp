// textFiles_makeFortuneNames: one-time fill of a global std::vector<std::string> with six names
// (GCC 3.2 libstdc++ shape; the first push_back is inlined, the rest call vector_pushBack_String).
#include "common.h"

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct Str { char *p; };
struct String { char *p; } __attribute__((aligned(16)));
struct Vec { Str *start; Str *finish; Str *eos; };

extern "C" {
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_constructCopy(Str *d, const String *s) throw();
void _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(Vec *v, Str *pos, const String *s) throw();
void vector_pushBack_String(Vec *v, const String *s) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
extern u8 D_0063F93C;
extern Vec D_0073A0A8;
extern char D_006DBC68[];
extern char D_006DBC78[];
extern char D_006DBC88[];
extern char D_006DBC98[];
extern char D_006DBCA8[];
extern char D_006DBCB8[];
extern char D_006DBCD0[];
}

static inline void destroy(String *s)
{
    Alloc a;
    string_Rep_M_dispose((Rep *)s->p - 1, &a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(s);
}

static inline void push(const char *str)
{
    String s;
    Alloc a;
    string_constructWithCString(&s, str, &a);
    vector_pushBack_String(&D_0073A0A8, &s);
    destroy(&s);
}

extern "C" void textFiles_makeFortuneNames(void)
{
    if (D_0063F93C == 0) {
        {
            String s;
            Alloc a;
            string_constructWithCString(&s, D_006DBC68, &a);
            Vec *v = &D_0073A0A8;
            if (v->finish != v->eos) {
                if (v->finish) string_constructCopy(v->finish, &s);
                ++v->finish;
            } else {
                _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(v, v->finish, &s);
            }
            destroy(&s);
        }
        push(D_006DBC78);
        push(D_006DBC88);
        push(D_006DBC98);
        push(D_006DBCA8);
        push(D_006DBCB8);
        push(D_006DBCD0);
        D_0063F93C = 1;
    }
}
