/* matching device: enable VU0 vector operations with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"
#include "game/entity/CarEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the architectural unit W vector. */
register v4sf vz asm("vf0");

struct Matrix { v4sf row[4]; };

struct Rows {
    v4si x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
void Matrix_construct(void *);
v4sf *Matrix_multiply(v4sf *, v4sf *, v4sf *);
Matrix *Matrix_fromQuaternion(Matrix *, v4sf);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    Matrix_construct(&m);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    v4sf w;
    /* matching device: wait for the zero pair before reserving the lane scratch. */
    __asm__("" : "=j"(w) : "r"(z));
    /* matching device: transfer vf0 before the moves. Together they replace all four lanes. */
    __asm__("" : "+j"(w) : "r"((u128)vz));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    m.w = w;
    m.y = (v4si)r1;
    m.x = r0;
    m.z = r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(r.row, (v4sf *)&a, (v4sf *)b.row);
    return r;
}

static inline Matrix QuatMatrix(u128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, (v4sf)q);
}

/* The frame layout and virtual slots are inferred from the sample and release calls. */
struct Transform { u128 pos; f32 rot[4], scale[4]; };
struct Track {
    virtual void slot0() = 0;
    virtual void release() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Transform *, s32, f32) = 0;
};
struct Handle {
    Track *track;
    ~Handle() { if (track) track->release(); }
};
extern "C" void I3dMotionHandle_construct(Handle *, s32);

static inline f32 duration(CarEntity *self)
{
    if (self->pathId == -1)
        return 1.0f;
    Handle *handle = (Handle *)::operator new(sizeof(Handle));
    I3dMotionHandle_construct(handle, self->pathId);
    f32 result = handle->track->duration();
    delete handle;
    return result;
}

/* Calculates where the car stands at a time in seconds on its path; times beyond the ends run round and round. */
extern "C" s32 CarEntity_getPathMatrix(CarEntity *self, Matrix *out, f32 time)
{
    if (self->pathId == -1)
        return 0;
    while (time < 0.0f)
        time += duration(self);
    while (duration(self) < time)
        time -= duration(self);

    Transform raw;
    /* matching device: preserve the stack copy after the sample. */
    volatile u128 saved;
    Handle *handle = (Handle *)::operator new(sizeof(Handle));
    I3dMotionHandle_construct(handle, self->pathId);
    handle->track->sample(&raw, 0x111, time);
    delete handle;
    u128 pos = raw.pos;
    saved = pos;
    /* matching device: pack the four quaternion components using ppacw. */
    u128 rot = m2c_ee_vec4_bits(raw.rot[0], raw.rot[1], raw.rot[2], raw.rot[3]);
    Matrix result = Translate(pos) * QuatMatrix(rot);
    *out = result;
    return 1;
}
