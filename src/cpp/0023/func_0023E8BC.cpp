// func_0023E8BC: splits a C string at every '_' and returns the pieces as a std::vector<std::string>.
// func_0049FEAC = vector::_M_insert_aux, func_004C5A28 = vector::push_back (the second call stays out of line).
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

struct String {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
} __attribute__((aligned(16)));

/* std::string temporary; its ~basic_string calls the out-of-line _M_dispose. */
struct TmpString : String {
    TmpString(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~TmpString()
    {
        Alloc a;
        func_00626D48(rep(), &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
};

/* The same with _M_dispose inlined. */
struct TmpStringInline : String {
    TmpStringInline(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~TmpStringInline()
    {
        Alloc a;
        rep()->dispose(&a);
        func_00626C70(&a);
        func_00626C68(this);
    }
};

struct Str {
    char *p;
    Str(const String &o) { func_00626FB0((String *)this, &o); }
};
inline void *operator new(unsigned int, void *p) throw() { return p; }

struct StrVec;
extern "C" {
void func_0049FEAC(StrVec *v, Str *pos, const String &x) throw();
void func_004C5A28(StrVec *v, const String &x) throw();
}

struct StrVec {
    Str *start, *finish, *limit;
    StrVec() : start(0), finish(0), limit(0) {}
    StrVec(const StrVec &);
    void push_back(const String &x)
    {
        if (finish != limit) {
            new (finish) Str(x);
            ++finish;
        } else
            func_0049FEAC(this, finish, x);
    }
};

/* The piece being collected. The unused first quadword is inferred from the frame and the store address. */
struct Piece {
    u8 unused[0x10];
    char text[0x100];
};

extern "C" StrVec func_0023E8BC(const char *s)
{
    StrVec pieces;
    Piece piece;
    s32 n = 0;
    if (*s) {
        const char *q = s;
        do {
            s32 c = *q;
            if (c == '_') {
                /* matching device: form the text pointer before adding the index. */
                char *text = piece.text;
                text[n] = 0;
                pieces.push_back(TmpStringInline(piece.text));
                n = 0;
            } else {
                /* matching device: add the index to the structure address before the member offset. */
                ((Piece *)((char *)&piece + n))->text[0] = c;
                ++n;
            }
            ++q;
        } while (*q);
    }
    if (n) {
        char *text = piece.text;
        text[n] = 0;
        func_004C5A28(&pieces, TmpString(piece.text));
    }
    return pieces;
}
