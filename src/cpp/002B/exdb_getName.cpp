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
s32 exdb_isEmptyText(const char *s) throw();
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
Iter tree_find_ExdbColumn(Map *m, const String &k) throw();
Entry *&map_get_ExdbColumn(Map *m, const String &k) throw();
}

struct String {
    char *p;
    String(const char *s) { Alloc a; string_constructWithCString(this, s, &a); }
    ~String() { Alloc a; string_Rep_M_dispose((Rep *)p - 1, &a); allocator_destruct_Char(&a); allocator_destruct_base_Char(this); }
} __attribute__((aligned(16)));

static inline Iter find(Map *m, const String &k) { return tree_find_ExdbColumn(m, k); }
static inline Iter end(Map *m) { return Iter(m->header); }

/* Returns a text of up to 32 characters from a row of the open exdb file by the name of its column, or the given
 * default if it is missing. */
extern "C" Name exdb_getName(char *x, const char *s, Name def)
{
    Iter it;
    String key(s);
    it = find(&D_007406DC, key);
    if (!(it == end(&D_007406DC))) {
        char *obj = x + map_get_ExdbColumn(&D_007406DC, key)->off;
        Name tmp = Octaword_fromText(obj);
        if (exdb_isEmptyText(obj))
            return def;
        return tmp;
    }
    return def;
}
