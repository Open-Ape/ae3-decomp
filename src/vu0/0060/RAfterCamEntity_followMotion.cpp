/* matching device: enable VU0 vector operations with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane and the rotated basis. */
register v4sf vz asm("vf0");

struct Matrix {
    v4sf r[4];
};

struct Rows {
    v4si x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
void Matrix_construct(void *);
v4sf *Matrix_multiply(void *, const void *, const void *);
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
    /* matching device: transfer vf0 before writing XYZ and W. The two moves define all lanes. */
    __asm__("" : "=j"(w) : "r"((u128)vz));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix QuatMatrix(u128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, (v4sf)q);
}

/* The sample call and matrix stores suggest these layouts. */
struct Transform { f32 pos[4], rot[4], scale[4]; };
struct Source { void (**vt)(Source *, Transform *, s32, f32); };
struct Entry { ValuePart *(**vt)(Entry *, u128); };
struct Output { u8 pad[0x30]; v4sf first, second; };
struct Name { u128 lo, hi; };
struct Self {
    u8 pad[0xA0];
    Name key;
    u8 padC0[0x10];
    u128 first, second;
    u8 padF0[12];
    Output *out;
    u8 pad100[8];
    Source **source;
    v4sf matrix[4];
};
extern "C" Entry *entities_findByName(const Name *);
extern "C" u128 D_0071C660; /* "ValueIfc" */

static inline v4sf point(u128 p)
{
    v4si pair;
    /* matching device: supply a unit W lane. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(1.0f), "r"(p));
    return (v4sf)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(pair), (v2di)p);
}

static inline v4sf transform(Self *self, v4sf p)
{
    v4sf acc = __builtin_mips5900_vmulbc(15, self->matrix[0], p, 1, self->matrix[0]);
    acc = __builtin_mips5900_vmaddbc(15, acc, self->matrix[1], p, 2, self->matrix[1]);
    acc = __builtin_mips5900_vmaddbc(15, acc, self->matrix[2], p, 4, self->matrix[2]);
    return __builtin_mips5900_vmaddbc(15, acc, self->matrix[3], p, 8, self->matrix[3]);
}

/* Places the camera along its recorded motion; the time in the motion is the value that another object of the stage
 * gives out, so that object moves the camera. */
extern "C" void RAfterCamEntity_followMotion(Self *self)
{
    Entry *entry = entities_findByName(&self->key);
    if (!entry)
        return;
    ValuePart *info = entry->vt[2](entry, D_0071C660);
    if (!info)
        return;
    f32 time;
    /* matching device: sign-extend the time word for transfer to the FPU. */
    __asm__("sll %0,%1,0" : "=r"(time) : "r"(info->value));
    if (!self->source)
        return;
    Transform raw;
    Source *source = *self->source;
    source->vt[7](source, &raw, 0x111, time);
    /* matching device: construct both vectors from the sampled scalar words. */
    u128 pos = m2c_ee_vec4_bits(raw.pos[0], raw.pos[1], raw.pos[2], raw.pos[3]);
    u128 rot = m2c_ee_vec4_bits(raw.rot[0], raw.rot[1], raw.rot[2], raw.rot[3]);
    Matrix result = Translate(pos) * QuatMatrix(rot);
    self->matrix[0] = result.r[0];
    self->matrix[1] = result.r[1];
    self->matrix[2] = result.r[2];
    self->matrix[3] = result.r[3];
    Output *out = self->out;
    if (out) {
        out->first = transform(self, point(self->first));
        out->second = transform(self, point(self->second));
    }
}
