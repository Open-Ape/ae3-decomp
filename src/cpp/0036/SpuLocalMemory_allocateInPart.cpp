#include "common.h"

inline void *operator new(unsigned int, void *p) { return p; }

typedef unsigned int size_t;
extern "C" size_t strlen(const char *);

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider {
    char *p;
    Hider(char *d, const Alloc &) : p(d) {}
};
struct Str;
extern "C" Str *string_assignCharsN(Str *a, const char *s, size_t n);
struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Str &operator=(const char *s) { string_assignCharsN(this, s, strlen(s)); return *this; }
};

struct Entry {
    Str name;
    s32 offset;
    s32 size;
};

struct Vec;
extern "C" void vector_pushBack_SpuRegion(Vec *v, Entry *const &x);
extern "C" Vec D_006981B8;
extern "C" void *operator_new(size_t);

struct Pool {
    s32 pad0;
    s32 offs[1]; /* per-bank allocation cursor */
};
extern "C" void SpuLocalMemory_noteStageArea(Pool *self, const char *name, s32 offset);
extern "C" void SpuLocalMemory_sortRegions(Pool *self);

/* Reserves bytes of sound memory in a separate part, the one between the two effect regions, and lists them under a
 * name; returns the address. */
extern "C" s32 SpuLocalMemory_allocateInPart(Pool *self, s32 size, const char *name, s32 idx)
{
    s32 *slot = (s32 *)((u32)idx * 4 + (u32)self->offs);
    s32 off = *slot;
    s32 end = off + size;
    Entry *e;
    *slot = end - (end & 0xF) + 0x10;
    e = new (operator_new(sizeof(Entry))) Entry;
    e->name = name;
    e->size = size;
    e->offset = off;
    vector_pushBack_SpuRegion(&D_006981B8, e);
    SpuLocalMemory_noteStageArea(self, name, e->offset);
    SpuLocalMemory_sortRegions(self);
    return off;
}
