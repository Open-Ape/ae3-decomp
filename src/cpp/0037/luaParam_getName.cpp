// Looks up D_00745168 + key in the global std::map<std::string, Entry *> D_00745158 and returns the Name built
// from the entry's string (Octaword_fromText), or from def when the key is missing.
// string_concat = operator+(const string &, const string &), tree_find_LuaParam = map::find,
// map_get_LuaParam = map::operator[], string_constructCopy = string copy ctor, D_0072BFB4 = string terminal (c_str).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
extern char D_0072BFB4;
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *d, const String *s) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
Name Octaword_fromText(const char *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    String(const String &o) { string_constructCopy(this, &o); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    const char *c_str() const { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

extern "C" String string_concat(const String &a, const String &b) throw();
inline String operator+(const String &a, const String &b) { return string_concat(a, b); }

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
extern "C" Iter tree_find_LuaParam(Map *m, const String &k) throw();
extern "C" Entry *&map_get_LuaParam(Map *m, const String &k) throw();
struct Map {
    Node *header;
    u32 count;
    Iter find(const String &k) { return tree_find_LuaParam(this, k); }
    Iter end() { return Iter(header); }
    Entry *&operator[](const String &k) { return map_get_LuaParam(this, k); }
};

extern "C" Map D_00745158;
extern "C" String D_00745168;

extern "C" Name luaParam_getName(const char *key, const char *def)
{
    String k = D_00745168 + String(key);
    if (D_00745158.find(k) != D_00745158.end()) {
        String s(D_00745158[k]->name);
        return Octaword_fromText(s.c_str());
    }
    return Octaword_fromText(def);
}
