/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    /* matching device: interleave the requested W lane with Z. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

/* matching device: vf0 supplies the numerator for the inverse length. */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Layout inferred from the three node keys and the two ray tests. */
struct Name { u128 lo, hi; };
struct Matrix { v4si x, y, z, pos; };
struct Hit { v4si point; u8 gap[0x1C]; u8 hit; };
struct Node {
    u8 pad[0x6F4];
    u32 flags;
    u8 gap[0x18];
    void *line;
#ifdef VERSION_SCPS_15096
    u8 gap714[0x40];
#else
    u8 gap714[0x48];
#endif
    void *model;
};
struct Self { u8 pad[0x70]; Node node; };
struct Context { u8 pad[4]; void *view; };

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern Context *D_0064943C;
extern const Name D_00700A70, D_00700A90, D_00700AB0;
s32 func_002CF258();
Matrix func_00277E6C(Node *, const Name &);
void *func_00268AA4(void *);
void func_00441F40(Matrix *);
s32 func_002564AC(void *, const Name &, Matrix *);
void func_0028FFB0(Hit *, v4si, v4sf, s32, f32, s32, s32);
void func_002BFC9C(void *, v4si, v4sf);
void func_002BFCB0(void *);
const Matrix *func_003BAF48(void *);
s32 func_00277D0C(Node *, const Name &, Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
f32 func_004748AC(v4sf, v4sf);
void func_0027651C(Node *, s32);
}

extern "C" void func_00550FD4(Self *self)
{
    Node *node = &self->node;
    Matrix m;
    Name key;
    Matrix other;
    if ((self->node.flags & 0x800) && func_002CF258()) {
        key = D_00700A70;
        new (&m) Matrix(func_00277E6C(node, key));
        if (self->node.flags & 0x1008) {
            void *model = func_00268AA4(self->node.model);
            key = D_00700A90;
            func_00441F40(&other);
            func_002564AC(model, key, &other);
            m.x = other.x;
            m.y = other.y;
            m.z = other.z;
            m.pos = other.pos;
        }
        v4si start = m.pos;
        v4sf dir = normalized((v4sf)m.z);
        v4sf delta = __builtin_mips5900_vmulf(15, dir, 100.0f, dir);
        v4sf end = __builtin_mips5900_vadd(15, (v4sf)start, delta, delta);
        Hit hit;
        func_0028FFB0(&hit, start, end, 0, 0.0f, 3, 0);
        if (hit.hit)
            end = (v4sf)SetW(hit.point, 1.0f);
        func_0028FFB0(&hit, start, end, 0, 0.0f, 5, 0);
        if (hit.hit)
            end = (v4sf)SetW(hit.point, 1.0f);
        func_002BFC9C(self->node.line, start, end);
        func_002BFCB0(self->node.line);
    }

    const Matrix *view = func_003BAF48(D_0064943C->view);
    func_00441F40(&other);
    func_00441F40(&m);
    key = D_00700AB0;
    func_00277D0C(node, key, &m);
    func_00359F44(&other, view);
    v4sf delta = __builtin_mips5900_vsub(15, (v4sf)other.pos, (v4sf)m.pos, (v4sf)other.pos);
    if (func_004748AC(delta, delta) < 100.0f)
        func_0027651C(node, 0);
}
