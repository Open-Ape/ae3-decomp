#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
extern "C" void string_constructCopy(String *, const String &) throw();
extern "C" u8 D_0072BFB4;

extern "C" {
s32 string_concat(s32, s32, s32) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}

struct String {
    char *p;
    String(const String &s) { string_constructCopy(this, s); }
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    String(const String &a, const String &b)
    {
        string_concat((s32)this, (s32)&a, (s32)&b);
    }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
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


struct Name { s128 a, b; };
extern "C" Name Octaword_fromText(const char *) throw();
/* Reads a text that the level script has set, as a name; the fallback is given as name. */
extern "C" Name luaParam_getNameOrGivenName(const char *key, const Name &fallback)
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
