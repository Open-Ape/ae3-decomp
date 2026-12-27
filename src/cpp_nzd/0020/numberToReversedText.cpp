#include "common.h"

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw() {} };

struct Str;
extern "C" void string_replaceRepeatedChar(Str *s, char *i1, char *i2, u32 n, char c) throw();

struct Str {
    char *p;
    void init(char *d, const Alloc &) { p = d; }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    char *iend() { return p + size(); }
    void push_back(char c) { string_replaceRepeatedChar(this, iend(), iend(), 1, c); }
};

extern "C" const char *D_00647944;

/* returns std::string by value: the hidden result pointer is written out as the first parameter */
extern "C" Str *numberToReversedText(Str *s, s32 n)
{
    s->init(D_00772900.refcopy(), Alloc());
    do {
        s->push_back(D_00647944[n % 10]);
        n /= 10;
    } while (n > 0);
    return s;
}
