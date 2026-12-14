// func_001EF084: constructor; allocates a 16-byte helper (empty COW std::string at +4, out-of-line string ctor at +8,
// back-pointer at +12), then names it with sprintf(D_006DC408, counter D_0063F9BC++) through an inlined
// basic_string::assign(const char *). Field types matter for store order: the pointer fields are all void * (they
// must alias), flags 4/5 are char-typed (u8, conflict with everything) while 6/7 are bool.
#include "common.h"

extern "C" {
u32 strlen(const char *s);
void *memcpy(void *d, const void *s, u32 n);
void *memmove(void *d, const void *s, u32 n);
s32 sprintf(char *buf, const char *fmt, ...);
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern char D_006DC418[];
extern char D_006DC408[];
extern char D_006AD828[];
extern s32 D_0063F9BC;
void func_00415988(const char *msg);
void *func_0041B800(s32 size) throw();
void func_00626C70(void *a) throw();
void func_00626F40(void *a) throw();
void *func_003705AC(void) throw();
}

struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
inline Alloc::~Alloc() throw() { func_00626C70(this); }

template <class T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };
struct Rep {
    u32 len, cap; s32 ref;
    bool is_shared() const { return ref > 0; }
    char *refcopy() { ref++; return (char *)(this + 1); }
};
extern "C" Rep D_00772900;
struct Str;
extern "C" Str &func_0049C0A4(Str *self, char *i1, char *i2, const char *k1, const char *k2);
struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    char *data() const { return p; }
    Str &assign(const char *s) { return assign(s, strlen(s)); }
    Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            func_00415988(D_006DC418);
        if (rep()->is_shared() || less<const char *>()(s, data()) || less<const char *>()(data() + size(), s))
            return func_0049C0A4(this, data(), data() + size(), s, s + n);
        u32 pos = s - data();
        pos >= n ? memcpy(data(), s, n) : pos ? memmove(data(), s, n) : 0;
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
};

static inline void init_string(Str *s)
{
    Alloc a;
    s->p = D_00772900.refcopy();
}

struct Obj;
struct Inner {
    void *a;
    Str s;
    Str t;
    void *owner;
};

struct Obj {
    void *vt;
    u8 b4, b5;
    bool b6, b7;
    void *inner;
    void *c;
    void *d;
};

extern "C" void func_001EF084(Obj *self, int id)
{
    Inner *p;

    self->vt = D_006AD828;
    p = (Inner *)func_0041B800(16);
    p->a = 0;
    init_string(&p->s);
    func_00626F40(&p->t);
    p->owner = self;
    self->inner = p;
    p->a = 0;
    self->b4 = 0;
    self->b5 = 0;
    self->d = func_003705AC();
    self->c = func_003705AC();
    self->b6 = false;
    self->b7 = false;
    {
        char buf[32];
        sprintf(buf, D_006DC408, D_0063F9BC);
        ((Inner *)self->inner)->s.assign(buf);
    }
    D_0063F9BC++;
}
