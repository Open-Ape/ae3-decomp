/* matching device: -mvu0-use-vf1-vf31 enables the VU0 translation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the architectural VU0 constant. */
register v4sf vz asm("vf0");

struct Matrix {
    u128 r[4];
    Matrix();
};

extern "C" void func_00441F40(void *);
struct MatrixT {
    v4si x, y, z;
    v4sf w;
    /* matching device: keep the call to the known matrix constructor. */
    MatrixT() { func_00441F40(this); }
    MatrixT(const MatrixT &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
Matrix *func_00359E74(Matrix *, v4sf);
v4sf *func_00441F70(Matrix *, const void *, const void *);
void func_00276234(void *, s128 *);
void func_00276538(s32, s128);
s32 func_00275F78(void *, const Matrix &);
}

/* matching device: construct the product directly in the return slot. */
static inline Matrix operator*(const MatrixT &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

/* matching device: keep the returned translation separate from the local matrix. */
static inline MatrixT Translate(v4sf t)
{
    MatrixT m;
    v4sf w;
    /* matching device: keep the input in a GPR and reserve a distinct VU destination.
       The two masked moves set XYZ and W before either store. */
    asm("" : "=j"(w), "+r"(t));
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(u128)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.y = (v4si)r1;
    m.x = r0;
    m.z = r2;
    return MatrixT(m);
}

/* The pose layout follows the two copied quadwords and the next stack slot. */
struct Pose { u128 pos, rot, data; };
struct Source;
struct Methods { void *pad[7]; void (*read)(Source *, Pose *, s32, f32); };
struct Source { Methods *vt; };
struct Action { Source **source; s32 mode; void *model; f32 time; };
struct Transform { u128 pos, rot; };

/* matching device: copy all four rows through the pointer returned by the rotation. */
static inline Matrix rotate(u128 q)
{
    Matrix m;
    return *func_00359E74(&m, (v4sf)q);
}

extern "C" void func_00572AE0(Action *p)
{
    Pose pose;
    Transform copy;
    Source *s = *p->source;
    s->vt->read(s, &pose, 0x111, p->time);
    copy.pos = pose.pos;
    s128 point = copy.pos;
    copy.rot = pose.rot;
    Matrix rot = rotate(copy.rot);
    func_00276234(p->model, &point);
    func_00276538((s32)p->model, rot.r[2]);
    func_00275F78(p->model, Translate((v4sf)point) * rot);
}
