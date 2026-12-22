/* Test a sphere against the view and against every collision mesh of a group. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *v, s32 n) : p(v), i(n) {}
    operator f32() const;
    void operator=(f32 f);
};

struct Vec4 {
    Vec v;
    Vec4() {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->v));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 bits)
{
    Vec old = p->v;
    v2di mask, word;
    int shift = 16 - i * 4;
    /* matching device: build a mask with only its low word set. */
    __asm__("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    __asm__("pand %0,%1,%2" : "=r"(word) : "r"(bits), "r"(mask));
    /* matching device: preserve the three nops and rotate both operands by the same byte count. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(s128)0);
    p->v = (Vec)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: extract the low word without converting its float bits. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Matrix {
    Vec4 r[4];
};

static inline Vec sumXYZ(Vec d)
{
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(Vec v)
{
    return __builtin_sqrtf(low(sumXYZ(__builtin_mips5900_vmul(15, v, v, v))));
}

/* Distance of a point from a plane (normal in XYZ, offset in W). */
static inline f32 planeDistance(Vec plane, Vec point)
{
    Vec d = sumXYZ(__builtin_mips5900_vmul(15, plane, point, plane));
    return low(__builtin_mips5900_vaddbc(15, d, plane, 8, d));
}

template <typename T>
struct Iter {
    T *cur;
    Iter() {}
    explicit Iter(T *const &p) : cur(p) {}
    T &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    T *const &base() const { return cur; }
};
template <typename T>
inline bool operator!=(const Iter<T> &a, const Iter<T> &b) { return a.base() != b.base(); }
template <typename T>
inline bool operator==(const Iter<T> &a, const Iter<T> &b) { return a.base() == b.base(); }

template <typename T>
struct Vector {
    T *first, *last, *limit;
    Iter<T> begin() { return Iter<T>(first); }
    Iter<T> end() { return Iter<T>(last); }
};

struct Mesh {
    u8 pad0[0x64];
    Vector<Vec4> *planes;
};

struct Group {
    Vector<Mesh *> meshes;
    void *view;
};

extern "C" {
s32 func_003BAAC0(void *, Vec4 *, f32 *, f32);
bool func_0026C4B0(Group *self, const Matrix *m, Vec4 *sphere);
}

static inline bool inside(f32 distance, f32 radius) { return -radius < distance; }

bool func_0026C4B0(Group *self, const Matrix *m, Vec4 *sphere)
{
    Vec4 centre = *sphere;
    f32 radius = (*sphere)[3];
    centre[3] = 1.0f;
    f32 scale = length(m->r[0].v);
    if (1.0f < scale)
        radius *= scale;
    /* matching device: name the registers of the four rows, so the point itself is copied to vf1. */
    register Vec x asm("vf3");
    register Vec y asm("vf2");
    register Vec z asm("vf3");
    register Vec w asm("vf2");
    x = m->r[0].v;
    y = m->r[1].v;
    Vec sum = __builtin_mips5900_vmulbc(15, x, centre.v, 1, centre.v);
    sum = __builtin_mips5900_vmaddbc(15, sum, y, centre.v, 2, centre.v);
    z = m->r[2].v;
    sum = __builtin_mips5900_vmaddbc(15, sum, z, centre.v, 4, centre.v);
    w = m->r[3].v;
    /* matching device: the empty statement keeps the argument set-up after the last row. */
    Vec4 *point = &centre;
    asm("" : "+r"(point) : "j"(w));
    centre.v = __builtin_mips5900_vmaddbc(15, sum, w, centre.v, 8, centre.v);
    f32 depth;
    if (!func_003BAAC0(self->view, point, &depth, radius))
        return false;
    for (Iter<Mesh *> it = self->meshes.begin(); it != self->meshes.end(); ++it) {
        Vector<Vec4> *planes = (*it)->planes;
        if (planes && planes->begin() != planes->end()) {
            bool found = false;
            for (Iter<Vec4> p = planes->begin(); p != planes->end(); ++p) {
                if (inside(planeDistance((*p).v, centre.v), radius)) {
                    found = true;
                    break;
                }
            }
            if (!found)
                return false;
        }
    }
    return true;
}
