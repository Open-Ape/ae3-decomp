// func_0037745C: opens the named table once and stores the value of each of its entries in the
// std::map<std::string, void *> at D_006999A8 (GCC 3.2 libstdc++ operator[] shape), then counts the use.
// Returns 1 only when the table was read by this call.
// func_0054174C = lower_bound, func_005417CC = insert_unique(iterator, const value_type &), func_005421F0 = the
// out-of-line iterator copy, func_00541FFC = ~pair, func_00627FC0 = string::_Rep::_M_destroy.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;

/* matching device: these library calls are declared with the string and map types and throw(); the definitions use plain words. */
extern "C" {
s32 memcmp(const void *a, const void *b, size_t n) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00627FC0(Rep *r, const Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    size_t len, cap;
    s32 ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) func_00627FC0(this, a); }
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
    func_00626C70(&a);
    func_00626C68(s);
}

struct Node { s32 color; Node *parent, *left, *right; Str key; void *val; };
struct OutOfLine {};
struct Iter;
extern "C" void func_005421F0(Iter *self, const Iter *o) throw();
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Iter(const Iter &o, OutOfLine) { func_005421F0(this, &o); }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Map;
struct Pair;
extern "C" {
Iter func_0054174C(Map *m, const Str &k) throw();
Iter func_005417CC(Map *m, Iter pos, const Pair &v) throw();
void func_00541FFC(Pair *p) throw();
}

struct Pair {
    Str first;
    void *second;
    Pair(const Str &k, void *const &v) { func_00626FB0((String *)&first, (const String *)&k); second = v; }
    ~Pair() { func_00541FFC(this); }
};

/* The mapped type is a pointer: its store may then be scheduled after the key string load. */
struct Map {
    Node *header;
    size_t count;
    Iter end() { return Iter(header); }
    Iter lower_bound(const Str &k) { return func_0054174C(this, k); }
    Iter insert(Iter pos, const Pair &v) { return func_005417CC(this, Iter(pos, OutOfLine()), v); }
    void *&index(const Str &k)
    {
        Iter i = lower_bound(k);
        bool missing;
        if ((missing = (i == end() || k < i.node->key)))
            i = insert(i, Pair(k, (void *)0));
        return i.node->val;
    }
};

/* Handle layouts follow the constructors and the 16-byte table stride. */
struct File;
struct Reader;
struct List;
struct Entry { const char *name; s32 field4; s32 value; s32 fieldC; };
extern "C" {
void func_00288498(s32, s32, s32) throw();
const char *func_002559A0() throw();
void func_0024DA28(File *) throw();
void func_0024DAC0(File *) throw();
void *func_00252E1C() throw();
s32 func_00252BC4(void *, File *, const char *, const char *) throw();
s32 func_0024DC84(File *, const char *) throw();
void func_0026DD4C(Reader *, s32) throw();
void func_0026D030(List *) throw();
void func_0026DF38(Reader *, const char *, List *) throw();
s32 func_0026D120(List *) throw();
Entry *func_0026D214(List *, s32) throw();
void func_0026D0D0(List *) throw();
void func_0026DDC8(Reader *) throw();
extern const char *D_00699998;
extern s32 D_0069999C;
extern f32 D_006999A4;
extern Map D_006999A8;
extern const char D_00718780[], D_00718788[];
s32 func_0037745C();
}
struct File {
    void *entries;
    File() { func_0024DA28(this); }
    ~File() { func_0024DAC0(this); }
};
struct List {
    void *items;
    s32 index;
    List(Reader &reader, const char *section)
    {
        func_0026D030(this);
        index = 0;
        func_0026DF38(&reader, section, this);
    }
    ~List() { func_0026D0D0(this); }
    Entry *current() { return func_0026D214(this, index); }
    bool done() { return index >= func_0026D120(this); }
    void next() { index++; }
} __attribute__((aligned(16)));
struct Reader {
    void *table;
    s32 pad[3];
    Reader(s32 table) { func_0026DD4C(this, table); }
    ~Reader() { func_0026DDC8(this); }
};

s32 func_0037745C()
{
    s32 result = 0;
    if (!D_0069999C) {
        func_00288498(13, 64, 128);
        D_006999A4 = 1.0f;
        void *manager = func_00252E1C();
        File file;
        func_00252BC4(manager, &file, func_002559A0(), D_00718780);
        Reader reader(func_0024DC84(&file, D_00699998));
        List list(reader, D_00718788);
        for (; !list.done(); list.next()) {
            String key;
            Alloc init;
            func_00627128(&key, list.current()->name, &init);
            D_006999A8.index(key) = (void *)list.current()->value;
            destroy_inline(&key);
        }
        result = 1;
    }
    ++D_0069999C;
    return result;
}
