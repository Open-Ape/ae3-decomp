#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
extern "C" void func_00626FB0(String *, const String &) throw();
extern "C" u8 D_0072BFB4;

extern "C" {
s32 func_0049BF08(s32, s32, s32) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

struct String {
    char *p;
    String(const String &s) { func_00626FB0(this, s); }
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &a, const String &b)
    {
        func_0049BF08((s32)this, (s32)&a, (s32)&b);
    }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

struct Entry { s32 pad[3]; };

struct Node;
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

struct Map;
extern "C" Iter func_005E6408(Map *m, const String &k) throw();
extern "C" Entry *&func_005E69A8(Map *m, const String &k) throw();
struct Map {
    Node *header;
    u32 count;
    Iter find(const String &k) { return func_005E6408(this, k); }
    Iter end() { return Iter(header); }
    Entry *&operator[](const String &k) { return func_005E69A8(this, k); }
};

extern "C" Map D_00745158;
extern "C" String D_00745168;


struct Name { s128 a, b; };
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" Name func_0037BF20(const char *key, const Name &fallback)
{
    Name local = fallback;
    String k(D_00745168, String(key));
    if (D_00745158.find(k) != D_00745158.end()) {
        String value(*(const String *)((char *)D_00745158[k] + 12));
        value.p[((Rep *)value.p)[-1].len] = D_0072BFB4;
        return Octaword_fromText(value.p);
    }
    return local;
}
