#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { u128 a, b; };
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

struct Entry { s32 f0, f4, off; };

struct Node;
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Map {
    Node *header;
};

extern "C" {
extern Map D_007406DC;
Name Octaword_fromText(const char *s) throw();
s32 func_002BB1AC(const char *s) throw();
void func_00627128(String *s, const char *str, Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
Iter func_005419EC(Map *m, const String &k) throw();
Entry *&func_0054204C(Map *m, const String &k) throw();
}

struct String {
    char *p;
    String(const char *s) { Alloc a; func_00627128(this, s, &a); }
    ~String() { Alloc a; func_00626D48((Rep *)p - 1, &a); func_00626C70(&a); func_00626C68(this); }
} __attribute__((aligned(16)));

static inline Iter find(Map *m, const String &k) { return func_005419EC(m, k); }
static inline Iter end(Map *m) { return Iter(m->header); }

extern "C" Name func_002BB3BC(char *x, const char *s, Name def)
{
    Iter it;
    String key(s);
    it = find(&D_007406DC, key);
    if (!(it == end(&D_007406DC))) {
        char *obj = x + func_0054204C(&D_007406DC, key)->off;
        Name tmp = Octaword_fromText(obj);
        if (func_002BB1AC(obj))
            return def;
        return tmp;
    }
    return def;
}
