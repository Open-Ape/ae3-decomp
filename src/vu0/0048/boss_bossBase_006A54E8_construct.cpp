#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector registers. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct boss_bossBase_006A54E8;
struct Matrix;
extern "C" {
extern void *boss_bossBase_006A54E8_vtable[];
extern const char D_006C2360[], D_006C22C0[], D_006C2530[];
extern u8 D_006315C8[], D_006A5490[];
void func_00441F40(Matrix *) throw();
void boss_bossBase_construct_base(boss_bossBase_006A54E8 *, const Name *, s128, s32) throw();
void func_0010A7A4(void *) throw();
Name Octaword_fromText(const char *) throw();
void func_0010E4CC(void *, boss_bossBase_006A54E8 *, const Name &, void *, s32) throw();
void func_0010EFE0(void *, const char *) throw();
void func_00239624(void *) throw();
void *func_0010F894(void *) throw();
void func_0010A7FC(void *, void *, const char *, void *, s32) throw();
}

struct Matrix { s128 x, y, z, w; };
struct Handle { s16 index, generation; };
struct Track { s32 count; f32 f4, limit, fC, f10; };
struct Model {
    u8 pad[0xAC];
    bool shown;
    u8 gapAD[0x43];
    bool active;
    u8 gapF1[0xFF];
    Model(boss_bossBase_006A54E8 *owner, const Name &name) throw() { func_0010E4CC(this, owner, name, D_006315C8, 2); }
};

/* Field names are inferred from the setup calls. */
struct boss_bossBase_006A54E8 : boss_bossBase {
    u8 pad124[0x130 - 0x124];
    Matrix turn;
    void *target;
    bool opened, moving;
    Handle handle;
    Track track;
    bool ready;
    s32 switches[1];

    boss_bossBase_006A54E8();
};

/* matching device: pack each pair of scalar words before combining the halves. The const parameters place the
   constants straight into the packs. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

/* matching device: the explicit copy keeps the working matrix and its result in separate stack slots. */
static inline Matrix identity()
{
    Matrix m;
    func_00441F40(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

extern "C" void boss_bossBase_006A54E8_construct(boss_bossBase_006A54E8 *p, const Name *name, void *target)
{
    boss_bossBase_construct_base(p, name, vec4(0.0f, 0.0f, 0.0f, 0.0f), 6);
    *(void ***)p = boss_bossBase_006A54E8_vtable;
    /* matching device: keep the track address for the call after the setup. */
    Track *track = &p->track;
    func_00441F40(&p->turn);
    p->target = target;
    p->handle.index = -1;
    p->handle.generation = -1;
    p->track.count = 0;
    p->track.f4 = 0.0f;
    p->track.limit = 1.0f;
    p->track.fC = 0.0f;
    p->track.f10 = 0.0f;
    func_0010A7A4(p->switches);
    Model *model = new Model(p, Octaword_fromText(D_006C2360));
    p->model = model;
    model->shown = false;
    model->active = false;
    func_0010EFE0(model, D_006C22C0);
    p->moving = false;
    p->turn = identity();
    func_00239624(track);
    func_0010A7FC(p->switches, func_0010F894(p->model), D_006C2530, D_006A5490, 2);
    p->ready = false;
    p->opened = false;
}
