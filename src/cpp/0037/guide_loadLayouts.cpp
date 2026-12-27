// guide_loadLayouts: opens the named table once and stores the value of each of its entries in the
// std::map<std::string, void *> at D_006999A8 (GCC 3.2 libstdc++ operator[] shape), then counts the use.
// Returns 1 only when the table was read by this call.
// tree_lowerBound_NamedData = lower_bound, tree_insertNear_NamedData = insert_unique(iterator, const value_type &), tree_copyIterator_NamedData = the
// out-of-line iterator copy, pair_destruct_NamedData = ~pair, string_Rep_M_destroy = string::_Rep::_M_destroy.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;

/* matching device: these library calls are declared with the string and map types and throw(); the definitions use plain words. */
extern "C" {
s32 memcmp(const void *a, const void *b, size_t n) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *d, const String *s) throw();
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

struct Node { s32 color; Node *parent, *left, *right; Str key; void *val; };
struct OutOfLine {};
struct Iter;
extern "C" void tree_copyIterator_NamedData(Iter *self, const Iter *o) throw();
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Iter(const Iter &o, OutOfLine) { tree_copyIterator_NamedData(this, &o); }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Map;
struct Pair;
extern "C" {
Iter tree_lowerBound_NamedData(Map *m, const Str &k) throw();
Iter tree_insertNear_NamedData(Map *m, Iter pos, const Pair &v) throw();
void pair_destruct_NamedData(Pair *p) throw();
}

struct Pair {
    Str first;
    void *second;
    Pair(const Str &k, void *const &v) { string_constructCopy((String *)&first, (const String *)&k); second = v; }
    ~Pair() { pair_destruct_NamedData(this); }
};

/* The mapped type is a pointer: its store may then be scheduled after the key string load. */
struct Map {
    Node *header;
    size_t count;
    Iter end() { return Iter(header); }
    Iter lower_bound(const Str &k) { return tree_lowerBound_NamedData(this, k); }
    Iter insert(Iter pos, const Pair &v) { return tree_insertNear_NamedData(this, Iter(pos, OutOfLine()), v); }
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
void spriteLayers_create(s32, s32, s32) throw();
const char *stageFiles_getDirectory() throw();
void FileList_construct(File *) throw();
void FileList_destruct(File *) throw();
void *fileReader() throw();
s32 FileReader_listDirectory(void *, File *, const char *, const char *) throw();
s32 FileList_findData(File *, const char *) throw();
void PackageReader_construct(Reader *, s32) throw();
void PackageSection_construct(List *) throw();
void PackageReader_getSection(Reader *, const char *, List *) throw();
s32 PackageSection_getCount(List *) throw();
Entry *PackageSection_getEntry(List *, s32) throw();
void PackageSection_destruct(List *) throw();
void PackageReader_destruct(Reader *) throw();
extern const char *D_00699998;
extern s32 D_0069999C;
extern f32 D_006999A4;
extern Map D_006999A8;
extern const char D_00718780[], D_00718788[];
s32 guide_loadLayouts();
}
struct File {
    void *entries;
    File() { FileList_construct(this); }
    ~File() { FileList_destruct(this); }
};
struct List {
    void *items;
    s32 index;
    List(Reader &reader, const char *section)
    {
        PackageSection_construct(this);
        index = 0;
        PackageReader_getSection(&reader, section, this);
    }
    ~List() { PackageSection_destruct(this); }
    Entry *current() { return PackageSection_getEntry(this, index); }
    bool done() { return index >= PackageSection_getCount(this); }
    void next() { index++; }
} __attribute__((aligned(16)));
struct Reader {
    void *table;
    s32 pad[3];
    Reader(s32 table) { PackageReader_construct(this, table); }
    ~Reader() { PackageReader_destruct(this); }
};

s32 guide_loadLayouts()
{
    s32 result = 0;
    if (!D_0069999C) {
        spriteLayers_create(13, 64, 128);
        D_006999A4 = 1.0f;
        void *manager = fileReader();
        File file;
        FileReader_listDirectory(manager, &file, stageFiles_getDirectory(), D_00718780);
        Reader reader(FileList_findData(&file, D_00699998));
        List list(reader, D_00718788);
        for (; !list.done(); list.next()) {
            String key;
            Alloc init;
            string_constructWithCString(&key, list.current()->name, &init);
            D_006999A8.index(key) = (void *)list.current()->value;
            destroy_inline(&key);
        }
        result = 1;
    }
    ++D_0069999C;
    return result;
}
