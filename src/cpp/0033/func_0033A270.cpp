#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the constant w lane in vf0 to build the basis vectors. */
register v4sf vz asm("vf0");

extern "C" void func_00441F40(void *);

struct Matrix { v4si x, y, z, w; };

struct Name {
    u128 a, b;
};

/* The model, link and state layouts are inferred from their field accesses. */
struct Model {
    u8 pad[0x20];
    u64 flags;
    u8 gap[0xD4];
    s32 id;
};

struct Link {
    u8 pad[0x38];
    Model *model;
};

struct Self {
    Model *model;
    s32 *entries;
    Link *link;
};

extern "C" {
extern const Name D_0070FB30;
extern const char D_0070FB50[];
void ***func_00281870();
s32 func_0028197C(void ***, const Name &);
Model *func_0027F8CC(s32, const Name *, const Matrix &, s32);
void **func_0023F4A0();
s32 func_0023F6C4(void **, const Name *, Model *);
int sprintf(char *, const char *, ...);
Name Octaword_fromText(const char *);
void func_0033A950(Self *, u8);
void *_Znwj(unsigned int);
void func_0031B6B8(s32 *, s32);

void func_0033A270(Self *self, const Name *name, const Name *fallback, s32 count)
{
    union { char buf[32]; Name key; } tmp;
    tmp.key = D_0070FB30;
    s32 resource = func_0028197C(func_00281870(), tmp.key);
    Matrix result, m;
    func_00441F40(&m);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.y = (v4si)r1;
    m.w = (v4si)r3;
    m.x = r0;
    m.z = r2;
    result.y = m.y;
    result.z = m.z;
    /* matching device: keep the last two argument rows in this store order. */
    *(volatile v4si *)&result.w = m.w;
    *(volatile v4si *)&result.x = m.x;
    self->model = func_0027F8CC(resource, name, result, 0);
    self->model->flags = 4;
    if (!func_0023F6C4(func_0023F4A0(), name, self->model))
        func_0023F6C4(func_0023F4A0(), fallback, self->model);
    sprintf(tmp.buf, D_0070FB50, (const char *)name);
    void **manager = func_0023F4A0();
    const Name &id = Octaword_fromText(tmp.buf);
    func_0023F6C4(manager, &id, self->model);
    func_0033A950(self, 0);
    if (count > 0) {
        s32 *p = (s32 *)_Znwj(0x14);
        func_0031B6B8(p, count);
        self->entries = p;
        *p = self->model->id;
    }
    self->link->model = self->model;
}
}
