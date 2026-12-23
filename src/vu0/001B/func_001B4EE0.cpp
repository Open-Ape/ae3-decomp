#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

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

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Name {
    v4si v[2];
    Name() {}
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
    bool operator==(const Name &o) const { return Eq128((u128)v[0], (u128)o.v[0]) && Eq128((u128)v[1], (u128)o.v[1]); }
};

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Model;

struct Elem {
    u8 pad[0xD0];
};

struct Body {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x20];
    Model *model;
    u8 pad3C[0x6DC - 0x3C];
    s32 unk6DC;
    u8 pad6E0[0x780 - 0x6E0];
    Elem elems[1];
};

struct Self {
    u8 pad0[4];
    Body *body;
};

extern "C" {
extern const Name D_006D58C0, D_006D58E0, D_006D5900, D_006D5920, D_006D5940, D_006D5960, D_006D5980;
extern Name D_00735260, D_00735280;
extern char D_006D59A0[], D_006D59A8[], D_006D59C0[], D_006D59D0[], D_006D59D8[], D_006D59E0[], D_006D59F0[], D_006D5860[], D_006D5870[];
Name Octaword_fromText(const char *) throw();
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
Matrix_00277E6C func_00277E6C(void *, const Name &);
void ExploadeEntity_create(const Name &, const char *, Vec, u128, s32);
void ShockWaveEntity_create(const Name &, const char *, Vec, s32);
void func_0020C0F8(f32, f32, f32, f32);
void func_0017D1F0(void *, Model *, const char *, s32, void *);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
}

static inline Vec PosOf(const Matrix_00277E6C &p) { return (Vec)p.r[3]; }

static inline u128 Up()
{
    Vec up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    return (u128)up;
}

static inline Vec Mid(Vec a, Vec b)
{
    a = __builtin_mips5900_vmulf(15, a, 0.5f, a);
    b = __builtin_mips5900_vmulf(15, b, 0.5f, b);
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Lift(Vec v, v4si d)
{
    return __builtin_mips5900_vadd(15, v, (Vec)d, v);
}

extern "C" void func_001B4EE0(Self *self, s32 a1, s32 a2, char **argv)
{
    Name cmd = Octaword_fromText(argv[0]);

    if (cmd == Name(D_006D58C0)) {
        ExploadeEntity_create(Name(D_006D58E0), D_006D59A0, PosOf(func_00277E6C(self->body->model, D_00735260)), Up(), self->body->unk14);
        ExploadeEntity_create(Name(D_006D5900), D_006D59A0, PosOf(func_00277E6C(self->body->model, D_00735280)), Up(), self->body->unk14);
        ShockWaveEntity_create(Name(D_006D5920), self->body->unk6DC == 1 ? D_006D59A8 : D_006D59F0,
                      Lift(Mid(PosOf(func_00277E6C(self->body->model, D_00735260)), PosOf(func_00277E6C(self->body->model, D_00735280))), Vec4(0.0f, 1.0f, 0.0f, 0.0f)),
                      self->body->unk14);
        func_0020C0F8(1.0f, 10.0f, 1.0f, 0.0f);
    }
    if (cmd == Name(D_006D5940)) {
        ShockWaveEntity_create(Name(D_006D5960), self->body->unk6DC == 1 ? D_006D59C0 : D_006D59E0,
                      Lift(Mid(PosOf(func_00277E6C(self->body->model, D_00735260)), PosOf(func_00277E6C(self->body->model, D_00735280))), Vec4(0.0f, 2.0f, 0.0f, 0.0f)),
                      self->body->unk14);
        func_0020C0F8(1.0f, 10.0f, 1.0f, 0.0f);
    }
    if (cmd == Name(D_006D5980)) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], D_006D59D0) == 0) {
            const char *joint = argv[3];
            if (self->body->unk6DC == 1) {
                if (idx == 0) {
                    joint = D_006D5860;
                } else {
                    joint = D_006D5870;
                }
            }
            func_0017D1F0(&self->body->elems[idx], self->body->model, joint, atoi(argv[4]), 0);
        } else if (strcmp(argv[2], D_006D59D8) == 0) {
            func_0017DA00(&self->body->elems[idx], 1);
            func_0017DA10(&self->body->elems[idx], atoff(argv[3]));
        }
    }
}
