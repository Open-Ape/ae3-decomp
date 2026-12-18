/* matching device: -mvu0-use-vf1-vf31 keeps the position difference in VU0 registers. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline f32 GetX(v4si v)
{
    f32 f;
    /* matching device: extract the low word without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Field roles inferred from the position and resource lookups. */
struct Handler_0018DD84 { const void *vt; };

struct Vec_0018DD84 {
    v4sf v;
};
static inline Vec_0018DD84 operator-(const Vec_0018DD84 &a, const Vec_0018DD84 &b)
{
    Vec_0018DD84 r;
    r.v = __builtin_mips5900_vsub(15, a.v, b.v, b.v);
    return r;
}

struct Model_0018DD84 { u8 pad[0x40]; Vec_0018DD84 pos; };
struct Cfg_0018DD84 { u8 pad[0x1E0]; f32 height; };
struct Info_0018DD84 { u8 pad[0x48]; s32 unk48; };
struct Res_0018DD84 { u8 pad[0x38]; Info_0018DD84 *info; s32 count; };

static inline s32 InfoId(Res_0018DD84 *r, s32 n)
{
    return n < r->count ? r->info->unk48 : 0;
}

struct Obj_0018DD84 {
    u8 pad0[0x1C];
    Cfg_0018DD84 *cfg;
    Model_0018DD84 *model;
    u8 pad24[0x90 - 0x24];
    Res_0018DD84 *res;
    u8 pad94[0x4C8 - 0x94];
    s32 unk4C8;
    u8 pad4CC[0x510 - 0x4CC];
    Handler_0018DD84 *handler;
    u8 pad514[0x790 - 0x514];
    v4si track;
};

extern "C" {
extern const void *D_006AAB58;
extern s8 D_00732B60;
extern Handler_0018DD84 D_00732B68;
v4si func_0018C268(const v4si *track) throw();
void func_0018DBD0(Obj_0018DD84 *self, Vec_0018DD84 *pos, f32 h) throw();
void func_00276DF4(Model_0018DD84 *m, s32 a, s32 b, s32 c) throw();
}

extern "C" s32 func_0018DD84(Obj_0018DD84 *self)
{
    if (!D_00732B60) {
        D_00732B68.vt = &D_006AAB58;
        D_00732B60 = 1;
    }
    v4si tmp = func_0018C268(&self->track);
    Model_0018DD84 *model = self->model;
    Vec_0018DD84 pos;
    pos.v = (v4sf)tmp;
    /* matching device: load the model before transferring the point to VU0. */
    asm("" : "+r"(model));
    Vec_0018DD84 d = pos - model->pos;
    f32 h = self->cfg->height;
    self->handler = &D_00732B68;
    self->unk4C8 = 0;
    f32 dy = GetX(__builtin_mips5900_prot3w((v4si)d.v));
    func_0018DBD0(self, &pos, __builtin_fabsf(dy) + h);
    s32 id = InfoId(self->res, 18);
    func_00276DF4(self->model, id, 0, 0);
    return 0;
}
