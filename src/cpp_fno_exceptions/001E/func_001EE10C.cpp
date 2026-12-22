// func_001EE10C: splits the name at '%' and compares the first piece with the object's own name; when they are equal
// the call goes on to virtual slot 1, otherwise the result is 1.
// func_001F28C4 = split into a std::vector<std::string>, func_006271F8 = ~basic_string.
#include "common.h"

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;
extern "C" {
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00626D48(Rep *r, const Alloc *a) throw();
void func_00627FC0(Rep *r, const Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    u32 len, cap;
    s32 ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) func_00627FC0(this, a); }
};

struct Str;
extern "C" {
s32 memcmp(const void *a, const void *b, u32 n) throw();
void free(void *p) throw();
void func_006271F8(Str *s) throw();
void _ZSt20__throw_out_of_rangePKc(const char *msg) throw();
extern const char D_006DC390[];
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    s32 compare(const Str &str) const
    {
        u32 size = this->size();
        u32 osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
};
inline bool operator==(const Str &a, const Str &b) { return a.compare(b) == 0; }

struct String : Str {
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        rep()->dispose(&a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

static inline void dealloc(Str *p, u32 n) { if (n) free(p); }

struct StrVec {
    Str *start, *finish, *limit;
    StrVec(const StrVec &);
    /* matching device: expand the destructor at its only caller. */
    __attribute__((always_inline)) ~StrVec()
    {
        Str *last = finish;
        Str *it = start;
        for (; it != last; ++it)
            func_006271F8(it);
        dealloc(start, limit - start);
    }
    u32 size() const { return finish - start; }
    Str &at(u32 n)
    {
        if (n >= size())
            _ZSt20__throw_out_of_rangePKc(D_006DC390);
        return start[n];
    }
};
extern "C" StrVec func_001F28C4(const Str &s, u8 delim) throw();

struct Node {
    virtual void slot0();
    virtual s32 run(const char *name) throw();
    Str *name;
};

extern "C" s32 func_001EE10C(Node *self, const char *name)
{
    if (func_001F28C4(String(name), '%').at(0) == *self->name)
        return self->run(name);
    return 1;
}
