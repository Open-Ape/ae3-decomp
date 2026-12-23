struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void func_00627128(String *s, const char *str, Alloc *a);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(String *s);
String *func_001EF5C8(void *p, String *s);
}
static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}
struct Obj { char pad[8]; void *unk8; };

extern "C" void func_001EF664(Obj *self, const char *str)
{
    String s;
    Alloc a;
    func_00627128(&s, str, &a);
    func_001EF5C8(self->unk8, &s);
    destroy(&s, &a);
}
