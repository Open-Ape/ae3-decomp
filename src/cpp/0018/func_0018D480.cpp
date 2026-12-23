#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

typedef short v8hi __attribute__((vector_size(16)));

static inline bool Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 n = ~lo;
    /* matching device: reduce the packed comparison to a flag. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Handle {
    s16 a, b;
    Handle() : a(-1), b(-1) {}
};

struct Info {
    u8 pad0[0x14];
    const char *start;
    const char *stop;
};

struct Model {
    u8 pad0[0x40];
    u128 pos;
};

struct Params {
    u8 pad0[0x208];
    f32 angle;
};

struct Elem {
    u8 pad[0xD0];
};

struct Body {
    u8 pad0[0x10];
    u8 unk10[0x1C];
    Params *params;
    Model *model;
    u8 pad34[0x460 - 0x34];
    u8 unk460[4];
    Model *model464;
    u8 pad468[0x4A4 - 0x468];
    f32 unk4A4;
    u8 pad4A8[0x4BC - 0x4A8];
    s32 unk4BC;
    u8 pad4C0[4];
    f32 unk4C4;
    bool unk4C8;
    bool unk4C9;
    u8 pad4CA[0x4D8 - 0x4CA];
    s32 unk4D8;
    u8 pad4DC[8];
    u8 unk4E4[0x790 - 0x4E4];
    u128 unk790;
    u8 pad7A0[0x7E0 - 0x7A0];
    Elem elems[1];
};

struct Self {
    u8 pad0[4];
    Body *body;
};

extern "C" {
extern Name D_006D0E70, D_006D0E90, D_006D0EB0, D_006D0ED0, D_006D0EF0, D_006D0F10, D_006D0F30;
extern u8 D_006D1580[];
Name Octaword_fromText(const char *) throw();
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
void func_0017D1F0(void *, Model *, const char *, s32, void *);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
void func_00239624(void *);
void func_0017CFE8(void *, void *);
s32 func_0018C3B8(const Name &, u128, f32);
Matrix_00277E6C func_00277E6C(void *, const Name &);
void func_0018BEDC(Handle *, const Name &, const Matrix_00277E6C &, s32);
void func_0017E988(void *, f32, f32, f32);
s128 func_0018D45C(void *);
v4si func_0018C268(u128 *);
s32 func_0018B5E8(void *, s32);
}

extern "C" void func_0018D480(Self *self, s32 a1, s32 a2, char **argv)
{
    Name cmd = Octaword_fromText(argv[0]);
    Name c;

    c = D_006D0E70;
    if (cmd == c) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], "init") == 0) {
            func_0017D1F0(&self->body->elems[idx], self->body->model, argv[3], atoi(argv[4]), (u8 *)self->body + 0xDA0);
        } else if (strcmp(argv[2], "rotate") == 0) {
            func_0017DA00(&self->body->elems[idx], 1);
            func_0017DA10(&self->body->elems[idx], atoff(argv[3]));
            func_00239624((u8 *)&self->body->elems[idx] + 0xA0);
        }
        return;
    }
    c = D_006D0E90;
    if (cmd == c) {
        switch (atoi(argv[1])) {
        case 1:
            func_0017CFE8((u8 *)self->body + 0xCF8, D_006D1580);
            break;
        case 2:
            func_0017CFE8((u8 *)self->body + 0xCF8, D_006D1580);
            break;
        case 3:
            func_0017CFE8((u8 *)self->body + 0xCF8, D_006D1580);
            break;
        }
        return;
    }
    c = D_006D0EB0;
    if (cmd == c) {
        if (strcmp(argv[1], "start") == 0) {
            f32 t = atoff(argv[2]);
            u128 pos = self->body->model->pos;
            func_0018C3B8(Octaword_fromText((*(Info **)((u8 *)self->body + 0xDA8))->start), pos, 1.0f);
            Handle h;
            func_0018BEDC(&h, Name(D_006D0EF0), func_00277E6C(self->body->model, Name(D_006D0ED0)), 1);
            func_0018BEDC(&h, Name(D_006D0F30), func_00277E6C(self->body->model, Name(D_006D0F10)), 1);
            Body *b = self->body;
            b->model464 = b->model;
            b->unk4C9 = 1;
            b->unk4BC = 2;
            func_0017E988(b->unk460, t, 0.0f, b->params->angle * 0.017453290f);
            Body *c = self->body;
            c->unk4A4 = t;
            c->unk4C4 = 3.0f;
            c->unk4C8 = 0;
            u128 v = func_0018D45C(c->unk10);
            c->unk790 = (u128)func_0018C268(&v);
            func_0018B5E8(self->body->unk4E4, 3);
        } else if (strcmp(argv[1], "stop") == 0) {
            u128 pos = self->body->model->pos;
            func_0018C3B8(Octaword_fromText((*(Info **)((u8 *)self->body + 0xDA8))->stop), pos, 1.0f);
            self->body->unk4D8 = 0;
            func_0018B5E8(self->body->unk4E4, 1);
        }
    }
}
