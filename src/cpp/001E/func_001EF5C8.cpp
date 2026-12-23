struct Rep { int length; int capacity; int refcount; };
struct String { char *p; };
struct Inner { char pad[0xC]; int fC; };
struct Obj { int f0; String name; int f8; Inner *fC; };
extern "C" {
extern char D_0072BFB4;
int func_001EEE34(void) throw();
int func_001EF898(Inner *p, const char *s) throw();
int func_003704E8(int) throw();
int func_001EFDB4(int, int) throw();
String *func_00627718(String *d, const String *s) throw();
}
static inline const char *c_str(const String *s) { s->p[((Rep *)s->p - 1)->length] = D_0072BFB4; return s->p; }

extern "C" String *func_001EF5C8(Obj *self, String *s)
{
    if (func_001EEE34() == self->fC->fC) {
        /* matching device: the local reference keeps the last call from becoming a tail jump. */
        String *const &r = func_00627718(&self->name, s);
        return r;
    }
    if (!func_001EF898(self->fC, c_str(s))) {
        func_001EFDB4(func_003704E8(func_001EEE34()), 0);
    }
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    String *const &r = func_00627718(&self->name, s);
    return r;
}
