// soundFilter_addWaterStarts: map[std::string(D_00714AE8)] = true (operator[] inlined), then map[std::string(D_00714B00)] = true
// through the out-of-line operator[] (map_get_StringBool) on the std::map<std::string, bool> D_00698188.
// tree_lowerBound_StringBool = lower_bound, tree_insertNear_StringBool = insert_unique(hint, v); tree_copyIterator_StringBool = the iterator copy ctor that
// was left out of line for the by-value hint (TIter, config/cpp_symbols.txt); string_constructCopy = string copy
// ctor, pair_destruct_StringBool = ~pair.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { size_t len, cap; s32 ref; };
struct String;

extern "C" {
extern char D_00714AE8[];
extern char D_00714B00[];
s32 memcmp(const void *a, const void *b, size_t n) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *d, const String *s) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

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
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    s32 compare(const String &str) const
    {
        size_t size = this->size();
        size_t osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
} __attribute__((aligned(16)));

struct Key { char *p; };
static inline bool operator<(const String &a, const Key &b) { return a.compare((const String &)b) < 0; }

struct Node { s32 color; Node *parent, *left, *right; Key key; bool val; };
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Map;
struct TIter { Node *node; TIter(const TIter &o) throw(); };
extern "C" {
void tree_lowerBound_StringBool(Iter *ret, Map *m, const String *k) throw();
Iter tree_insertNear_StringBool(Map *m, struct TIter pos, const struct Pair &v) throw();
void pair_destruct_StringBool(struct Pair *p) throw();
bool *map_get_StringBool(Map *m, const String *k) throw();
}

struct Pair {
    Key first;
    bool second;
    Pair(const String &k, const bool &v) { string_constructCopy((String *)&first, &k); second = v; }
    ~Pair() { pair_destruct_StringBool(this); }
};


struct Tree {
    Node *header;
    size_t count;
    Iter insert_unique(const TIter &pos, const Pair &v) { return tree_insertNear_StringBool((Map *)this, pos, v); }
};

struct Map {
    Tree t;
    Iter end() { return Iter(t.header); }
    Iter lower_bound(const String &k) { Iter r; tree_lowerBound_StringBool(&r, this, &k); return r; }
    Iter insert(Iter pos, const Pair &v) { return t.insert_unique(*(TIter *)&pos, v); }
};

extern "C" Map D_00698188;

static inline bool &index(const String &k)
{
    Iter i = D_00698188.lower_bound(k);
    bool ok;
    if ((ok = (i == D_00698188.end() || k < i.node->key)))
        i = D_00698188.insert(i, Pair(k, bool()));
    return i.node->val;
}

static inline bool &index2(const String &k) { return *map_get_StringBool(&D_00698188, &k); }

extern "C" void soundFilter_addWaterStarts(void)
{
    index(String(D_00714AE8)) = true;
    index2(String(D_00714B00)) = true;
}
