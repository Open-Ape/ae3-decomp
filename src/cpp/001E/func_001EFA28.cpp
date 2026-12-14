// func_001EF82C: builds a std::string from a C string and passes it to func_001EF76C, returning its result.
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void func_00627128(String *s, const char *str, Alloc *a);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(String *s);
int func_001EF76C(void *self, String *s);
}
static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}
extern "C" void *func_001EF938(void *self, const String *s);


extern "C" int func_001EFA28(void *self, const char *str)
{
    String s;
    Alloc a;
    func_00627128(&s, str, &a);
    int r = (int)func_001EF938(self, &s);
    destroy(&s, &a);
    return r;
}
