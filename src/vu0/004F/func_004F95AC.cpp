// func_004F95AC: debug drawing of the two contact radii of an effect as flat rings around its position.
// Field names are inferred from their use.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* matching device: the row type decides how the row stores are scheduled; the first ring uses integer vectors and the
   second one packed 128-bit words. */
template <typename Row>
struct Rows {
    Row x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Obj {
    u8 pad00[0x70];
    f32 innerRadius;
    f32 outerRadius;
    u8 pad78[0x18];
    u128 position;
};

struct DbgDraw {
    u8 pad[0x20];
    DbgDraw();
};

extern "C" {
extern bool D_006354E0;
extern bool D_006354EA;
extern u128 D_00649110;
void func_00441F40(void *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_004585E0(Matrix *, u128);
void func_002478EC(DbgDraw *);
void func_00247C64(DbgDraw *, const Matrix *, u128, s32);
}

inline DbgDraw::DbgDraw() { func_002478EC(this); }

template <typename Row>
static inline Rows<Row> Translate(u128 t)
{
    Rows<Row> m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (Row)r0;
    m.y = (Row)r1;
    m.z = (Row)r2;
    return Rows<Row>(m);
}

template <typename Row>
static inline Matrix operator*(const Rows<Row> &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix Scale(u128 factors)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, factors));
}

static inline bool DrawingRadii() { return D_006354EA && !D_006354E0; }

extern "C" void func_004F95AC(Obj *self)
{
    if (DrawingRadii()) {
        /* matching device: the label gives the object its address name. */
        static DbgDraw object asm("D_0072C6E0");
        DbgDraw &draw = object;
        {
            Matrix ring = Translate<v4si>(self->position) *
                          Scale(func_0044BD3C(self->innerRadius, 0.5f, self->innerRadius, 0.0f));
            func_00247C64(&draw, &ring, D_00649110, 0);
        }
        {
            Matrix ring = Translate<u128>(self->position) *
                          Scale(func_0044BD3C(self->outerRadius, 0.0f, self->outerRadius, 0.0f));
            func_00247C64(&draw, &ring, D_00649110, 0);
        }
    }
}

/* matching device: give the guard byte its address name. */
asm("D_0072C6C8 = _ZGVZ13func_004F95ACE6object");
