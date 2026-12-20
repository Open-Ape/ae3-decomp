/* matching device: -mvu0-use-vf1-vf31 enables the VU translation moves. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    union { v4si r[4]; v4sf f[4]; };
};

extern "C" void func_00441F40(Matrix *);

/* Layouts inferred from the parameter copy, allocation sizes and field accesses. */
struct Name { v4si q[2]; };
struct Params {
    Name n00, n20, n40, n60;
    f32 f80;
    u8 b84;
    u8 pad85[0x3B];
};
struct Item {
    void *vt;
    u8 pad04[0x3C];
    f32 f40;
    u8 pad44[0xC];
};
struct Self {
    void *vt;
    u8 pad04[0x5C];
    Params params;
    s32 id;
    void *handle;
    void *model;
    f32 f12C;
    s32 w130, w134;
    v4sf v140;
    bool b150;
    f32 f154;
    s32 **list;
    v4sf vectors[4];
    void *vt1A0;
    bool b1A4;
    s32 w1A8, w1AC;
    f32 f1B0;
    bool b1B4;
    u8 pad1B5[3];
    bool b1B8;
    v4sf v1C0;
    s32 w1D0[2];
    v4sf v1E0;
    f32 f1F0;
    Matrix m200;
    f32 f240;
    Matrix m250[3];
    s32 w310, w314;
};

extern "C" {
extern char D_00718800[], D_00718808[];
extern void *D_006B5188[], *D_006B51F8[], *D_006B51C0[];
extern Name D_007187E0;
void func_0020AE70(Self *, const char *, u32, Name *, s32);
void func_0037A6DC(f32 *, f32);
void func_0037D5C0(s32 *);
s32 *func_0025F0CC();
s32 func_0025F14C(s32 *, Name *);
void *_Znwj(unsigned);
void func_0025F5DC(void *, s32);
u128 func_0037A948();
void ***func_00281870();
s32 func_0028197C(void ***, const Name &);
void *func_0027F8CC(s32, Name *, Matrix *, s32);
s32 func_00267F8C(void *, Matrix *);
void func_00378AEC(s32 **, s32);
Name func_0035AB88(const char *) throw();
void func_00378100(Item *, const Name &);
void func_00378820(s32 **, Item *);
void **func_0023F4A0();
s32 func_0023F6C4(void **, Name *, void *);
}

static inline void Translate(Matrix &out, Matrix &m, u128 pos)
{
    func_00441F40(&m);
    /* matching device: reserve a fresh destination. The two moves define all four lanes. */
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)pos, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[1] = (v4si)r1;
    m.r[0] = r0;
    m.r[2] = r2;
    m.f[3] = w;
    out.r[0] = r0;
    out.r[1] = (v4si)r1;
    out.r[2] = r2;
    out.f[3] = w;
}

extern "C" void func_005DD1E4(Self *self, Params *p)
{
    func_0020AE70(self, D_00718800, 0x320, &p->n20, 5);
    self->vt = D_006B5188;
    self->params = *p;
    func_0037A6DC(&self->f12C, 0.0f);
    self->w134 = 0;
    self->b150 = false;
    self->f154 = 0;
    self->vectors[0] = vz;
    self->vectors[1] = vz;
    self->vectors[2] = vz;
    self->vectors[3] = vz;
    self->vt1A0 = D_006B51F8;
    self->b1A4 = false;
    self->w1AC = 9;
    self->w1A8 = 9;
    self->f1B0 = 0;
    self->b1B4 = false;
    self->b1B8 = false;
    func_0037D5C0(self->w1D0);
    self->v1E0 = vz;
    self->f1F0 = 3.14159274f;

    Matrix scratch, work;
    func_00441F40(&scratch);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    /* matching device: interleave the two matrix writes in Y, W, Z, X order on the object. */
    *(volatile v4si *)&self->m200.r[1] = (v4si)r1;
    *(volatile v4si *)&scratch.r[1] = (v4si)r1;
    v4si r2;
    /* matching device: rotate X into Z after storing the scratch Y row. */
    asm("prot3w %0,%1" : "=r"(r2) : "r"(r0), "m"(scratch.r[1]));
    *(volatile v4si *)&self->m200.r[3] = (v4si)r3;
    *(volatile v4si *)&self->m200.r[2] = r2;
    *(volatile v4si *)&self->m200.r[0] = r0;
    *(volatile v4si *)&scratch.r[3] = (v4si)r3;
    *(volatile v4si *)&scratch.r[0] = r0;
    *(volatile v4si *)&scratch.r[2] = r2;
    func_0037A6DC(&self->f240, 0);

    Matrix *dst = self->m250;
    for (int i = 2; i != -1; --i)
        func_00441F40(dst++);
    self->w310 = 2;
    self->w314 = 0;
    for (int i = 0; i < 3; ++i) {
        func_00441F40(&work);
        v2di z = (v2di)(__int128_t)0;
        v2di w = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di y = __builtin_mips5900_pcpyud(w, z);
        v4si x = __builtin_mips5900_prot3w((v4si)y);
        v4si axisZ = __builtin_mips5900_prot3w(x);
        work.r[1] = (v4si)y;
        work.r[3] = (v4si)w;
        work.r[0] = x;
        work.r[2] = axisZ;
        scratch.r[0] = x;
        scratch.r[1] = (v4si)y;
        scratch.r[2] = axisZ;
        scratch.r[3] = (v4si)w;
        self->m250[i].r[1] = (v4si)y;
        self->m250[i].r[3] = (v4si)w;
        /* matching device: store Z before X on each pass. */
        *(volatile v4si *)&self->m250[i].r[2] = axisZ;
        *(volatile v4si *)&self->m250[i].r[0] = x;
    }
    self->v1C0 = vz;
    self->f240 = 1000.0f;
    self->id = func_0025F14C(func_0025F0CC(), &self->params.n40);
    void *handle = _Znwj(4);
    func_0025F5DC(handle, self->id);
    self->handle = handle;

    Name *pos = &self->params.n60;
    Translate(work, scratch, func_0037A948());
    void ***registry = func_00281870();
    self->model = func_0027F8CC(func_0028197C(registry, Name(D_007187E0)), pos, &work, 0);
    Translate(work, scratch, func_0037A948());
    func_00267F8C(self->model, &work);

    f32 temp;
    func_0037A6DC(&temp, self->params.f80);
    /* matching device: load the scalar before resetting the vector and counter. */
    f32 value = *(volatile f32 *)&temp;
    *(volatile v4sf *)&self->v140 = vz;
    *(volatile f32 *)&self->f12C = value;
    *(volatile s32 *)&self->w130 = 0;

    s32 **list = (s32 **)_Znwj(4);
    func_00378AEC(list, (s32)self);
    self->list = list;
    Item *item = (Item *)_Znwj(sizeof(Item));
    func_00378100(item, func_0035AB88(D_00718808));
    item->vt = D_006B51C0;
    func_0037A6DC(&item->f40, 0);
    func_00378820(self->list, item);
    if (!self->params.b84)
        func_0023F6C4(func_0023F4A0(), pos, self->model);
}
