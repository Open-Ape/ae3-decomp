#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si q[2];
    Name() { q[0] = (v4si)(__int128_t)0; q[1] = (v4si)(__int128_t)0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Blk { v4si a, b; };
inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Params {
    Name n00, n20, n40, n60, n80;
    Name Get40() { return n40; }
    bool Is60(const Name &k) { return Eq128(k.q[0], n60.q[0]) && Eq128(k.q[1], n60.q[1]); }
    bool Is80(const Name &k) { return Eq128(n80.q[0], k.q[0]) && Eq128(n80.q[1], k.q[1]); }
};

struct Sub110 { u8 pad[0x70]; };

struct Model { u8 pad[0xFC]; s32 fFC; };
struct Res { u8 pad[0x14]; s32 f14; };

struct Self {
    void *vt;
    u8 pad4[0x54];
    void *vt58;
    bool b5C;
    s32 w60;
    s32 w64;
    s32 w68;
    bool b6C;
    Params params;
    Sub110 m110;
    Model *model;
    bool b184;
    bool b185;
    bool b186;
    bool b187;
    s32 w188;
    s32 w18C;
    s32 w190;
    s32 w194;
    s32 w198;
    bool Is20(const Name &k) { return Eq128(params.n20.q[0], k.q[0]) && Eq128(params.n20.q[1], k.q[1]); }
    bool Is00(const Name &k) { return Eq128(params.n00.q[0], k.q[0]) && Eq128(params.n00.q[1], k.q[1]); }
};

extern "C" {
extern char D_00717C40[];
extern char D_00717C48[];
extern char D_00717C50[];
extern char D_00717C60[];
extern char D_00717C70[];
extern char D_00717C78[];
extern char D_00717C88[];
extern char D_00717CA8[];
extern char D_00717CB0[];
extern char D_00717CB8[];
extern char D_00717CD0[];
extern char D_00717CD8[];
extern char D_00717CE8[];
extern char D_00717CF8[];
extern char D_00717D10[];
extern char D_00717D20[];
extern char D_00717D30[];
extern char D_00717D38[];
extern char D_00717D48[];
extern char D_00717D60[];
extern Name D_00717C20;
extern void *D_006B4C48[];
extern void *D_006B4C80[];

void func_0020AE70(void *, const char *, u32, void *, s32);
void func_00379B9C(Sub110 *, Name, s32) throw();
void ***func_00281870(void) throw();
s32 func_0028197C(void ***, const Name &) throw();
s32 func_0037A1CC(Sub110 *) throw();
Model *func_0027FD74(s32, Name *, const Name &, s32, s32) throw();
Model *func_0027F8CC(s32, Name *, s32, s32) throw();
void func_0023C3D8(s32, Name *) throw();
void **func_0023F4A0(void) throw();
void func_0023F6C4(void **, Name *, Model *) throw();
void **func_002410F8(void) throw();
void func_00241200(s32 *, Name *, Model *) throw();
void **func_00252E1C(void) throw();
s32 func_00252C18(char *) throw();
s32 func_00252C70(s32 *, const char *, s32, s32, s32, s32) throw();
void func_00252CF0(void **, s32) throw();
u8 *func_00252D10(s32 *, s32) throw();
void func_00252D28(s32 *, s32, s32, s32, s32) throw();
void func_00268B34(Model *, const Name &) throw();
s32 *func_0026A854(void *) throw();
void func_0026A980(void *, const Name &, const Name &, s32) throw();
Name func_0035AB88(const char *s) throw();
void func_005D3770(Self *self, Params *p);
}


static inline void Check3(const Name &, const Name &, const Name &) {}

void func_005D3770(Self *self, Params *p)
{
    func_0020AE70(self, D_00717C40, 0x1A0, p, 5);
    self->vt = D_006B4C48;
    self->b5C = 0;
    self->w64 = 9;
    self->w60 = 9;
    self->w68 = 0;
    self->b6C = 0;
    self->vt58 = D_006B4C80;
    self->params = *p;
    {
        // Retail leaves a 32-byte slot unwritten before the by-value copy.
        Blk unused;
        func_00379B9C(&self->m110, p->n40, 1);
    }
    self->b184 = 0;
    self->b185 = 0;
    self->b186 = 0;
    self->b187 = 0;
    self->w188 = 0;
    {
        Name *pos = &p->n60;
        s32 h = func_0028197C(func_00281870(), func_0035AB88(D_00717C48));
        if (p->Is60(func_0035AB88(D_00717C50))) {
            s32 x = func_0037A1CC(&self->m110);
            self->model = func_0027FD74(h, pos, func_0035AB88(D_00717C60), x, 0);
        } else {
            self->model = func_0027F8CC(h, pos, func_0037A1CC(&self->m110), 0);
        }
    }
    if (!p->Is80(Name())) {
        func_0023C3D8(self->model->fFC, &p->n80);
    }
    func_0023F6C4(func_0023F4A0(), &p->n60, self->model);
    func_00241200((s32 *)func_002410F8(), &p->n60, self->model);
    func_0035AB88(D_00717C70);
    if (self->Is20(func_0035AB88(D_00717C78))) {
        void **m = func_00252E1C();
        self->w18C = func_00252C70((s32 *)m, D_00717C88, func_00252C18((char *)func_00252E1C()), 0x40, -1, -1);
        func_00252CF0(m, 1);
        func_00252D28((s32 *)m, self->w18C, ((Res *)func_00252D10((s32 *)m, self->w18C))->f14, 2, 0);
        self->w190 = -1;
        self->w194 = -1;
        self->w198 = 0;
        Check3(func_0035AB88(D_00717CA8), func_0035AB88(D_00717CB0), func_0035AB88(D_00717CB8));
    }
    {
        Name d = D_00717C20;
        // Retail constructs the new name in the slot holding the copied global.
        new (&d) Name(func_0035AB88(D_00717CD0));
        if (self->Is20(d)) {
            func_00268B34(self->model, func_0035AB88(D_00717CD8));
            func_00268B34(self->model, func_0035AB88(D_00717CE8));
            func_00268B34(self->model, func_0035AB88(D_00717CF8));
            func_00268B34(self->model, func_0035AB88(D_00717D10));
            func_00268B34(self->model, func_0035AB88(D_00717D20));
            if (self->Is00(func_0035AB88(D_00717D30))) {
                func_0026A980(func_0026A854(self->model), func_0035AB88(D_00717D38), func_0035AB88(D_00717D48), 0);
            } else {
                func_0026A980(func_0026A854(self->model), func_0035AB88(D_00717D38), func_0035AB88(D_00717D60), 0);
            }
        }
    }
}
