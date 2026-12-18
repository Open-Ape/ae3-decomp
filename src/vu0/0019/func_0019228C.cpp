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
struct Handler_0019228C { const void *vt; };

struct Vec_0019228C {
    v4sf v;
};
static inline Vec_0019228C operator-(const Vec_0019228C &a, const Vec_0019228C &b)
{
    Vec_0019228C r;
    r.v = __builtin_mips5900_vsub(15, a.v, b.v, b.v);
    return r;
}

struct Model_0019228C { u8 pad[0x40]; Vec_0019228C pos; };
struct Cfg_0019228C { u8 pad[0x1E0]; f32 height; };
struct Info_0019228C { u8 pad[0x14]; s32 unk14; };
struct Res_0019228C { u8 pad[0x38]; Info_0019228C *info; s32 count; };

static inline s32 InfoId(Res_0019228C *r, s32 n)
{
    return n < r->count ? r->info->unk14 : 0;
}

struct Obj_0019228C {
    u8 pad0[0x28];
    Cfg_0019228C *cfg;
    Model_0019228C *model;
    u8 pad30[0xA0 - 0x30];
    Res_0019228C *res;
    u8 padA4[0x498 - 0xA4];
    s32 unk498;
    u8 pad49C[0x4E0 - 0x49C];
    Handler_0019228C *handler;
    u8 pad4E4[0x710 - 0x4E4];
    v4si track;
};

extern "C" {
extern const void *D_006AAF98;
extern s8 D_00732E80;
extern Handler_0019228C D_00732E88;
v4si func_00190900(const v4si *track) throw();
void func_001920D8(Obj_0019228C *self, Vec_0019228C *pos, f32 h) throw();
void func_00276DF4(Model_0019228C *m, s32 a, s32 b, s32 c) throw();
}

extern "C" s32 func_0019228C(Obj_0019228C *self)
{
    if (!D_00732E80) {
        D_00732E88.vt = &D_006AAF98;
        D_00732E80 = 1;
    }
    v4si tmp = func_00190900(&self->track);
    Model_0019228C *model = self->model;
    Vec_0019228C pos;
    pos.v = (v4sf)tmp;
    /* matching device: load the model before transferring the point to VU0. */
    asm("" : "+r"(model));
    Vec_0019228C d = pos - model->pos;
    f32 h = self->cfg->height;
    self->handler = &D_00732E88;
    self->unk498 = 0;
    f32 dy = GetX(__builtin_mips5900_prot3w((v4si)d.v));
    func_001920D8(self, &pos, __builtin_fabsf(dy) + h);
    s32 id = InfoId(self->res, 5);
    func_00276DF4(self->model, id, 0, 0);
    return 0;
}
