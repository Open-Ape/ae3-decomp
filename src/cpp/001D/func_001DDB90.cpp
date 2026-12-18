#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

/* Layouts inferred from the allocator calls, string header and three vector pointers. */
struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void func_00626C70(Alloc *a) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

struct Rep {
    size_t len, cap;
    /* matching device: update the shared reference count before storing the data pointer. */
    volatile s32 ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ++ref; return refdata(); }
};
extern "C" Rep D_00772900;
extern "C" void func_00626D48(Rep *, const Alloc &) throw();

struct Str;
extern "C" void func_00626C68(Str *s) throw();
extern "C" void func_00626FB0(Str *a, const Str *b) throw();
extern "C" void func_00626D78(Str *s, size_t pos, size_t n1, size_t n2) throw();
extern "C" Str *func_00627A78(Str *s, char *i1, char *i2, size_t n, char c) throw();

struct Str {
    char *p;
    Str()
    {
        char *v = D_00772900.refcopy();
        /* matching device: the initial pointer store fills the allocator destructor call slot. */
        *(char *volatile *)&p = v;
        Alloc a;
    }
    Str(const Str &s) { func_00626FB0(this, &s); }
    ~Str() { func_00626D48(rep(), get_allocator()); func_00626C68(this); }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    bool empty() const { return size() == 0; }
    Alloc get_allocator() const { return Alloc(); }
    char *iend() const { return p + size(); }
    void push_back(char c) { func_00627A78(this, iend(), iend(), 1, c); }
    void clear() { func_00626D78(this, 0, size(), 0); }
};

struct Iterator {
    Str *current;
    explicit Iterator(Str *const &p) : current(p) {}
};

struct Vec;
extern "C" void func_0049FEAC(Vec *v, Iterator pos, const Str &x) throw();
extern "C" void func_004C5A28(Vec *v, const Str &x) throw();

struct VAlloc {
    VAlloc() throw() {}
    VAlloc(const VAlloc &) throw() {}
    ~VAlloc() throw() {}
};

struct Vec {
    Str *start, *finish, *eos;
    explicit Vec(const VAlloc & = VAlloc()) : start(0), finish(0), eos(0) {}
    /* matching device: keep the fast insertion path inside the first line reader. */
    __attribute__((always_inline)) void push_back(const Str &x)
    {
        if (finish != eos) {
            new (finish) Str(x);
            ++finish;
        } else {
            func_0049FEAC(this, Iterator(finish), x);
        }
    }
};

/* The length at offset four is read as a signed word. */
struct FileBuf {
    u8 *data;
    s32 size;
    void *allocator;
};

extern "C" void **func_001DD6B0() throw();
extern "C" void func_001DD930(FileBuf *, const char *, void *, u8) throw();

struct Lines : Vec { FileBuf *file; };

extern "C" void func_004C598C(Lines *, const VAlloc &) throw();

/* Both paths accept either CR or LF. The second calls the out-of-line vector operations. */
/* matching device: inline the shared scan in both entry points. */
template<bool direct>
static inline __attribute__((always_inline)) void readLines(Lines **self, const char *path)
{
    Lines *lines;
    if (direct) {
        lines = new Lines;
    } else {
        lines = (Lines *)::operator new(sizeof(Lines));
        func_004C598C(lines, VAlloc());
    }
    *self = lines;
    FileBuf *file = new FileBuf;
    func_001DD930(file, path, func_001DD6B0(), 0);
    lines->file = file;
    const u8 *p = (*self)->file->data;
    int size = (*self)->file->size;

    Str line;
    line.clear();
    for (int i = 0; i < size; i++, p++) {
        /* matching device: retain the byte in t0 and test a masked copy for separators. */
        register u32 raw asm("t0") = *p;
        asm("" : "+r"(raw));
        u8 c = (u8)raw;
        if (c == '\r' || c == '\n') {
            if (direct)
                (*self)->push_back(line);
            else
                func_004C5A28(*self, line);
            line.clear();
        } else {
            line.push_back((char)raw);
        }
    }
    if (!line.empty())
        func_004C5A28(*self, line);
}

extern "C" void func_001DDB90(Lines **self, const char *path)
{
    readLines<true>(self, path);
}

extern "C" void func_001DDD6C(Lines **self, const char *path)
{
    readLines<false>(self, path);
}
