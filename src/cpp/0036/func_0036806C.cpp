#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern const Name D_00714EB0, D_00714ED0, D_00714EF0, D_00714F10, D_00714F30;
extern char D_00714F50[];
extern const char D_0072BFB4;
s32 func_004159F8(const char *) throw();
Name Octaword_fromText(const char *s) throw();
}

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct Str;
extern "C" {
void func_00627128(Str *s, const char *str, const Alloc *a) throw();
void func_00626FB0(Str *a, const Str *b) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(Str *s) throw();
}
static inline void assign(char &c1, const char &c2) { c1 = c2; }
struct Str {
    char *p;
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    Str(const Str &o) { func_00626FB0(this, &o); }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const { u32 n = size(); assign(p[n], D_0072BFB4); return p; }
    ~Str()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
};

extern "C" void func_004C59CC(Str *a, Str *b, s32 c) throw();
extern "C" void func_004C5AFC(Str *a, s32 n) throw();

struct Vec {
    Str *start, *finish, *eos;
    int size() const { return finish - start; }
    Str &operator[](int n) { return start[n]; }
    ~Vec() { func_004C59CC(start, finish, 0); func_004C5AFC(start, eos - start); }
};

extern "C" Vec func_001F28C4(Str s, s32 c) throw();

struct Info { u8 pad[0x60]; char name[1]; };
struct Mgr;
extern "C" {
extern Mgr *D_006B3EB0;
extern s32 D_00697F10;
void *func_0041B800(s32) throw();
void func_00361AD4(Mgr *) throw();
void func_0035FE34(Mgr *) throw();
void *func_0035FAF8(Mgr *) throw();
Info *func_001BB508(void *, const Name &) throw();
}

extern "C" Name func_0036806C(s32 kind)
{
    Name n;
    if (kind == 0) n = D_00714EB0;
    else if (kind == 1) n = D_00714ED0;
    else if (kind == 2) n = D_00714EF0;
    else if (kind == 3) n = D_00714F10;
    else n = D_00714F30;
    if (D_006B3EB0 == 0) {
        Mgr *m = (Mgr *)func_0041B800(0x34);
        func_00361AD4(m);
        D_006B3EB0 = m;
    }
    if (D_00697F10 == 0)
        func_0035FE34(D_006B3EB0);
    Str s(func_001BB508(func_0035FAF8(D_006B3EB0), n)->name);
    Vec v = func_001F28C4(s, '.');
    if (v.size() == 0)
        func_004159F8(D_00714F50);
    return Octaword_fromText(v[0].c_str());
}
