#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { size_t len, cap; s32 ref; };
struct String;

extern "C" {
extern char D_00714FC8[];
s32 memcmp(const void *a, const void *b, size_t n) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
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

static inline bool operator==(const String &a, const String &b) { return a.compare(b) == 0; }

struct Obj { s32 f0, f4, f8; s32 fC; s32 f10; };

/* Remembers where the memory for the sounds of a stage begins if the new region has the name stage; other names are
 * ignored. */
extern "C" void SpuLocalMemory_noteStageArea(Obj *self, const char *name, s32 base)
{
    if (String(name) == String(D_00714FC8)) {
        self->fC = base;
        self->f10 = base + 0x19000;
    }
}
