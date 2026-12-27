#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* matching device: pceqb against $zero (the builtin loads zero into a register first) */
static inline v4si ZeroBytes(v4si v)
{
    v4si r;
    __asm__("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

struct Name;
extern "C" void Octaword_fromText(Name *, const char *);

struct Name {
    v4si q0;
    v4si q1;
    Name(const char *s) { Octaword_fromText(this, s); }
};

/* Layout inferred from the masked name test and the parallel table writes. */
struct Rec {
    v4si name;
    u8 pad10[0x10];
    v4si value;
};

struct Table {
    v4si values[16];
    s32 handles[16];
    s32 count;
};

struct Obj {
    s32 pad0;
    Table *table;
};

extern "C" {
extern v4si D_006F9600;
extern char D_006F9610[];
extern s32 stagePlaceholders;
s32 sprintf(char *, const char *, ...);
s32 PlaceholderTable_find(s32, const Name &);

/* Called for every placeholder: keeps the position of a place for new guards if a box with the same number exists. */
void MGSGeneratorPlaceVisitor_visit(Obj *self, Rec *rec) {
    char buf[0x20];
    /* matching device: reuse t7 for the key and the packed comparison. */
    register v4si key asm("$15") = D_006F9600;
    v4si value = rec->name;
    v4si mask;
    s32 matches;

    /* matching device: finish both quadword loads before building the mask. */
    asm("" : "+r"(value), "+r"(key));
    mask = ZeroBytes(ZeroBytes(key));
    value = (v4si)__builtin_mips5900_pand((v2di)value, (v2di)mask);
    /* matching device: compare masked words in the key register. */
    __asm__("pceqw %0,%1,%2" : "=r"(key) : "r"(value), "r"(key));
    /* matching device: reduce the packed equality mask to a single result. */
    __asm__("ppach %0,$0,%1\n\t"
            "not %0,%0\n\t"
            "sltiu %0,%0,1"
            : "=r"(matches) : "r"(key));

    if (matches) {
        self->table->values[self->table->count] = rec->value;
        sprintf(buf, D_006F9610, (char *)rec + 0xB);
        self->table->handles[self->table->count] = PlaceholderTable_find(stagePlaceholders, Name(buf));
        if (self->table->handles[self->table->count] != 0) {
            self->table->count++;
        }
    }
}
}
