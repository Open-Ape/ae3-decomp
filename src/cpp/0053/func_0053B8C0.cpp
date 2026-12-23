#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* A name of up to 31 characters, compared 16 bytes at a time. */
struct Name { v4si a, b; };

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: reduce the packed equality mask to a word-sized flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct Str;

/* A layout and the length of its animation. Field names are inferred. */
struct Timing { u8 pad[8]; f32 length; };
struct Layout { Timing *timing; };

/* One named window of the screen. */
struct Window {
    Layout *layout;
    f32 time;
};

struct Node;
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n);
    Iter(const Iter &o) { node = o.node; }
};

struct WindowMap {
    Node *header;
    u32 count;
};

extern "C" {
extern const char D_006F4500[], D_006F4518[], D_006F4530[], D_006F4548[], D_006F4560[];
extern const char D_006F45A0[], D_006F45A8[], D_006F45B0[], D_006F45C8[], D_006F45D0[], D_006F45D8[];
Name Octaword_fromText(const char *s) throw();
s32 func_00362178(const Name &) throw();
void func_00627128(Str *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(Str *s) throw();
void func_0053C5E4(Iter *i, Node *n) throw();
Iter func_0053C52C(WindowMap *m, const Str &k) throw();
Window *&func_0053C444(WindowMap *m, const Str &k) throw();
void func_0038DBF8(Layout *, f32, u8) throw();
void func_0038EBB8(Layout *, f32, f32) throw();
}

inline Iter::Iter(Node *n) { func_0053C5E4(this, n); }

struct Str {
    char *p;
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~Str()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

/* matching device: a one-instruction maximum, so the compiler keeps the comparison of two zeros. */
static inline f32 EE_fmaxx(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

struct Screen {
    u8 pad0[0xAC];
    WindowMap windows;
    u8 padB4[0xC];
    Name state;

    bool is(const Name &n) const { return Eq128(state.a, n.a) && Eq128(state.b, n.b); }
    Window *window(const Str &name)
    {
        func_0053C52C(&windows, name);
        Iter(windows.header);
        return func_0053C444(&windows, name);
    }
    void show(Str name, f32 alpha, f32 x)
    {
        Window *w = window(name);
        func_0038DBF8(w->layout, alpha, 0);
        func_0038EBB8(w->layout, x, 0.0f);
    }
    void seek(Str name, f32 time)
    {
        Window *w = window(name);
        w->time = EE_fmaxx(time, 0.0f) <? w->layout->timing->length;
    }
};

/* Changes the state of the screen: moves the windows away, or opens the ones of the speaking side. */
extern "C" void func_0053B8C0(Screen *self, Name state)
{
    self->state = state;
    if (self->is(Octaword_fromText(D_006F45A0))) {
        self->show(D_006F4518, 0.0f, -2.0f);
        self->show(D_006F4560, 0.0f, -2.0f);
        self->show(D_006F4530, 0.0f, -2.0f);
        self->show(D_006F4500, 0.0f, -2.0f);
        self->show(D_006F4548, 0.0f, -2.0f);
    } else if (self->is(Octaword_fromText(D_006F45A8))) {
        self->show(D_006F4518, 1.0f, 0.0f);
        self->seek(D_006F4518, 0.0f);
        self->show(D_006F4560, 1.0f, 0.0f);
        self->seek(D_006F4560, 0.0f);
        func_00362178(Octaword_fromText(D_006F45B0));
    } else if (self->is(Octaword_fromText(D_006F45C8)) || self->is(Octaword_fromText(D_006F45D0))) {
        self->show(D_006F4530, 1.0f, 0.0f);
        self->seek(D_006F4530, 0.0f);
        self->show(D_006F4548, 1.0f, 0.0f);
        self->seek(D_006F4548, 0.0f);
        func_00362178(Octaword_fromText(D_006F45B0));
    } else if (self->is(Octaword_fromText(D_006F45D8))) {
        self->show(D_006F4500, 1.0f, 0.0f);
        self->seek(D_006F4500, 0.0f);
        self->show(D_006F4548, 1.0f, 0.0f);
        self->seek(D_006F4548, 0.0f);
        func_00362178(Octaword_fromText(D_006F45B0));
    }
}
