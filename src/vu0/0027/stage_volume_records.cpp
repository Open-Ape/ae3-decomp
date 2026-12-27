/* matching device: -mvu0-use-vf1-vf31 enables the VU moves. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register v4sf vz asm("vf0");

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Matrix { s128 r[4]; };

/* An 80-byte record of the file. Field roles are inferred. */
struct Record { s128 name[2], position, rotation; v4sf size; };
struct Header {
    u32 magic;
    u32 pad[2];
    s32 count;
    Record records[1];
};
struct Owner;

extern "C" {
void Matrix_construct(void *);
void Matrix_multiply(Matrix *, const Rows *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
s32 SceneZonesImpl_add(Owner *, const s128 *, const Matrix *, v4sf);
void SceneZones_numberAndLink(Owner **);
}

static inline Rows Translate(s128 t)
{
    Rows m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4sf)w;
    m.x = (v2di)r0;
    m.y = (v2di)r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* Reads the zones of a stage from an RSV file: name, position, rotation and size of each box. */
extern "C" void SceneZones_load(Owner **self, Header *header)
{
    if ((header->magic & 0xFFFFFF) != 0x565352)
        return;
    Record *record = header->records;
    for (s32 i = 0; i < header->count; i++) {
        Matrix rotation, placement;
        Matrix_construct(&rotation);
        Matrix_construct(&placement);
        Matrix_fromQuaternion(&rotation, record->rotation);
        placement = Translate(record->position) * rotation;
        v4sf half = __builtin_mips5900_vmulf(15, record->size, 0.5f, record->size);
        SceneZonesImpl_add(*self, record->name, &placement, half);
        record++;
    }
    SceneZones_numberAndLink(self);
}
