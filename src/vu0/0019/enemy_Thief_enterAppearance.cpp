/* matching device: -mvu0-use-vf1-vf31 keeps the position difference in VU0 registers. */
#include "common.h"
#include "game/enemies/enemy_Thief.h"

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

extern "C" {
extern const void *enemy_Thief_AppearanceJumpContinuation_vtable;
extern s8 D_00732E80;
extern Handler_0019228C D_00732E88;
v4si thief_findGround(const v4si *track) throw();
void enemy_Thief_jumpTo(enemy_Thief *self, Vec_0019228C *pos, f32 h) throw();
void Puppet_play(Model_0019228C *m, s32 a, s32 b, s32 c) throw();
}

/* Jumps to the ground target with extra height for the elevation difference and starts the appearance motion. */
extern "C" s32 enemy_Thief_enterAppearance(enemy_Thief *self)
{
    if (!D_00732E80) {
        D_00732E88.vt = &enemy_Thief_AppearanceJumpContinuation_vtable;
        D_00732E80 = 1;
    }
    v4si tmp = thief_findGround((v4si *)&self->track);
    Model_0019228C *model = (Model_0019228C *)self->body;
    Vec_0019228C pos;
    pos.v = (v4sf)tmp;
    /* matching device: load the model before transferring the point to VU0. */
    asm("" : "+r"(model));
    Vec_0019228C d = pos - model->pos;
    f32 h = ((Cfg_0019228C *)self->param)->height;
    *(Handler_0019228C **)&self->handler = &D_00732E88;
    *(s32 *)&self->mover_handler = 0;
    f32 dy = GetX(__builtin_mips5900_prot3w((v4si)d.v));
    enemy_Thief_jumpTo(self, &pos, __builtin_fabsf(dy) + h);
    s32 id = InfoId((Res_0019228C *)self->table, 5);
    Puppet_play((Model_0019228C *)self->body, id, 0, 0);
    return 0;
}
