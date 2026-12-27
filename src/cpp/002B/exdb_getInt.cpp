#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct Str;
extern "C" void string_constructWithCString(Str *s, const char *str, const Alloc *a) throw();
extern "C" void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(Str *s) throw();

struct Str {
    char *p;
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~Str()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

struct Info { s32 a, b, offset; };

struct Node;
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

struct Tree;
extern "C" Iter tree_find_ExdbColumn(Tree *t, const Str &k) throw();
struct Tree {
    Node *header;
    Iter find(const Str &k) { return tree_find_ExdbColumn(this, k); }
    Iter end() { return Iter(header); }
};
struct Map;
extern "C" Info *&map_get_ExdbColumn(Map *m, const Str &k) throw();
struct Map {
    Tree t;
    Iter find(const Str &k) { return t.find(k); }
    Iter end() { return t.end(); }
    Info *&operator[](const Str &k) { return map_get_ExdbColumn(this, k); }
};

extern "C" Map D_007406DC;
extern "C" s32 exdb_isEmptyNumber(s32 *p) throw();

/* Returns a whole number from a row of the open exdb file by the name of its column, or the given default if column or
 * value is missing. */
extern "C" s32 exdb_getInt(u8 *self, const char *name, s32 def)
{
    Iter it;
    Str s(name);
    it = D_007406DC.find(s);
    if (it != D_007406DC.end()) {
        s32 *p = (s32 *)(self + D_007406DC[s]->offset);
        if (exdb_isEmptyNumber(p))
            return def;
        return *p;
    }
    return def;
}
