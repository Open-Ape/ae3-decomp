/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
struct Matrix {
    s128 row[4];
    Matrix() {}
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

struct Model { u8 pad[0x30]; u8 active; u8 gap[0xCB]; void *data; };
struct Name { s128 lo, hi; };
struct Link {
    void *owner;
    Link *next;
    s32 id;
    u8 pad[4];
    s128 pos;
    u8 gap[0x40];
    s128 saved;
};
extern "C" void _ZSt20__throw_out_of_rangePKc(const char *);
extern char D_0071CCC0[];
struct LinkVector {
    Link **first, **last, **limit;
    u32 size() const { return u32(last - first); }
    Link *&operator[](u32 n) { return *(first + n); }
    void check(u32 n) const
    {
        if (n >= size())
            _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
    }
    Link *&at(const u32 &n) { check(n); return (*this)[n]; }
    Link *&back() { return at(size() - 1); }
};
struct Self {
    u8 pad[0x30]; s128 pos;
    u8 pad40[0xA0]; s32 count;
    u8 padE4[12]; char prefix[0x20];
    f32 offset;
    u8 pad114[12]; Model *model;
    u8 pad124[12]; u8 state[0x74];
    LinkVector links;
    u8 pad1B0[8];
    bool prev;
    u8 pad1B9[15]; bool curr;
    u8 pad1C9[11]; s32 indices[64];
    u8 fixed;
    u8 pad2D5[11]; s128 target;
    f32 timer;
};

extern char D_0071CCF0[];
extern "C" {
Matrix *func_0023CDB4(void *);
Matrix *func_0037A0B8(void *);
void func_003839A0(char *, s32);
int sprintf(char *, const char *, ...);
void func_0035AB88(Name *, const char *);
s32 func_0023C168(void *, const Name *);
void func_00441F40(Matrix *);
s128 func_0044C3C8(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044BE04(s128);
f32 func_004748AC(s128, s128);
Matrix *func_00359E74(Matrix *, s128);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0023CF80(void *);
s32 func_00267F8C(Model *, Matrix *);
void *func_00268A50(Model *);
s32 func_002460A0(void *, Self *);
void *func_002689F8(Model *);
s32 func_00285C44(void *, Self *, s32, s32);
void func_00285774(s32, s128, f32, void *, s32);
f32 func_00616A6C(Link *);

static inline s128 point(s128 v)
{
    s128 zw;
    /* matching device: replace W and preserve XYZ. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w((Words)zw), (Pair)v);
}

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline Matrix Translate(s128 t)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.row[3] = (s128)w;
    m.row[0] = (s128)r0;
    m.row[1] = (s128)r1;
    m.row[2] = (s128)r2;
    return Matrix(m);
}

static inline Matrix Rotate(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, q));
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Scale(s128 v, f32 f) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }
static inline s128 Cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

/* The quaternion that turns one unit vector onto another. */
static inline s128 Arc(s128 from, s128 to)
{
    f32 dot = func_004748AC(from, to) + 1.0f;
    f32 length = __builtin_sqrtf(dot + dot);
    return func_0044C3C8(Scale(Cross(from, to), 1.0f / length), length * 0.5f);
}

static inline s128 Aim(Self *p, s32 i)
{
    Link *link = p->links.at(i);
    s128 delta = Sub(point(link->next->pos), func_0044C3C8(link->pos, 1.0f));
    s128 down = func_0044BD3C(0, -1, 0, 0);
    return Arc(down, func_0044BE04(delta));
}

void func_00615EB4(Self *p)
{
    char text[32];
    p->prev = p->curr;
#ifdef VERSION_SCPS_15096
    p->pos = p->target;
#else
    if (p->fixed)
        p->pos = p->target;
    else
        p->pos = point(p->links.back()->pos);
#endif
    void *data = p->model->data;
    Matrix *rows = func_0023CDB4(data);
    Matrix *world = func_0037A0B8(p->state);
    for (s32 i = 0; i < p->count - 1; i++) {
        if (*(p->indices + i) == -1) {
            Name name;
            func_003839A0(text, 32);
            sprintf(text, D_0071CCF0, p->prefix, i + 1);
            func_0035AB88(&name, text);
            *(p->indices + i) = func_0023C168(data, &name);
        }
        if (*(p->indices + i) >= 0) {
            Matrix result = Translate(Pack(0, -p->offset, 0, 0)) * Rotate(Aim(p, i));
            rows[*(p->indices + i)] = result;
            func_0023CF80(data);
        }
    }
    func_00267F8C(p->model, world);
    p->model->active = 1;
    func_002460A0(func_00268A50(p->model), p);
    func_00285C44(func_002689F8(p->model), p, -1, 0);
    /* matching device: enter at the test, which stays below the loop body and is not copied to the entry. */
    u32 j = 0;
    goto test;
body: {
        Link *link = p->links.at(j);
        s128 start = point(link->pos);
        void *owner = link->owner;
        f32 length = func_00616A6C(link);
        func_00285774(4, start, length * 0.5f, owner, link->id + 1000);
        link->saved = func_0044C3C8(link->pos, 1.0f);
        ++j;
    }
test:
    if (j < p->links.size() - 1)
        goto body;
    if (p->fixed && p->timer > 1.2f) {
        func_00285774(4, p->target, 10, p, 0);
        func_00285774(1, p->target, 10, p, 0);
        func_00285774(16, p->target, 10, p, 0);
    }
}
}
