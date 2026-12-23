// script_new_ent_MGSBullet: reads the "tag_..." key of the state (D_006E0AC0), takes the position of its record and
// dispatches on the given name to one of nine position handlers (func_002C4A90 ... func_002C4C84).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Key {
    s128 low, high;
};

extern "C" {
extern const char D_006E0AC0[], D_006E1EE8[], D_006E1EF8[], D_006E1F08[], D_006E1F10[], D_006E1F20[];
extern const char D_006E1F30[], D_006E1F48[], D_006E1F60[], D_006E1F70[];
Name Octaword_fromText(const char *s) throw();
Key script_getName(void *, int, const char *, const char *);
u128 *script_findPlacement(void *);
void func_002C4A90(s128 position);
void func_002C4ACC(s128 position);
void func_002C4B08(s128 position);
void func_002C4B44(s128 position);
void func_002C4B80(s128 position);
void func_002C4BD0(s128 position);
void func_002C4C0C(s128 position);
void func_002C4C48(s128 position);
void func_002C4C84(s128 position);
}

extern "C" void script_new_ent_MGSBullet(void *state, const char *name)
{
    Name key = Octaword_fromText(name);
    Key tag = script_getName(state, 2, D_006E0AC0, 0);
    s128 position = script_findPlacement(&tag)[2];
    if (key == Octaword_fromText(D_006E1EE8)) {
        func_002C4A90(position);
        return;
    } else if (key == Octaword_fromText(D_006E1EF8)) {
        func_002C4ACC(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F08)) {
        func_002C4B08(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F10)) {
        func_002C4B44(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F20)) {
        func_002C4B80(position);
        return;
    }
    if (key == Octaword_fromText(D_006E1F30)) {
        func_002C4BD0(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F48)) {
        func_002C4C0C(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F60)) {
        func_002C4C48(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F70)) {
        func_002C4C84(position);
        return;
    }
}
