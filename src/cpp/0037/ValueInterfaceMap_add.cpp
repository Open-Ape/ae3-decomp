// ValueInterfaceMap_add: stores the item in the owner's std::map<std::string, Item *> under the given name, or under a name
// made from a running serial number when there is none, and appends it to the owner's vector.
// tree_lowerBound_ValueInterface = lower_bound, tree_copyIterator_ValueInterface = the iterator copy ctor left out of line for the by-value hint,
// tree_insertNear_ValueInterface = insert_unique(hint, v), pair_destruct_ValueInterface = ~pair, map_get_ValueInterface = the out-of-line operator[],
// TrackList_insert = vector::_M_insert_aux.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;

extern "C" {
s32 memcmp(const void *a, const void *b, size_t n) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *d, const String *s) throw();
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();
void string_Rep_M_destroy(Rep *r, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    size_t len, cap;
    s32 ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) string_Rep_M_destroy(this, a); }
};

struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    s32 compare(const Str &str) const
    {
        size_t size = this->size();
        size_t osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
};
static inline bool operator<(const Str &a, const Str &b) { return a.compare(b) < 0; }

struct String : Str {
} __attribute__((aligned(16)));

/* ~basic_string with _M_dispose inlined */
static inline void destroy_inline(String *s)
{
    Alloc a;
    s->rep()->dispose(&a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(s);
}

/* std::string temporary; its ~basic_string calls the out-of-line _M_dispose. Derived from String so that both share
   one stack slot. */
struct TmpString : String {
    TmpString(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~TmpString()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
};

struct Item;
struct Node { s32 color; Node *parent, *left, *right; Str key; Item *val; };
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Map;
struct Pair;
extern "C" {
Iter tree_lowerBound_ValueInterface(Map *m, const Str &k) throw();
Iter tree_copyIterator_ValueInterface(const Iter &o) throw();
Iter tree_insertNear_ValueInterface(Map *m, const Iter &pos, const Pair &v) throw();
void pair_destruct_ValueInterface(Pair *p) throw();
Item *&map_get_ValueInterface(Map *m, const Str &k) throw();
}

struct Pair {
    Str first;
    Item *second;
    Pair(const Str &k, Item *const &v) { string_constructCopy((String *)&first, (const String *)&k); second = v; }
    ~Pair() { pair_destruct_ValueInterface(this); }
};

struct Map {
    Node *header;
    size_t count;
    Iter end() { return Iter(header); }
    Iter lower_bound(const Str &k) { return tree_lowerBound_ValueInterface(this, k); }
    Iter insert(Iter pos, const Pair &v) { return tree_insertNear_ValueInterface(this, tree_copyIterator_ValueInterface(pos), v); }
    Item *&index(const Str &k)
    {
        Iter i = lower_bound(k);
        bool missing;
        if ((missing = (i == end() || k < i.node->key)))
            i = insert(i, Pair(k, 0));
        return i.node->val;
    }
};

struct Vec;
extern "C" void TrackList_insert(Vec *v, Item **pos, Item *const &x) throw();
inline void *operator new(size_t, void *p) throw() { return p; }
struct Vec { Item **start, **finish, **limit; };

struct Table {
    s32 serial;
    Vec items;
    Map names;
};
struct Owner { Table *table; };

extern "C" s32 sprintf(char *d, const char *fmt, ...) throw();
extern "C" const char D_00719298[];

extern "C" void ValueInterfaceMap_add(Owner *self, Item *item, const char *name)
{
    if (name == 0) {
        char buf[0x40];
        sprintf(buf, D_00719298, self->table->serial++);
        Table *table = self->table;
        String key;
        Alloc init;
        string_constructWithCString(&key, buf, &init);
        table->names.index(key) = item;
        destroy_inline(&key);
    } else {
        map_get_ValueInterface(&self->table->names, TmpString(name)) = item;
    }
    /* vector::push_back. matching device: test the vector through its owner and pass it by its own address. */
    Table *t = self->table;
    Vec *items = &t->items;
    if (t->items.finish != t->items.limit) {
        new (t->items.finish) Item *(item);
        ++t->items.finish;
    } else {
        TrackList_insert(items, t->items.finish, item);
    }
}
