/* Runs the queued draw requests, then sends the projected volumes in two texture passes. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: pack X and Y in the same order as Z and W. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    union { v4si v; v2di d; };
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
    Matrix(v4si r0, v4si r1, v4si r2, v4si r3);
};

extern "C" {
Matrix *func_00441F70(Matrix *dst, const Matrix *a, const Matrix *b);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct CamMtx { f32 m[4][4]; } __attribute__((aligned(16)));
struct Mtx { f32 m[4][4]; } __attribute__((aligned(16)));
static inline Mtx Get(const CamMtx m) { return *(const Mtx *)&m; }
static inline const Matrix &AsM(const Mtx &m) { return *(const Matrix *)&m; }

struct Rows { v4si r[4]; };

/* Field positions inferred from the request dispatch and the two texture passes. */
struct Request {
    s32 type;
    f32 x, y;
    s32 mode;
    f32 u, v;
    v4si a, b;
    v4si rows[4];
    s32 index;
};
struct Item { s32 pad, pass; f32 weight; Matrix matrix; };
struct Key { f32 sort; s32 *data; u32 count, params[3]; };

extern "C" {
extern Matrix D_0064AE20, D_0064AE60, D_0064AEA0;
extern u8 D_0064AEE4, D_0064AEE5;
extern Request D_0064AEF0[];
extern s32 D_0064F6F0, D_00650B00;
extern Item D_0064F700[];
extern const char D_006EE238[], D_006EE240[], D_006EE248[], D_006EE258[];
void func_0024B820(const char *, u32);
void func_0024B828(const char *);
s32 func_00284178();
void func_00287480();
/* matching device: the four draw calls take their floats before the integers here; the definitions list the integers
   first (same registers). */
void func_0028607C(const Matrix *, f32, f32, s32);
void func_002861D8(v4si, f32, f32, s32, s32);
void func_00286558(v4si, v4si, f32, f32, s32, s32);
void func_00286898(v4si, v4si, f32, f32, f32, f32, s32, s32);
u64 *func_00287D74(u64 *, s32);
u64 *func_00287F68(u64 *, f32);
u64 *func_002880B8(u64 *, s32, s32);
s32 *func_0028A31C();
s32 func_0028A508(s32 *, const char *);
s32 func_003AFB68(void *, s32);
void func_003AFC08(Key *);
u64 *func_003AFE00(u64 *, s32);
/* matching device: the last value is passed as 64 bits here; the definition takes 32. */
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003AFEA8(u64 *, void *);
s32 func_003B76D0(void *, void *);
void *func_003B7738(void *);
u32 func_003B7740(void *, f32);
/* matching device: the packet end is passed here; the definition takes only the context. */
void func_003B7798(void *, u64 *);
void *func_003B7A00(void *, Key *);
const CamMtx *func_003BAF48(void *);
const CamMtx *func_003BAF58(void *);
const CamMtx *func_003BAF68(void *);
}

/* Sets the texture, screen and local matrices of one volume. */
static inline void set_matrices(const Matrix &S, const Mtx &A, const Mtx &B, const Mtx &C, s32 i)
{
    D_0064AE60 = S * AsM(B) * AsM(A) * D_0064F700[i].matrix;
    D_0064AE20 = AsM(C) * AsM(B) * AsM(A) * D_0064F700[i].matrix;
    D_0064AEA0 = D_0064F700[i].matrix;
}

extern "C" void func_002874B4(void *ctx)
{
    if (func_00284178()) {
        D_0064F6F0 = 0;
        D_00650B00 = 0;
        return;
    }
    func_0024B820(D_006EE238, 0x80000080);
    if (D_0064AEE5) {
        func_00287480();
        return;
    }
    for (s32 i = 0; i < 128; ++i) {
        Request &r = D_0064AEF0[i];
        switch (r.type) {
        case 1: {
            Rows m;
            v4si r0 = r.rows[0], r1 = r.rows[1], r2 = r.rows[2], r3 = r.rows[3];
            f32 x = r.x;
            /* matching device: finish the four row loads and the scalar load before the first store. */
            asm("" : "+f"(x) : : "memory");
            m.r[0] = r0;
            m.r[1] = r1;
            m.r[2] = r2;
            m.r[3] = r3;
            func_0028607C((const Matrix *)&m, x, r.u, r.index);
            break;
        }
        case 2: {
            v4si to = r.b;
            func_00286558(r.a, to, r.u, r.v, r.mode, r.index);
            break;
        }
        case 3:
            func_002861D8(r.a, r.x, r.y, r.mode, r.index);
            break;
        case 4: {
            v4si to = r.b;
            func_00286898(r.a, to, r.y, r.x, r.u, r.v, r.mode, r.index);
            break;
        }
        }
        r.type = 0;
    }
    D_0064F6F0 = 0;
    void *cam = func_003B7738(ctx);
    const CamMtx *a = func_003BAF48(cam);
    const CamMtx *b = func_003BAF58(cam);
    const CamMtx *c = func_003BAF68(cam);
    if (!cam || !b || !a || !c) {
        func_0024B828(D_006EE240);
        D_00650B00 = 0;
        return;
    }
    Mtx A = Get(*a);
    Mtx B = Get(*b);
    Mtx C = Get(*c);
    func_0024B828(D_006EE238);
    func_0024B820(D_006EE240, 0x80000080);
    Matrix S(MakeVec4(0.5f, 0.0f, 0.0f, 0.0f), MakeVec4(0.0f, 0.5f, 0.0f, 0.0f),
             MakeVec4(0.0f, 0.0f, 1.0f, 0.0f), MakeVec4(0.0f, 0.0f, 0.0f, 1.0f));
    for (s32 pass = 0; pass < 2; pass++) {
        Key key;
        s32 id;
        if (pass == 0)
            id = func_0028A508(func_0028A31C(), D_006EE248);
        else
            id = func_0028A508(func_0028A31C(), D_006EE258);
        if (id < 0)
            id = 0;
        func_003AFC08(&key);
        key.data = &id;
        key.count = 1;
        key.sort = 5000.0f;
        void *entry = func_003B7A00(ctx, &key);
        func_003B76D0(ctx, entry);
        u64 *p = func_003AFEA8((u64 *)func_003B7740(ctx, 0), ctx);
        p = func_003AFE00(p, func_003AFB68(entry, 0));
        p = func_003AFE58(p, 8, 0);
        if (D_0064AEE4) {
            for (s32 i = 0; i < D_00650B00; i++) {
                Item &item = D_0064F700[i];
                if (item.pass != pass)
                    continue;
                set_matrices(S, A, B, C, i);
                p = func_00287F68(func_00287D74(p, 5), item.weight);
                p = func_002880B8(func_00287D74(p, 0), 0, 128);
            }
        } else {
            for (s32 i = 0; i < D_00650B00; i++) {
                Item &item = D_0064F700[i];
                if (item.pass != pass)
                    continue;
                set_matrices(S, A, B, C, i);
                p = func_002880B8(func_00287D74(p, 2), 0, 0);
                p = func_002880B8(func_00287D74(p, 0), 1, 128);
                p = func_002880B8(func_00287D74(p, 0), 2, 0);
                p = func_00287F68(func_00287D74(p, 4), item.weight);
                p = func_002880B8(func_00287D74(p, 0), 0, 128);
            }
        }
        func_003B7798(ctx, func_00287D74(p, -1));
    }
    D_00650B00 = 0;
    func_0024B828(D_006EE240);
}
