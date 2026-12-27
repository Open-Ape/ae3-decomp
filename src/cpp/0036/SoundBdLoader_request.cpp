#include "common.h"

extern "C" {
u32 strlen(const char *s);
void *memcpy(void *d, const void *s, u32 n);
void *memmove(void *d, const void *s, u32 n);
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern const char D_007151A0[];
void std_throw_length_error(const char *msg);
void *operator_new(u32 n);
}

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct String { char *p; } __attribute__((aligned(16)));
struct Rep2 { s32 len, cap, ref; };
extern "C" {
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_dispose(Rep2 *r, const Alloc *a) throw();
String *string_assign(char **a, const String *b) throw();
}

struct TmpString : String {
    TmpString(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~TmpString()
    {
        Alloc a;
        string_Rep_M_dispose((Rep2 *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
};

template <class T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };
struct Rep { u32 len, cap; s32 ref; bool is_shared() const { return ref > 0; } };
struct Str;
extern "C" Str &string_M_replace_safe_constCharRange(Str *self, char *i1, char *i2, const char *k1, const char *k2);
struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    char *data() const { return p; }
    Str &assign(const char *s) { return assign(s, strlen(s)); }
    Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            std_throw_length_error(D_007151A0);
        if (rep()->is_shared() || less<const char *>()(s, data()) || less<const char *>()(data() + size(), s))
            return string_M_replace_safe_constCharRange(this, data(), data() + size(), s, s + n);
        u32 pos = s - data();
        pos >= n ? memcpy(data(), s, n) : pos ? memmove(data(), s, n) : 0;
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
};

struct SStr {
    char *p;
    SStr &operator=(const String &s) { string_assign(&p, &s); return *this; }
};
struct Obj {
    SStr s0;
    SStr s4;
    s32 i8;
    char *sC;
    char *s10;
    s32 i14;
    s32 i18;
    s32 i1C;
    Str s20;
    s32 i24;
    s32 i28;
};
extern "C" void SoundBdRequest_construct(Obj *self);

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Deque;
extern "C" void deque_pushFrontAux_SoundBdRequest(Deque *d, Obj *const &x);
struct Deque {
    Obj ***map;
    u32 map_size;
    Obj **cur;
    Obj **first;
    Obj **last;
    Obj ***node;
    void push_front(Obj *const &x)
    {
        if (cur != first) {
            new (cur - 1) Obj *(x);
            --cur;
        } else
            deque_pushFrontAux_SoundBdRequest(this, x);
    }
};

struct Holder { Deque *dq; };

/* Adds a .bd file with samples to the queue of files to load; returns the number of the request, for
 * SoundBdLoader_isRequestDone. */
extern "C" s32 SoundBdLoader_request(Holder *self, const char *name, s32 b, const char *c, const char *d, s32 e)
{
    Obj *p = (Obj *)operator_new(0x2C);
    SoundBdRequest_construct(p);
    Obj *obj = p;
    obj->s0 = TmpString(name);
    obj->s4 = TmpString(d);
    obj->i8 = b;
    obj->s20.assign(c);
    obj->i28 = e;
    self->dq->push_front(obj);
    return obj->i24;
}
