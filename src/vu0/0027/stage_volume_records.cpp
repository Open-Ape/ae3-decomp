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
void func_00441F40(void *);
void func_00441F70(Matrix *, const Rows *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
s32 func_002789F8(Owner *, const s128 *, const Matrix *, v4sf);
void func_00279438(Owner **);
}

static inline Rows Translate(s128 t)
{
    Rows m;
    func_00441F40(&m);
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
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_0027947C(Owner **self, Header *header)
{
    if ((header->magic & 0xFFFFFF) != 0x565352)
        return;
    Record *record = header->records;
    for (s32 i = 0; i < header->count; i++) {
        Matrix rotation, placement;
        func_00441F40(&rotation);
        func_00441F40(&placement);
        func_00359E74(&rotation, record->rotation);
        placement = Translate(record->position) * rotation;
        v4sf half = __builtin_mips5900_vmulf(15, record->size, 0.5f, record->size);
        func_002789F8(*self, record->name, &placement, half);
        record++;
    }
    func_00279438(self);
}
