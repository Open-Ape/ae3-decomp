// func_0016D8EC: tries every search directory: builds directory + name + D_006CE108 and passes it with the packed
// name to virtual slot 3, until that succeeds (or reports 0x8064). Returns 0, or 0x8000 when no directory is left.
// func_0016F0CC = rewind, func_0016F0D8 = next directory, func_00627600 = string::append.
#include "common.h"

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;
extern "C" {
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00626D48(Rep *r, const Alloc *a) throw();
void func_00627FC0(Rep *r, const Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    u32 len, cap;
    s32 ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) func_00627FC0(this, a); }
};

extern "C" {
u32 strlen(const char *s) throw();
void func_00627600(String *s, const char *str, u32 n) throw();
extern const char D_0072BFB4;
extern const char D_006CE108[];
extern void *D_0063D56C;
void *func_0015FE84(void *) throw();
void func_0016F0CC(void *) throw();
const char *func_0016F0D8(void *) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        rep()->dispose(&a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    String &operator+=(const char *s) { func_00627600(this, s, strlen(s)); return *this; }
    const char *c_str() const { p[rep()->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };
extern "C" Name Octaword_fromText(const char *) throw();

struct Loader {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual s32 load(const char *path, const Name &name) throw();
};

extern "C" s32 func_0016D8EC(Loader *self, const char *name)
{
    void *dirs = func_0015FE84(D_0063D56C);
    func_0016F0CC(dirs);
    while (const char *dir = func_0016F0D8(dirs)) {
        String path(dir);
        path += name;
        path += D_006CE108;
        s32 result = self->load(path.c_str(), Octaword_fromText(name));
        if (!(result & 0x8000) || result == 0x8064)
            return 0;
    }
    return 0x8000;
}
