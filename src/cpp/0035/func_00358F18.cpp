// Holder->obj->names.push_back(std::string(str)) (GCC 3.2 libstdc++ shape, placeholder names).
// func_00627128 = string(const char *, const allocator &), func_00626FB0 = string copy ctor,
// func_0049FEAC = vector<string>::_M_insert_aux, func_00626D48 = _Rep::_M_dispose,
// func_00626C70 = ~allocator, func_00626C68 = ~_Alloc_hider.
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct Str { char *p; };
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void func_00627128(String *s, const char *str, Alloc *a);
void func_00626FB0(Str *d, const String *s);
void func_0049FEAC(void *vec, Str *pos, const String *s);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(String *s);
}

struct Vec { Str *start; Str *finish; Str *eos; };
struct Obj { char pad[0x120]; Vec names; };
struct Holder { char pad[8]; Obj *obj; };



extern "C" void func_00358F18(Holder *h, const char *str)
{
    Obj *o = h->obj;
    String s;
    Alloc a;
    func_00627128(&s, str, &a);
    if (o->names.finish != o->names.eos) {
        if (o->names.finish) func_00626FB0(o->names.finish, &s);
        ++o->names.finish;
    } else {
        func_0049FEAC(&o->names, o->names.finish, &s);
    }
    {
        Alloc a2;
        func_00626D48((Rep *)s.p - 1, &a2);
        func_00626C70(&a2);
        func_00626C68(&s);
    }
}
