#include "common.h"

struct Name { u128 a, b; };
struct Entry { const char *text; f32 value; };
extern "C" Entry D_006975B0[];
extern "C" Name Octaword_fromText(const char *);
extern "C" void func_0028FA34(s32, const Name &, f32, f32);

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pmaxw / pminw on two ints and the low word of the result (sll x,x,0) as asm, as in
   func_00363DC8; no C form gives these instructions */
static inline v4si PMaxW(s32 a, s32 b)
{
    v4si r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "0"(a), "r"(b));
    return r;
}

static inline v4si PMinW(s32 a, s32 b)
{
    v4si r;
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline s32 GetXi(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    return i;
}

extern "C" void func_00349EC8(void *, s32 index, f32 scale)
{
    Entry *entry = &D_006975B0[GetXi(PMinW(GetXi(PMaxW(index, 0)), 17))];
    func_0028FA34(0, Octaword_fromText(entry->text), entry->value, scale);
}
