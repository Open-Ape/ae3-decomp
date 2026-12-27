// Holder->obj->names.push_back(std::string(str)) (GCC 3.2 libstdc++ shape, placeholder names).
// string_constructWithCString = string(const char *, const allocator &), string_constructCopy = string copy ctor,
// _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs = vector<string>::_M_insert_aux, string_Rep_M_dispose = _Rep::_M_dispose,
// allocator_destruct_Char = ~allocator, allocator_destruct_base_Char = ~_Alloc_hider.
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct Str { char *p; };
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void string_constructWithCString(String *s, const char *str, Alloc *a);
void string_constructCopy(Str *d, const String *s);
void _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(void *vec, Str *pos, const String *s);
void string_Rep_M_dispose(Rep *r, Alloc *a);
void allocator_destruct_Char(Alloc *a);
void allocator_destruct_base_Char(String *s);
}

struct Vec { Str *start; Str *finish; Str *eos; };
struct Obj { char pad[0x120]; Vec names; };
struct Holder { char pad[8]; Obj *obj; };



extern "C" void RemoteConsole_addLogText(Holder *h, const char *str)
{
    Obj *o = h->obj;
    String s;
    Alloc a;
    string_constructWithCString(&s, str, &a);
    if (o->names.finish != o->names.eos) {
        if (o->names.finish) string_constructCopy(o->names.finish, &s);
        ++o->names.finish;
    } else {
        _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(&o->names, o->names.finish, &s);
    }
    {
        Alloc a2;
        string_Rep_M_dispose((Rep *)s.p - 1, &a2);
        allocator_destruct_Char(&a2);
        allocator_destruct_base_Char(&s);
    }
}
