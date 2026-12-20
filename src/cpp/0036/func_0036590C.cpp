#include "common.h"

/* The allocator lifetime and string representation follow the constructor
 * and release calls. Each temporary is aligned to a quadword. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap; s32 ref; };
struct String;

extern "C" {
void func_00627128(String *, const char *, const Alloc *) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
String &func_00627718(String *, const String &) throw();
extern char D_0072BFB4;
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48(rep(), &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return (Rep *)p - 1; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[rep()->len] = zero;
        return p;
    }
    String &operator=(const String &s) { return func_00627718(this, s); }
} __attribute__((aligned(16)));

String operator+(const String &, const String &) throw() __asm__("func_0049BF08");

/* Partial map and entry layouts inferred from the lookup and activation calls. */
struct Entry {
    String name;
    bool active;
};
struct Iter {
    void *node;
    Iter(void *n) : node(n) {}
    Iter(const Iter &i) : node(i.node) {}
};
struct Map {
    void *header;
    Iter end() { return Iter(header); }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

extern "C" {
extern s32 D_00649910;
extern char D_00714990[], D_00714998[], D_007149A0[];
extern void *D_00697D4C;
extern Map D_00744D38;
extern String D_00744D60;
Iter func_005B6C00(Map *, const String &) throw();
Entry *&func_005B71DC(Map *, const String &) throw();
void func_0035B9D4(void *, const char *) throw();
void func_005B70AC(Entry *, s32, s32) throw();

void func_0036590C(const char *stem)
{
    String key = String(stem) + String(D_00714990);
    if (D_00649910 == 0)
        key = key + String(D_00714998);
    else if (D_00649910 == 1)
        key = key + String(D_007149A0);

    if (func_005B6C00(&D_00744D38, key) != D_00744D38.end()) {
        if (D_00744D60.rep()->len != 0) {
            Entry *old = func_005B71DC(&D_00744D38, D_00744D60);
            old->active = false;
            func_0035B9D4(D_00697D4C, old->name.c_str());
        }
        func_005B70AC(func_005B71DC(&D_00744D38, key), 1, 1);
        D_00744D60 = key;
    }
}
}
