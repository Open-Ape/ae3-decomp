#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Empty { Empty() {} char pad; } __attribute__((aligned(16)));

struct Obj {
    Name n0;
    Name n1;
    Name n2;
    Name n3;
    void *f80;
    s32 f84;
    s32 f88;
};

extern "C" {
extern char D_006EC648[], D_006EC650[], D_006EC658[], D_006EC660[], D_006EC678[], D_006EC690[], D_006EC6A8[];
extern char D_006EC6C0[], D_006EC6D8[], D_006EC6F0[], D_006EC708[], D_006EC720[], D_006EC738[], D_006EC750[];
extern char D_006EC768[], D_006EC778[], D_006EC790[], D_006EC7A0[], D_006EC7B0[], D_006EC7C8[], D_006EC7E0[];
extern char D_006EC7F8[], D_006EC810[], D_006EC828[], D_006EC838[], D_006EC850[], D_006EC868[], D_006EC878[];
extern char D_006EC890[], D_006EC8A0[], D_006EC8B0[], D_006EC8C0[], D_006EC8D8[];
extern void *D_006496D8;
Name Octaword_fromText(const char *s) throw();
void func_00512438(void *, const Empty &);
s32 func_005136FC(void *, const char *);
int strncmp(const char *, const char *, unsigned);
}

extern "C" void func_00263EF0(Obj *self, const Name *first, const Name *second)
{
    const char *s;

    self->n0 = *first;
    self->n1 = *second;
    self->n2.a = (v4si)(__int128_t)0;
    self->n2.b = (v4si)(__int128_t)0;
    self->n3.a = (v4si)(__int128_t)0;
    self->n3.b = (v4si)(__int128_t)0;
    func_00512438(&self->f80, Empty());
    self->f84 = -1;
    self->f88 = 0;
    if (strncmp((const char *)second, s = D_006EC648, 4) == 0 || strncmp((const char *)second, s = D_006EC650, 4) == 0) {
        self->f84 = func_005136FC(D_006496D8, s);
    } else if (strncmp((const char *)second, D_006EC658, 7) == 0) {
        self->f84 = func_005136FC(D_006496D8, D_006EC8D8);
    }
    if (*second == Octaword_fromText(D_006EC660)) {
        self->n2 = Octaword_fromText(D_006EC690);
        self->n1 = Octaword_fromText(D_006EC6A8);
        self->n3 = Octaword_fromText(D_006EC6C0);
    } else if (*second == Octaword_fromText(D_006EC678)) {
        self->n2 = Octaword_fromText(D_006EC6F0);
        self->n1 = Octaword_fromText(D_006EC708);
        self->n3 = Octaword_fromText(D_006EC720);
    } else if (*second == Octaword_fromText(D_006EC6D8)) {
        self->n2 = Octaword_fromText(D_006EC690);
        self->n1 = Octaword_fromText(D_006EC6A8);
        self->n3 = Octaword_fromText(D_006EC750);
    } else if (*second == Octaword_fromText(D_006EC738)) {
        self->n2 = Octaword_fromText(D_006EC6F0);
        self->n1 = Octaword_fromText(D_006EC708);
        self->n3 = Octaword_fromText(D_006EC778);
    } else if (*second == Octaword_fromText(D_006EC768)) {
        self->n2 = Octaword_fromText(D_006EC7A0);
        self->n3 = Octaword_fromText(D_006EC7B0);
    } else if (*second == Octaword_fromText(D_006EC790)) {
        self->n2 = Octaword_fromText(D_006EC7A0);
        self->n3 = Octaword_fromText(D_006EC7E0);
    } else if (*second == Octaword_fromText(D_006EC7C8)) {
        self->n2 = Octaword_fromText(D_006EC810);
        self->n3 = Octaword_fromText(D_006EC828);
    } else if (*second == Octaword_fromText(D_006EC7F8)) {
        self->n2 = Octaword_fromText(D_006EC850);
        self->n3 = Octaword_fromText(D_006EC868);
    } else if (*second == Octaword_fromText(D_006EC838)) {
        self->n2 = Octaword_fromText(D_006EC890);
        self->n1 = Octaword_fromText(D_006EC8A0);
        self->n3 = Octaword_fromText(D_006EC8B0);
    } else if (*second == Octaword_fromText(D_006EC878)) {
        self->n2 = Octaword_fromText(D_006EC890);
        self->n1 = Octaword_fromText(D_006EC8A0);
        self->n3 = Octaword_fromText(D_006EC8C0);
    }
}
