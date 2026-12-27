/* Allocates a block and records its name in the map of live allocations (address -> name), then counts it. */
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { u32 len, cap; s32 ref; char *refdata() { return (char *)(this + 1); } char *refcopy() { ref++; return refdata(); } };
struct MStr;
struct String;
struct Iter;
struct Pair;
struct Map;

extern "C" {
extern Rep D_00772900;
extern s32 D_0063F904;
extern Map D_0073A050;
void *_Znaj(u32) throw();
void string_constructWithCString(String *, const char *, const Alloc *) throw();
void *string_assign(MStr *, const String *) throw();
void string_constructCopy(MStr *, const MStr *) throw();
void string_Rep_M_dispose(Rep *, Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(String *) throw();
void string_Rep_M_destroy(Rep *, Alloc *) throw();
void string_Alloc_hider_destruct(MStr *) throw();
void pair_destruct_TextMemoryEntry(Pair *) throw();
void TextMemoryMap_copyIterator(struct TIter *, const struct TIter *) throw();
void TextMemoryMap_lowerBound(Iter *, Map *, const u32 *) throw();
}

struct Less { bool operator()(const u32 &a, const u32 &b) const { return a < b; } };

static inline s32 exchangeAndAdd(s32 *mem, s32 v) { s32 r = *mem; *mem += v; return r; }

struct MStr {
    char *p;
    /* matching device: the empty allocator is copied onto itself; no code is left, but its address stays in a register */
    static void copyAllocator(Alloc &x, const Alloc &y) { x.pad = y.pad; }
    MStr() { Alloc a; copyAllocator(a, a); p = D_00772900.refcopy(); }
    MStr(const char *s, const Alloc &a = Alloc()) { string_constructWithCString((String *)this, s, &a); }
    /* matching device: always_inline; this release is expanded in place in the retail code */
    __attribute__((always_inline)) void releaseShared() const
    {
        Alloc a;
        Rep *r = (Rep *)p - 1;
        if (exchangeAndAdd(&r->ref, -1) <= 0)
            string_Rep_M_destroy(r, &a);
        allocator_destruct_Char(&a);
        string_Alloc_hider_destruct((MStr *)this);
    }
    void release() const { Alloc a; string_Rep_M_dispose((Rep *)p - 1, &a); allocator_destruct_Char(&a); allocator_destruct_base_Char((String *)this); }
    void assignAndRelease(const MStr &o) { string_assign(this, (const String *)&o); o.release(); }
} __attribute__((aligned(16)));

struct Str { char *p; };
struct Node { s32 color; Node *parent, *left, *right; u32 key; Str val; };
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }
struct TIter { Node *node; TIter(const TIter &o) { TextMemoryMap_copyIterator(this, &o); } };

struct Pair {
    u32 first;
    Str second;
    Pair(const u32 &k, const MStr &v)
    {
        /* matching device: the key is written as a pointer so the store keeps its place */
        *(char **)&first = (char *)k;
        string_constructCopy((MStr *)&second, &v);
    }
    ~Pair() { pair_destruct_TextMemoryEntry(this); }
};

extern "C" Iter TextMemoryMap_insertNear(Map *, TIter, const Pair &) throw();

struct Map {
    Node *header;
    u32 count;
    Iter end() { return Iter(header); }
    Iter lower_bound(const u32 &k) { Iter r; TextMemoryMap_lowerBound(&r, this, &k); return r; }
    Iter insert(Iter pos, const Pair &v) { Map *m = this; return TextMemoryMap_insertNear(m, *(TIter *)&pos, v); }
    /* matching device: remembers the temporary string so that it can be released after the pair */
    static const MStr &keep(const MStr *&s, const MStr &v) { s = &v; return v; }
    void insertNew(Iter &i, const u32 &k) { const MStr *s; i = insert(i, Pair(k, keep(s, MStr()))); s->releaseShared(); }
    MStr &operator[](const u32 &k)
    {
        Iter i = lower_bound(k);
        bool missing;
        if ((missing = (i == end() || Less()(k, i.node->key))))
            insertNew(i, k);
        return *(MStr *)&i.node->val;
    }
};

extern "C" void *textMemory_allocate(u32 size, const char *name)
{
    void *p = _Znaj(size);
    D_0073A050[(u32)p].assignAndRelease(MStr(name));
    D_0063F904++;
    return p;
}
