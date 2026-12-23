#include "common.h"

namespace {
/* Inferred from the string length at data - 12 and the four-byte vector stride. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { u32 length, capacity; s32 refs; };
struct Str;
extern "C" {
extern const char D_006DB440[];
extern Rep D_00772900;
void func_004159F8(const char *) throw();
void func_00627128(Str *, const char *, const Alloc &) throw();
void func_00626FB0(Str *, const Str *) throw();
void func_00626D48(Rep *, const Alloc &) throw();
void func_00626C70(const Alloc *) throw();
void func_00626C68(Str *) throw();
Str *func_00627718(Str *, const Str &) throw();
s32 func_00627E60(const Str *, const Str *) throw();
s32 memcmp(const void *, const void *, u32) throw();
void func_004C59CC(Str *, Str *, s32) throw();
void func_004C5AFC(Str *, s32) throw();
}

inline const u32 &shorter(const u32 &a, const u32 &b)
{
    if (b < a)
        return b;
    return a;
}

struct Str {
    char *data;
    Str() {
        Alloc a;
        ++D_00772900.refs;
        data = (char *)(&D_00772900 + 1);
        func_00626C70(&a);
    }
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, a); }
    Str(const Str &s) { func_00626FB0(this, &s); }
    Rep *rep() const { return (Rep *)data - 1; }
    ~Str() {
        Alloc a;
        func_00626D48(rep(), a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Str &operator=(const Str &s) { func_00627718(this, s); return *this; }
    bool operator==(const Str &s) const { return func_00627E60(this, &s) == 0; }
    /* Only the first comparison is inlined in this caller. */
    bool equals(const Str &s) const {
        u32 a = rep()->length;
        u32 b = s.rep()->length;
        s32 result = memcmp(data, s.data, shorter(a, b));
        if (result == 0)
            result = a - b;
        return result == 0;
    }
};

struct Parts {
    Str *first, *last, *limit;
    u32 size() const { return last - first; }
    Str &at(u32 i) {
        if (i >= size())
            func_004159F8(D_006DB440);
        return first[i];
    }
    ~Parts() {
        func_004C59CC(first, last, 0);
        func_004C5AFC(first, limit - first);
    }
};
extern "C" Parts func_001F28C4(Str, s32) throw();

/* Inferred from the two name stores and the following halfword. */
struct Name { u128 lo, hi; };
struct Selection { Name name; s16 code; };

extern "C" {
extern const char D_006DB430[], D_006DB448[], D_006DB450[], D_006DB458[];
extern Selection D_00735B80;
extern u8 D_00735B70;
Name Octaword_fromText(const char *) throw();
}

inline void select(const char *key, s16 code)
{
    D_00735B80.name = Octaword_fromText(key);
    D_00735B80.code = code;
}
}

extern "C" s32 func_001DE090(void *, const char *input)
{
    Str text(input);
    Parts parts = func_001F28C4(text, '%');
    Str key;
    if (parts.size() > 1)
        key = parts.at(1);

    if (key.equals(Str(D_006DB430)))
        select(D_006DB430, -21);
    else if (key == Str(D_006DB448))
        select(D_006DB448, -18);
    else if (key == Str(D_006DB450))
        select(D_006DB450, -19);
    else if (key == Str(D_006DB458))
        select(D_006DB458, -20);
    else
        select(D_006DB430, -21);

    D_00735B70 = 1;
    return 1;
}
