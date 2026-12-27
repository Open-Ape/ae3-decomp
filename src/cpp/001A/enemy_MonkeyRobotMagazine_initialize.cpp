#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 constant vector for the identity matrix. */
register v4sf vz asm("vf0");

struct Vec4 {
    union { v4si v; v2di d; };
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct MData { v2di r0; v2di r1; v2di r2; v4si r3; };

struct Name { v4si a, b; };
struct Obj {
    u8 pad[0xA0];
    s32 id, handle;
    u8 padA8[4];
    s32 state;
};

extern "C" const Name D_006D4300;
extern "C" s32 Scene_createModel(s32, const Name &, const MData &, s32);

/* Creates a magazine model in the scene and clears its drop timer. */
extern "C" void enemy_MonkeyRobotMagazine_initialize(Obj *self, s32 id)
{
    self->id = id;
    MData t;
    Matrix m;
    Name name;
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    m.r[3].v = (v4si)r3;
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[1].d = r1;
    m.r[0].d = (v2di)r0;
    t.r0 = m.r[0].d;
    m.r[2].d = (v2di)r2;
    t.r1 = m.r[1].d;
    t.r3 = m.r[3].v;
    t.r2 = m.r[2].d;
    name = D_006D4300;
    self->handle = Scene_createModel(id, name, t, 0);
    self->state = 0;
}
