/* matching device: -Os -G0 -mvu0-use-vf1-vf31 keeps the debug calls and VU scale in order. */
/* Print the selected entity state and draw its scaled debug marker. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    /* matching device: pack the two scalar words in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the two scalar words in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    v4sf v;
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
    Matrix(const Matrix &m)
    {
        r[0].v = m.r[0].v;
        r[1].v = m.r[1].v;
        r[2].v = m.r[2].v;
        r[3].v = m.r[3].v;
    }
};

extern "C" {
Matrix *func_00441F70(Matrix *dst, const Matrix *a, const Matrix *b) throw();
v4sf func_0044BD3C(f32 x, f32 y, f32 z, f32 w) throw();
}

/* Set the diagonal to (k, k, k, 1). */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = func_0044BD3C(k, k, k, 0.0f);
    m.r[0].v = __builtin_mips5900_vsub(14, s, s, s);
    m.r[1].v = __builtin_mips5900_vsub(13, s, s, s);
    m.r[2].v = __builtin_mips5900_vsub(11, s, s, s);
    /* matching device: read the constant W lane. */
    register v4sf vf0 asm("vf0");
    m.r[3].v = vf0;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Name {
    u128 v[2];
};

struct Str {
    char c[0x20];
    const char *Get() const { return c; }
};

/* Field names and offsets are inferred from the debug format and selection tests. */
struct Entity {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 GetMatrix(v4si id, Matrix *m) throw();
    u8 pad4[0xC];
    Str name;
    u8 pad30[0x30];
    Name state;
    f32 time;
    u8 pad84[0x160 - 0x84];
    Str model;
    u8 pad180[0x20];
    Str anim;
    Str animAfter;
    u8 pad1E0[0x4D0 - 0x1E0];
    v4si pos;
    u8 pad4E0[0x694 - 0x4E0];
    u8 selected;
    u8 pad695[0xA78 - 0x695];
    u8 picked;
    f32 Time() const { return time; }
};

extern const Name D_007162D0;
extern "C" {
f32 func_005C1638(Entity *) throw();
s32 func_0037A598(v4si pos, const char *fmt, ...) throw();
s32 func_0037A7AC(void) throw();
void func_00247FC8(DbgDraw *, const Matrix *, v4si) throw();
}

extern "C" void func_005C1474(Entity *e)
{
    u8 show = true;
    if (!e->picked)
        show = e->selected;
    if (show) {
        Name state = e->state;
        double t = (double)e->Time();
        /* matching device: hold the last name in s0 across the time conversion. */
        register const char *after asm("s0") = e->animAfter.Get();
        __asm__("" : "+r"(after));
        func_0037A598(e->pos,
                      "EntityName : [%s]\nmodel_name : [%s]\nanim : [%s]\n"
                      "anim_after_broken : [%s]\n---\nCurrentSts:[%s] %f/%f\n",
                      e->name.Get(), e->model.Get(), e->anim.Get(), after, reinterpret_cast<const char *>(&state),
                      t, (double)func_005C1638(e));
        /* matching device: keep the converted time live so its move fills the call delay slot. */
        __asm__("" : : "r"(t));
    }
    if (func_0037A7AC()) {
        Matrix m;
        u8 ok = e->GetMatrix((v4si)D_007162D0.v[0], &m);
        if (ok) {
            DbgDraw &d = GetD_0072C6E0();
            v4si color = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
            Matrix r = m * Scale(10.0f);
            func_00247FC8(&d, &r, color);
        }
    }
}
