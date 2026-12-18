/* matching device: -mvu0-use-vf1-vf31 keeps the position difference in VU0 registers. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* Extract the low word as float bits without a numeric conversion. */
static inline f32 GetX(v4si v)
{
    f32 f;
    /* matching device: extract the low word without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Field roles inferred from the position and resource lookups. */
struct Handler_00170FD4 { const void *vt; };

struct Vec_00170FD4 {
    v4sf v;
};
static inline Vec_00170FD4 operator-(const Vec_00170FD4 &a, const Vec_00170FD4 &b)
{
    Vec_00170FD4 r;
    r.v = __builtin_mips5900_vsub(15, a.v, b.v, b.v);
    return r;
}

struct Model_00170FD4 { u8 pad[0x40]; Vec_00170FD4 pos; };
struct Cfg_00170FD4 { u8 pad[0x1E0]; f32 height; };
struct Info_00170FD4 { u8 pad[0x48]; s32 unk48; };
struct Res_00170FD4 { u8 pad[0x38]; Info_00170FD4 *info; s32 count; };

static inline s32 InfoId(Res_00170FD4 *r, s32 n)
{
    return n < r->count ? r->info->unk48 : 0;
}

struct Obj_00170FD4 {
    u8 pad0[0x30];
    Cfg_00170FD4 *cfg;
    Model_00170FD4 *model;
    u8 pad38[0x90 - 0x38];
    Res_00170FD4 *res;
    u8 pad94[0x538 - 0x94];
    s32 unk538;
    u8 pad53C[0x580 - 0x53C];
    Handler_00170FD4 *handler;
    u8 pad584[0x810 - 0x584];
    v4si track;
};

extern "C" {
extern const void *D_006A6270;
extern s8 D_00731FB0;
extern Handler_00170FD4 D_00731FB8;
v4si func_0016F584(const v4si *track) throw();
void func_00170E20(Obj_00170FD4 *self, Vec_00170FD4 *pos, f32 h) throw();
void func_00276DF4(Model_00170FD4 *m, s32 a, s32 b, s32 c) throw();
}

extern "C" s32 func_00170FD4(Obj_00170FD4 *self)
{
    if (!D_00731FB0) {
        D_00731FB8.vt = &D_006A6270;
        D_00731FB0 = 1;
    }
    v4si tmp = func_0016F584(&self->track);
    Model_00170FD4 *model = self->model;
    Vec_00170FD4 pos;
    pos.v = (v4sf)tmp;
    /* matching device: load the model before transferring the point to VU0. */
    asm("" : "+r"(model));
    Vec_00170FD4 d = pos - model->pos;
    f32 h = self->cfg->height;
    self->handler = &D_00731FB8;
    self->unk538 = 0;
    f32 dy = GetX(__builtin_mips5900_prot3w((v4si)d.v));
    func_00170E20(self, &pos, __builtin_fabsf(dy) + h);
    s32 id = InfoId(self->res, 18);
    func_00276DF4(self->model, id, 0, 0);
    return 0;
}
