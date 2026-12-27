// remoteConsole_joinLogTexts: rebuilds the joined std::string at +0x12C of the current object: deletes the old one, allocates an
// empty one and appends every string of the std::vector<std::string> at +0x120 to it; returns the new string.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
struct Rep;
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(void *a) throw();
extern "C" void *operator_new(size_t n) throw();
extern "C" void operator_delete(void *p) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    void dispose(const Alloc &a) { string_Rep_M_dispose(this, a); }
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider {
    char *p;
    Hider(char *d, const Alloc &) : p(d) {}
    ~Hider() { allocator_destruct_base_Char(this); }
};
struct Str;
extern "C" Str *string_append(Str *a, const Str &b) throw();
struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    ~Str() { rep()->dispose(get_allocator()); }
    Str &operator+=(const Str &o) { string_append(this, o); return *this; }
    static void *operator new(size_t n) { return operator_new(n); }
    static void operator delete(void *p) { operator_delete(p); }
};

struct Obj {
    u8 pad[0x120];
    Str *start, *finish, *eos;
    Str *joined;
};
struct Mgr {
    s32 pad[2];
    Obj *obj;
};
extern "C" Mgr *D_00697D28;

// The exit test is an inline with its own branch, so GCC does not copy it in front of the loop (as retail).
static inline bool more(Str *it) { if (it == D_00697D28->obj->finish) return false; return true; }
extern "C" Str *remoteConsole_joinLogTexts(void)
{
    if (D_00697D28->obj->joined) {
        delete D_00697D28->obj->joined;
        D_00697D28->obj->joined = 0;
    }
    D_00697D28->obj->joined = new Str;
    for (Str *it = D_00697D28->obj->start; more(it); it++)
        *D_00697D28->obj->joined += *it;
    return D_00697D28->obj->joined;
}
