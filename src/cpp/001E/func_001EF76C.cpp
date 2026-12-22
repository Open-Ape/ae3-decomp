// func_001EF76C: looks up a key in self; if it is not there yet, creates a new entry object (vtable D_006AD7F0),
// inserts it, and initialises it from the given COW std::string. Returns the found or inserted entry.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));

extern "C" {
void *func_0041B800(size_t n) throw();
void *func_001EF938(void *, void *) throw();
void *func_003705AC(void) throw();
void func_001EF084(void *p, void *q) throw();
void *func_001EF4CC(void *self, void *p) throw();
void *func_003704E8(void *p) throw();
void func_001EF664(void *p, const char *str) throw();
extern char D_0072BFB4;
extern void *D_006AD7F0[];
}

struct Entry {
    void *vtbl;
    s32 pad[4];
    static void *operator new(size_t n) { return func_0041B800(n); }
    Entry(void *q) { func_001EF084(this, q); vtbl = D_006AD7F0; }
};

static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->len] = D_0072BFB4; return s->p; }

extern "C" void *func_001EF76C(void *self, String *s)
{
    void *it = func_001EF938(self, s);
    if (it != func_003705AC()) {
        return it;
    }
    Entry *e = new Entry(func_003705AC());
    void *r = func_001EF4CC(self, e);
    const char *str = c_str(s);
    func_001EF664(func_003704E8(r), str);
    return r;
}
