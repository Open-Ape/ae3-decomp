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

extern "C" void Matrix_construct(void *);
struct MatrixT {
    v4si x, y, z;
    v4sf w;
    /* matching device: keep the call to the known matrix constructor. */
    MatrixT() { Matrix_construct(this); }
    MatrixT(const MatrixT &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
Matrix *Matrix_fromQuaternion(Matrix *, v4sf);
v4sf *Matrix_multiply(Matrix *, const void *, const void *);
void Puppet_setPosition(void *, s128 *);
void Puppet_setDirection(s32, s128);
s32 Puppet_setMatrix(void *, const Matrix &);
}

/* matching device: construct the product directly in the return slot. */
static inline Matrix operator*(const MatrixT &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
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
    return *Matrix_fromQuaternion(&m, (v4sf)q);
}

/* Puts the monkey at the position and rotation that the motion of the sequence has at the current time; called in
 * every frame of a sequence. */
extern "C" void PathSequencePlayer_placeModel(Action *p)
{
    Pose pose;
    Transform copy;
    Source *s = *p->source;
    s->vt->read(s, &pose, 0x111, p->time);
    copy.pos = pose.pos;
    s128 point = copy.pos;
    copy.rot = pose.rot;
    Matrix rot = rotate(copy.rot);
    Puppet_setPosition(p->model, &point);
    Puppet_setDirection((s32)p->model, rot.r[2]);
    Puppet_setMatrix(p->model, Translate((v4sf)point) * rot);
}
