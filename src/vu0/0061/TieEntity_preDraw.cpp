/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "game/entity/TieEntity.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
struct Matrix {
    s128 row[4];
    Matrix() {}
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

struct Model { u8 pad[0x30]; u8 active; u8 gap[0xCB]; void *data; };
typedef simd::Octaword Name;
struct TieEntityJoint {
    void *owner;
    TieEntityJoint *next;
    s32 id;
    u8 pad[4];
    s128 pos;
    u8 gap[0x40];
    s128 saved;
};
extern "C" void _ZSt20__throw_out_of_rangePKc(const char *);
extern char D_0071CCC0[];
struct LinkVector {
    TieEntityJoint **first, **last, **limit;
    u32 size() const { return u32(last - first); }
    TieEntityJoint *&operator[](u32 n) { return *(first + n); }
    void check(u32 n) const
    {
        if (n >= size())
            _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
    }
    TieEntityJoint *&at(const u32 &n) { check(n); return (*this)[n]; }
    TieEntityJoint *&back() { return at(size() - 1); }
};

extern char D_0071CCF0[];
extern "C" {
Matrix *Animator_getLocalMtxArray(void *);
Matrix *EntityTransform_makeUnscaledMatrix(void *);
void tie_clearBytes(char *, s32);
int sprintf(char *, const char *, ...);
void Octaword_fromText(Name *, const char *);
s32 Animator_findNode(void *, const Name *);
void Matrix_construct(Matrix *);
s128 simd_withW(s128, f32);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 simd_normalize(s128);
f32 Vector_dot(s128, s128);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Animator_onLocalMtxChanged(void *);
s32 Model_setMatrix(Model *, Matrix *);
void *Model_getCollision(Model *);
s32 ModelCollision_submit(void *, TieEntity *);
void *Model_getShapes(Model *);
s32 SensorSet_submit(void *, TieEntity *, s32, s32);
void collision_addSphere(s32, s128, f32, void *, s32);
f32 TieEntityJoint_getLength(TieEntityJoint *);

static inline s128 point(s128 v)
{
    s128 zw;
    /* matching device: replace W and preserve XYZ. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w((Words)zw), (Pair)v);
}

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline Matrix Translate(s128 t)
{
    Matrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.row[3] = (s128)w;
    m.row[0] = (s128)r0;
    m.row[1] = (s128)r1;
    m.row[2] = (s128)r2;
    return Matrix(m);
}

static inline Matrix Rotate(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return Matrix(*Matrix_fromQuaternion(&m, q));
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Scale(s128 v, f32 f) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }
static inline s128 Cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

/* The quaternion that turns one unit vector onto another. */
static inline s128 Arc(s128 from, s128 to)
{
    f32 dot = Vector_dot(from, to) + 1.0f;
    f32 length = __builtin_sqrtf(dot + dot);
    return simd_withW(Scale(Cross(from, to), 1.0f / length), length * 0.5f);
}

static inline s128 Aim(TieEntity *p, s32 i)
{
    TieEntityJoint *link = ((LinkVector &)p->joints).at(i);
    s128 delta = Sub(point(link->next->pos), simd_withW(link->pos, 1.0f));
    s128 down = simd_Vector_make(0, -1, 0, 0);
    return Arc(down, simd_normalize(delta));
}

void TieEntity_preDraw(TieEntity *p)
{
    char text[32];
    p->trigger.on = p->trigger.next;
#ifdef VERSION_SCPS_15096
    p->position = p->sensor;
#else
    if (p->hasSensor)
        p->position = p->sensor;
    else
        p->position = point(((LinkVector &)p->joints).back()->pos);
#endif
    void *data = p->model->data;
    Matrix *rows = Animator_getLocalMtxArray(data);
    Matrix *world = EntityTransform_makeUnscaledMatrix(&p->transform);
    for (s32 i = 0; i < p->settings.jointCount - 1; i++) {
        if (*(p->bones + i) == -1) {
            Name name;
            tie_clearBytes(text, 32);
            sprintf(text, D_0071CCF0, (char *)&p->settings.jointName, i + 1);
            Octaword_fromText(&name, text);
            *(p->bones + i) = Animator_findNode(data, &name);
        }
        if (*(p->bones + i) >= 0) {
            Matrix result = Translate(Pack(0, -p->settings.jointLength, 0, 0)) * Rotate(Aim(p, i));
            rows[*(p->bones + i)] = result;
            Animator_onLocalMtxChanged(data);
        }
    }
    Model_setMatrix(p->model, world);
    p->model->active = 1;
    ModelCollision_submit(Model_getCollision(p->model), p);
    SensorSet_submit(Model_getShapes(p->model), p, -1, 0);
    /* matching device: enter at the test, which stays below the loop body and is not copied to the entry. */
    u32 j = 0;
    goto test;
body: {
        TieEntityJoint *link = ((LinkVector &)p->joints).at(j);
        s128 start = point(link->pos);
        void *owner = link->owner;
        f32 length = TieEntityJoint_getLength(link);
        collision_addSphere(4, start, length * 0.5f, owner, link->id + 1000);
        link->saved = simd_withW(link->pos, 1.0f);
        ++j;
    }
test:
    if (j < ((LinkVector &)p->joints).size() - 1)
        goto body;
    if (p->hasSensor && p->sensorTime > 1.2f) {
        collision_addSphere(4, p->sensor, 10, p, 0);
        collision_addSphere(1, p->sensor, 10, p, 0);
        collision_addSphere(16, p->sensor, 10, p, 0);
    }
}
}
