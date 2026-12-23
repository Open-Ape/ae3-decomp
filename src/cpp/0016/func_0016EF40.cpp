// Holder->obj->set(std::string(str)) (GCC 3.2 libstdc++ shape, placeholder names).
// func_00627128 = string(const char *, const allocator &), func_00626D48 = _Rep::_M_dispose,
// func_00626C70 = ~allocator, func_00626C68 = ~_Alloc_hider.
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void func_00627128(String *s, const char *str, Alloc *a);
void *func_00627718(void *obj, String *s);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(String *s);
}

struct Holder { void *obj; };

extern "C" void func_0016EF40(Holder *h, const char *str)
{
    void *o = h->obj;
    String s;
    Alloc a;
    func_00627128(&s, str, &a);
    func_00627718(o, &s);
    {
        Alloc a2;
        func_00626D48((Rep *)s.p - 1, &a2);
        func_00626C70(&a2);
        func_00626C68(&s);
    }
}
