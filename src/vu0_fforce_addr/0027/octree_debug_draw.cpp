/* Debug drawing of the shapes an octree is built from: kind 0 is drawn at twice its half extents, kind 1 at one
   uniform radius. Both use the same yellow. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vf0 asm("vf0");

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

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

struct Row {
    v4sf v;
};

struct Matrix {
    Row r[4];

    Matrix() throw();
    Matrix(v4sf a, v4sf b, v4sf c, v4sf d)
    {
        r[0].v = a;
        r[1].v = b;
        r[2].v = c;
        r[3].v = d;
    }
};

extern "C" {
Matrix *func_00441F70(Matrix *dst, const Matrix *a, const Matrix *b) throw();
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w) throw();
void func_00247C1C(DbgDraw *, const Matrix &, Vec4, s32) throw();
void func_00247CF4(DbgDraw *, const Matrix &, Vec4, s32) throw();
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

static inline Matrix Scale(f32 s)
{
    Matrix m;
    v4sf v = (v4sf)func_0044BD3C(s, s, s, 0.0f);
    m.r[0].v = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1].v = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2].v = __builtin_mips5900_vsub(11, v, v, v);
    v4sf w = vf0;
    m.r[3].v = w;
    return Matrix(m.r[0].v, m.r[1].v, m.r[2].v, m.r[3].v);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

/* The library's vector, reduced to the members used here. */
template <class P, class T> struct Iterator {
    P current;

    explicit Iterator(const P &p) : current(p) {}
    const P &base() const { return current; }
    T &operator*() const { return *current; }
    Iterator operator+(const s32 &n) const { return Iterator(current + n); }
};

template <class P, class T> static inline s32 operator-(const Iterator<P, T> &a, const Iterator<P, T> &b)
{
    return a.base() - b.base();
}

template <class T> struct Vector {
    typedef Iterator<T *, T> iterator;
    typedef Iterator<const T *, const T> const_iterator;

    void *allocator;
    T *start;
    T *finish;
    T *limit;

    iterator begin() { return iterator(start); }
    const_iterator begin() const { return const_iterator(start); }
    const_iterator end() const { return const_iterator(finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 n) { return *(begin() + n); }
};

struct Item {
    Matrix world;
    Vec4 size;
    Vec4 high;
    Vec4 low;
    s32 kind;
    u8 pad74[0xC];
};

struct Group {
    u8 pad00[0x50];
    Vector<Item> items;
};

extern "C" void func_0027C298(Group *group)
{
    for (u32 i = 0; i < group->items.size(); i++) {
        if (group->items[i].kind == 0) {
            Item &item = group->items[i];
            func_00247C1C(&GetD_0072C6E0(), item.world * Scale((v4sf)(item.size * 2.0f).q), Vec4(1.0f, 1.0f, 0.0f, 0.0f), 0);
        }
        if (group->items[i].kind == 1) {
            Item &item = group->items[i];
            func_00247CF4(&GetD_0072C6E0(), item.world * Scale(item.size[0]), Vec4(1.0f, 1.0f, 0.0f, 0.0f), 0);
        }
    }
}
