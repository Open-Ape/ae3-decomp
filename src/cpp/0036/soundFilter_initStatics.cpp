/* Static initialisation and destruction of this unit's globals (the compiler's (initialize, priority) entry): two
   vectors of names, an array of seven more, a vector of strings, a map and a vector of 0x50-byte entries, destroyed in
   reverse order. Names are inferred. */
#include "common.h"

struct Tree;
struct Node { s32 color; Node *parent, *left, *right; s32 value[2]; };
struct String { char *p; };
struct Name { u32 word[8]; };
struct Entry { u32 word[20]; };

/* The library's empty allocator objects. The temporaries only take up stack space, one slot for each type. */
template <class T> struct Alloc {
    Alloc() throw() {}
    Alloc(const Alloc &) {}
    ~Alloc() throw() {}
};

extern "C" {
Node *malloc_alloc_allocate(u32 size) throw();
void std_destroyPointers_Octaword(Name *first, Name *last, s32 tag) throw();
void std_deallocate_Octaword(Name *p, u32 n) throw();
void StringVector_free(String *p, u32 n) throw();
void vector_free_SoundStopRequest(Entry *p, u32 n) throw();
void tree_freeHeader_StringBool(Tree *t) throw();
void tree_clear_StringBool(Tree *t) throw();
void string_destruct(String *s) throw();
}

static inline void deallocate(Name *p, u32 n) { std_deallocate_Octaword(p, n); }
static inline void deallocate(String *p, u32 n) { StringVector_free(p, n); }
static inline void deallocate(Entry *p, u32 n) { vector_free_SoundStopRequest(p, n); }

static inline void destroy(Name *) {}
static inline void destroy(Entry *) {}
static inline void destroy(String *s) { string_destruct(s); }
template <class T> static inline void destroy(T *first, T *last)
{
    for (; first != last; ++first) destroy(first);
}

template <class T> struct Vector {
    T *first, *last, *limit;
    void construct(const Alloc<T> & = Alloc<T>())
    {
        first = 0;
        last = 0;
        limit = 0;
    }
    ~Vector()
    {
        destroy(first, last);
        deallocate(first, limit - first);
    }
    /* The same destructor with the loop left out of line. */
    void destroy_shared()
    {
        std_destroyPointers_Octaword(first, last, 0);
        deallocate(first, limit - first);
    }
};

struct NameGroups {
    Vector<Name> group[7];
    void construct()
    {
        Vector<Name> *p = group;
        for (s32 i = 6; i != -1; --i, ++p) p->construct();
    }
};

/* allocate(n) of the library's node allocator, as in bgmSelect_initStatics. */
static inline Node *allocate(u32 n)
{
    return n != 0 ? malloc_alloc_allocate(n * sizeof(Node)) : 0;
}

struct Tree {
    Node *header;
    s32 count;
    void construct(const Alloc<Node> & = Alloc<Node>())
    {
        header = 0;
        header = allocate(1);
        count = 0;
        header->color = 0;
        header->parent = 0;
        header->left = header;
        header->right = header;
    }
    void destroy()
    {
        tree_clear_StringBool(this);
        tree_freeHeader_StringBool(this);
    }
};

extern "C" {
extern Vector<Name> D_00698100, D_00698110;
extern NameGroups D_00698120;
extern Vector<String> D_00698178;
extern Tree D_00698188;
extern Vector<Entry> D_00698198;
}

extern "C" void soundFilter_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00698100.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00698110.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00698120.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00698178.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00698188.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00698198.construct();
    if (((priority ^ 0xFFFF) | init) == 0) D_00698198.~Vector();
    if (((priority ^ 0xFFFF) | init) == 0) D_00698188.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00698178.~Vector();
    if (((priority ^ 0xFFFF) | init) == 0) D_00698120.~NameGroups();
    if (((priority ^ 0xFFFF) | init) == 0) D_00698110.destroy_shared();
    if (((priority ^ 0xFFFF) | init) == 0) D_00698100.destroy_shared();
}
