// Fills the global vector<string> D_00698178 with four C strings (GCC 3.2 libstdc++ shape): the first push_back is
// inlined, the other three call the out-of-line vector<string>::push_back (vector_pushBack_String).
// string_constructWithCString = string(const char *, const allocator &), string_constructCopy = string copy ctor,
// _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs = vector<string>::_M_insert_aux, string_Rep_M_dispose = _Rep::_M_dispose, allocator_destruct_Char = ~allocator,
// allocator_destruct_base_Char = ~_Alloc_hider. Each string is declared at function scope (four distinct stack slots, as in
// retail) and its constructor allocator lives in a block that also covers the destroy, so the two allocator
// temporaries alternate between two slots like retail.
struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct Str { char *p; };
struct String { char *p; } __attribute__((aligned(16)));
struct Vec { Str *start; Str *finish; Str *eos; };
extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(Str *d, const String *s) throw();
void _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(Vec *vec, Str *pos, const String *s) throw();
void vector_pushBack_String(Vec *vec, const String *s) throw();
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
extern Vec D_00698178;
extern const char D_00714AB8[];
extern const char D_00714AC8[];
extern const char D_00714AD8[];
extern const char D_00714AE0[];
}

static inline void destroy(String *s)
{
    Alloc a;
    string_Rep_M_dispose((Rep *)s->p - 1, &a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(s);
}

extern "C" void mgsVoices_addPrefixes(void)
{
    String s0;
    {
        Alloc a;
        string_constructWithCString(&s0, D_00714AB8, &a);
        if (D_00698178.finish != D_00698178.eos) {
            if (D_00698178.finish) string_constructCopy(D_00698178.finish, &s0);
            ++D_00698178.finish;
        } else {
            _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(&D_00698178, D_00698178.finish, &s0);
        }
        destroy(&s0);
    }
    String s1;
    {
        Alloc a;
        string_constructWithCString(&s1, D_00714AC8, &a);
        vector_pushBack_String(&D_00698178, &s1);
        destroy(&s1);
    }
    String s2;
    {
        Alloc a;
        string_constructWithCString(&s2, D_00714AD8, &a);
        vector_pushBack_String(&D_00698178, &s2);
        destroy(&s2);
    }
    String s3;
    {
        Alloc a;
        string_constructWithCString(&s3, D_00714AE0, &a);
        vector_pushBack_String(&D_00698178, &s3);
        destroy(&s3);
    }
}
