#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

static inline bool Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 n = ~lo;
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Model {
    u8 pad0[0x40];
    Vec pos;
    Vec dir;
};

struct Params {
    u8 pad0[0x208];
    f32 angle;
};

struct Elem {
    u8 pad[0xD0];
};

struct Body {
    u8 pad0[0x2C];
    Params *params;
    Model *model;
    u8 pad34[0x3F0 - 0x34];
    u8 unk3F0[0x434 - 0x3F0];
    f32 unk434;
    u8 pad438[0x44C - 0x438];
    s32 unk44C;
    u8 pad450[4];
    f32 unk454;
    bool unk458;
    bool unk459;
    u8 pad45A[0x474 - 0x45A];
    u8 unk474[0x638 - 0x474];
    u8 unk638[0x658 - 0x638];
    u8 unk658[0x6D0 - 0x658];
    u128 unk6D0;
    u8 pad6E0[0x6FD - 0x6E0];
    bool unk6FD;
    u8 pad6FE[0x710 - 0x6FE];
    bool unk710;
    u8 pad711[0x760 - 0x711];
    Elem elems[1];
};

struct Self {
    u8 pad0[4];
    Body *body;
};

extern "C" {
extern const Name D_006D2C70, D_006D2C90, D_006D2CB0, D_006D2CD0;
extern char D_006D2CF0[], D_006D2CF8[], D_006D2D00[], D_006D2D08[], D_006D2D10[], D_006D2D18[];
Name Octaword_fromText(const char *) throw();
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
void func_0017D1F0(void *, Model *, const char *, s32, void *);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
u128 func_0019DB3C(Vec *, s32, f32);
void func_0017E988(void *, f32, f32, f32);
s32 func_0018B5E8(void *, s32);
}

static inline void Arm(Body *b, f32 t, f32 s, bool x, bool y)
{
    b->unk434 = t;
    b->unk454 = s;
    b->unk458 = x;
    b->unk459 = y;
}

extern "C" void func_0019EF6C(Self *self, s32 a1, s32 a2, char **argv)
{
    Name cmd = Octaword_fromText(argv[0]);
    Name c;

    c = D_006D2C70;
    if (cmd == c) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], D_006D2CF0) == 0) {
            func_0017D1F0(&self->body->elems[idx], self->body->model, argv[3], atoi(argv[4]), 0);
        } else if (strcmp(argv[2], D_006D2CF8) == 0) {
            func_0017DA00(&self->body->elems[idx], 1);
            func_0017DA10(&self->body->elems[idx], atoff(argv[3]));
        }
        return;
    }
    c = D_006D2C90;
    if (cmd == c) {
        if (strcmp(argv[1], D_006D2D00) == 0) {
            Body *b = self->body;
            f32 dist = 100.0f;
            f32 zero = 0.0f;
            f32 time = 200.0f;
            Vec t = __builtin_mips5900_vmulf(15, b->model->dir, dist, t);
            Vec p = __builtin_mips5900_vsub(15, b->model->pos, t, t);
            b->unk6D0 = func_0019DB3C(&p, 0, 10.0f);
            Body *c2 = self->body;
            c2->unk44C = 2;
            c2->unk459 = 1;
            func_0017E988(c2->unk3F0, time, dist, zero);
            Body *e = self->body;
            Arm(e, time, zero, 0, 0);
            func_0018B5E8(e->unk474, 3);
        } else if (strcmp(argv[1], D_006D2D08) == 0) {
            Body *b = self->body;
            Vec t = __builtin_mips5900_vmulf(15, b->model->dir, 100.0f, t);
            Vec p = __builtin_mips5900_vadd(15, b->model->pos, t, t);
            b->unk6D0 = func_0019DB3C(&p, 0, 10.0f);
            func_0018B5E8(self->body->unk474, 1);
            Body *c2 = self->body;
            c2->unk459 = 1;
            c2->unk44C = 2;
            f32 ang = c2->params->angle * 0.017453290f;
            func_0017E988(self->body->unk3F0, atoff(argv[2]), 2000.0f, ang);
            Body *e = self->body;
            Arm(e, 200.0f, 1.0f, 0, 1);
            func_0018B5E8(e->unk474, 3);
        } else if (strcmp(argv[1], D_006D2D10) == 0) {
        }
        return;
    }
    c = D_006D2CB0;
    if (cmd == c) {
        if (strcmp(argv[1], D_006D2D08) == 0) {
            func_0018B5E8(self->body->unk638, 3);
        } else if (strcmp(argv[1], D_006D2D10) == 0) {
        }
        return;
    }
    c = D_006D2CD0;
    if (cmd == c) {
        if (strcmp(argv[1], D_006D2CF0) == 0) {
            Body *b = self->body;
            b->unk6FD = 1;
            b->unk710 = 0;
        } else if (strcmp(argv[1], D_006D2D08) == 0) {
            Body *b = self->body;
            b->unk710 = 1;
            func_0018B5E8(b->unk658, 3);
        } else if (strcmp(argv[1], D_006D2D10) == 0) {
        } else if (strcmp(argv[1], D_006D2D18) == 0) {
        }
    }
}
