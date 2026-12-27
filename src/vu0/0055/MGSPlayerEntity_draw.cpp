/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "game/entity/MGSPlayerEntity.h"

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
typedef simd::Octaword Name;
struct Matrix { v4si x, y, z, pos; };
struct RayHit { v4si point; u8 gap[0x1C]; u8 hit; };
struct Context { u8 pad[4]; void *view; };

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern Context *D_0064943C;
extern const Name D_00700A70, D_00700A90, D_00700AB0;
s32 mgsCodecScreen_isFinished();
Matrix Puppet_markMatrixByName(MGSPlayerBody *, const Name &);
void *Model_getMarks(void *);
void Matrix_construct(Matrix *);
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
void LineHit_constructAnyRadius(RayHit *, v4si, v4sf, s32, f32, s32, s32);
void laserSightApi_setEnds(void *, v4si, v4sf);
void laserSightApi_draw(void *);
const Matrix *I3dPreparedCamera_getWorldToView(void *);
s32 Puppet_getMarkMatrixByName(MGSPlayerBody *, const Name &, Matrix *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
f32 Vector_dot(v4sf, v4sf);
void Puppet_show(MGSPlayerBody *, s32);
}

extern "C" void MGSPlayerEntity_draw(MGSPlayerEntity *self)
{
    MGSPlayerBody *body = &self->body;
    Matrix m;
    Name key;
    Matrix other;
    if ((self->body.flags & 0x800) && mgsCodecScreen_isFinished()) {
        key = D_00700A70;
        new (&m) Matrix(Puppet_markMatrixByName(body, key));
        if (self->body.flags & 0x1008) {
            void *model = Model_getMarks(self->body.weaponModel);
            key = D_00700A90;
            Matrix_construct(&other);
            LocatorSet_getMatrixByName(model, key, &other);
            m.x = other.x;
            m.y = other.y;
            m.z = other.z;
            m.pos = other.pos;
        }
        v4si start = m.pos;
        v4sf dir = normalized((v4sf)m.z);
        v4sf delta = __builtin_mips5900_vmulf(15, dir, 100.0f, dir);
        v4sf end = __builtin_mips5900_vadd(15, (v4sf)start, delta, delta);
        RayHit hit;
        LineHit_constructAnyRadius(&hit, start, end, 0, 0.0f, 3, 0);
        if (hit.hit)
            end = (v4sf)SetW(hit.point, 1.0f);
        LineHit_constructAnyRadius(&hit, start, end, 0, 0.0f, 5, 0);
        if (hit.hit)
            end = (v4sf)SetW(hit.point, 1.0f);
        laserSightApi_setEnds(self->body.line, start, end);
        laserSightApi_draw(self->body.line);
    }

    const Matrix *view = I3dPreparedCamera_getWorldToView(D_0064943C->view);
    Matrix_construct(&other);
    Matrix_construct(&m);
    key = D_00700AB0;
    Puppet_getMarkMatrixByName(body, key, &m);
    Matrix_invert(&other, view);
    v4sf delta = __builtin_mips5900_vsub(15, (v4sf)other.pos, (v4sf)m.pos, (v4sf)other.pos);
    if (Vector_dot(delta, delta) < 100.0f)
        Puppet_show(body, 0);
}
