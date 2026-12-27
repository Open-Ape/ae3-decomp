/* matching device: -Os -G0 -mvu0-use-vf1-vf31 keeps the debug calls and VU scale in order. */
/* Print the selected entity state and draw its scaled debug marker. */
#include "game/entity/BreakableEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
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
Matrix *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b) throw();
v4sf simd_Vector_make(f32 x, f32 y, f32 z, f32 w) throw();
}

/* Set the diagonal to (k, k, k, 1). */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = simd_Vector_make(k, k, k, 0.0f);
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
    Matrix_multiply(&r, &a, &b);
    return r;
}

struct Name {
    u128 v[2];
};

struct Str {
    char c[0x20];
    const char *Get() const { return c; }
};

extern const Name D_007162D0;
extern "C" {
f32 BreakableEntity_getMotionLength(BreakableEntity *) throw();
s32 drawDebugTextAt(v4si pos, const char *fmt, ...) throw();
s32 isDebugDisplayOn(void) throw();
void DbgDraw_addArrow(DbgDraw *, const Matrix *, v4si) throw();
}

static inline f32 timeOf(const BreakableEntity *self) { return self->animationTime; }

extern "C" void BreakableEntity_draw(BreakableEntity *self)
{
    u8 show = true;
    if (!self->alwaysActive)
        show = self->inView;
    if (show) {
        Name state = (Name &)self->animation;
        double t = (double)timeOf(self);
        /* matching device: hold the last name in s0 across the time conversion. */
        register const char *after asm("s0") = ((Str &)self->settings.brokenAnimation).Get();
        __asm__("" : "+r"(after));
        drawDebugTextAt((v4si)self->transform.position.quad,
                      "EntityName : [%s]\nmodel_name : [%s]\nanim : [%s]\n"
                      "anim_after_broken : [%s]\n---\nCurrentSts:[%s] %f/%f\n",
                      ((Str &)self->name).Get(), ((Str &)self->settings.model).Get(), ((Str &)self->settings.animation).Get(), after, reinterpret_cast<const char *>(&state),
                      t, (double)BreakableEntity_getMotionLength(self));
        /* matching device: keep the converted time live so its move fills the call delay slot. */
        __asm__("" : : "r"(t));
    }
    if (isDebugDisplayOn()) {
        Matrix m;
        s32 ok = self->getMatrix(D_007162D0.v[0], &m);
        if ((u8)ok) {
            DbgDraw &d = GetD_0072C6E0();
            v4si color = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
            Matrix r = m * Scale(10.0f);
            DbgDraw_addArrow(&d, &r, color);
        }
    }
}
