// Looks up D_00745168 + key in the global std::map<std::string, Entry *> D_00745158 and returns the Name built
// from the entry's string (Octaword_fromText), or from def when the key is missing.
// func_0049BF08 = operator+(const string &, const string &), func_005E6408 = map::find,
// func_005E69A8 = map::operator[], func_00626FB0 = string copy ctor, D_0072BFB4 = string terminal (c_str).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
extern char D_0072BFB4;
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
Name Octaword_fromText(const char *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &o) { func_00626FB0(this, &o); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    const char *c_str() const { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

extern "C" String func_0049BF08(const String &a, const String &b) throw();
inline String operator+(const String &a, const String &b) { return func_0049BF08(a, b); }

typedef String String4 __attribute__((aligned(4)));
struct Entry {
    s32 pad[3];
    String4 name;
};

struct Node;
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }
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

extern "C" Name func_0037BDC8(const char *key, const char *def)
{
    String k = D_00745168 + String(key);
    if (D_00745158.find(k) != D_00745158.end()) {
        String s(D_00745158[k]->name);
        return Octaword_fromText(s.c_str());
    }
    return Octaword_fromText(def);
}
