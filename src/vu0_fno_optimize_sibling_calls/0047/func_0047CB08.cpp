#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the two resource slots and the flag on the third object. */
struct Child { u8 pad[0xD4], done; };
struct Object {
    u8 pad[0xE0];
    void *handle;
    u8 gap[0x40];
    void *first, *second;
    Child *child;
    u8 part[0x60], next[4];
};
struct Frame { Vec row[4]; };

extern "C" {
extern const char D_006C00D0[], D_006C0C48[];
f32 func_001044B8(Object *, s32);
void func_00105378(void *);
Frame func_00105710(void *, const char *);
void func_00105FD4(s128);
f32 func_00107440(void *);
void func_00107FC0(Child *);
void func_00108990(const char *, f32);
s32 func_0010BC3C();
void func_0010E974(void *);
void *func_0010F894(void *);
void func_0020AF68(Object *);
void func_00475DF8(void *);

static inline void Finish(Object *p)
{
    func_0020AF68(p);
    func_00475DF8(::operator new(0x2DE0));
    func_00107FC0(p->child);
    func_00108990(D_006C00D0, 0.0f);
    func_00105FD4(Pack(0.0f, 0.0f, 100.0f, 0.0f));
    func_00105378(p->part);
}

/* matching device: -mvu0-use-vf1-vf31 keeps the position subtraction on VU0.
   -fno-optimize-sibling-calls keeps the common exit after both finish tests. */
void func_0047CB08(Object *p)
{
    func_0010E974(p->first);
    func_0010E974(p->second);
    func_00107440(p->next);
    if (func_001044B8(p, 1) > 3.5f && func_001044B8(p, 1) <= 4.0f) {
        Frame frame = func_00105710(func_0010F894(p->handle), D_006C0C48);
        Vec offset = (Vec)Pack(0.0f, 10.0f, 0.0f, 0.0f);
        Vec v = frame.row[3];
        func_00105FD4((s128)__builtin_mips5900_vsub(15, v, offset, v));
    }
    if (p->child->done)
        Finish(p);
    if (func_0010BC3C())
        Finish(p);
}
}
