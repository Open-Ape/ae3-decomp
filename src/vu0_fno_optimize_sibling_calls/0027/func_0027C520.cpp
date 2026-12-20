/* matching device: use VU0 and keep the final call with -fno-optimize-sibling-calls. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 withW(u128 v, f32 w)
{
    v4si t;
    /* matching device: insert the scalar in the high lane via ppacw and prot3w. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

/* The fallback range has a stride of 0x80. Both paths update the same vector. */
struct Entry { u8 data[0x80]; };
struct Group { u8 pad[0x54]; Entry *begin, *end, *limit; void *root; };
struct Result { u8 pad[0x10]; union { v4sf value; u128 bits; }; };
extern "C" {
void func_0027AD14(Group *, void *, Result *, u128);
void func_0027AA30(Group *, Entry *, Result *, u128);
s32 func_0027A9C0(Result *);
}

extern "C" void func_0027C520(Group *self, Result *out, u128 pos)
{
    out->bits = pack(0, 0, 0, 0);
    u32 i = 0;
    f32 limit = 10.0f;
    if (!self->root) {
        goto loop;
    }
    /* matching device: reload the root pointer after the null test. */
    asm("" ::: "memory");
    func_0027AD14(self, self->root, out, withW(pos, limit));
done:
    {
        v4sf bound = (v4sf)pack(2, 2, 2, 1);
        /* matching device: take the component-wise minimum on VU0. */
        v4sf value = out->value;
        asm("vmini.xyzw %0,%0,%1" : "+j"(value) : "j"(bound));
        out->value = value;
        func_0027A9C0(out);
        return;
    }
loop:
    if (i >= (u32)(self->end - self->begin))
        goto done;
    func_0027AA30(self, &self->begin[i], out, withW(pos, limit));
    ++i;
    goto loop;
}
