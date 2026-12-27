// SceneZonesImpl_drawDebug: draws the matrix of every item in the list, scaled by twice its size, in the colour of its kind.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vf0 asm("vf0");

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

struct Vec4 {
    v4sf v;
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
    Matrix(v4sf a, v4sf b, v4sf c, v4sf d)
    {
        r[0].v = a;
        r[1].v = b;
        r[2].v = c;
        r[3].v = d;
    }
    Matrix &operator=(const Matrix &o)
    {
        r[0].v = o.r[0].v;
        r[1].v = o.r[1].v;
        r[2].v = o.r[2].v;
        r[3].v = o.r[3].v;
        return *this;
    }
};

extern "C" {
Matrix *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b) throw();
void DbgDraw_addBox(DbgDraw *, const Matrix *, v4si, s32) throw();
extern v4si D_00649110;
extern v4si D_00649130;
extern v4si D_006491B0;
}

/* A scale matrix: the diagonal of s and w = 1. */
static inline Matrix Scale(v4sf s)
{
    Matrix m;
    m.r[0].v = __builtin_mips5900_vsub(14, s, s, s);
    m.r[1].v = __builtin_mips5900_vsub(13, s, s, s);
    m.r[2].v = __builtin_mips5900_vsub(11, s, s, s);
    v4sf w = vf0;
    m.r[3].v = w;
    return Matrix(m.r[0].v, m.r[1].v, m.r[2].v, m.r[3].v);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

struct Item {
    u8 pad[0x20];
    Matrix m;
    v4sf size;
    u8 pad2[0x74 - 0x70];
    s32 kind;
};

struct List {
    u8 pad[0xC];
    Item **begin;
    Item **end;
};

extern "C" void SceneZonesImpl_drawDebug(List *l)
{
    for (Item **it = l->begin; it != l->end; it++) {
        DbgDraw &d = GetD_0072C6E0();
        Item *item = *it;
        Matrix m = item->m;
        v4sf s = __builtin_mips5900_vmulf(15, item->size, 2.0f, s);
        Matrix t = m * Scale(s);
        v4sf r0 = t.r[0].v;
        Item *cur;
        __asm__("lw %0,0(%1)" : "=r"(cur) : "r"(it), "r"(r0), "m"(*it)); /* matching device: asm helper (load after r0) */
        m.r[0].v = r0;
        s32 kind;
        __asm__("lw %0,116(%1)" : "=r"(kind) : "r"(cur), "m"(cur->kind)); /* matching device: asm helper */
        m.r[1].v = t.r[1].v;
        m.r[2].v = t.r[2].v;
        m.r[3].v = t.r[3].v;
        v4si color;
        if (kind == 2)
            color = D_00649110;
        else if (kind == 1)
            color = D_006491B0;
        else
            color = D_00649130;
        DbgDraw_addBox(&d, &m, color, 0);
    }
}
