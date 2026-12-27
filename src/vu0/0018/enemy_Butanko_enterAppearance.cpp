/* matching device: -mvu0-use-vf1-vf31 keeps the position difference in VU0 registers. */
#include "common.h"
#include "game/enemies/enemy_Butanko.h"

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

extern "C" {
extern const void *enemy_Butanko_AppearanceJumpContinuation_vtable;
extern s8 D_00732B60;
extern Handler_0018DD84 D_00732B68;
v4si butanko_findGround(const v4si *track) throw();
void enemy_Butanko_jumpTo(enemy_Butanko *self, Vec_0018DD84 *pos, f32 h) throw();
void Puppet_play(Model_0018DD84 *m, s32 a, s32 b, s32 c) throw();
}

/* Jumps to the landing point with extra height for the elevation difference and starts the appearance motion. */
extern "C" s32 enemy_Butanko_enterAppearance(enemy_Butanko *self)
{
    if (!D_00732B60) {
        D_00732B68.vt = &enemy_Butanko_AppearanceJumpContinuation_vtable;
        D_00732B60 = 1;
    }
    v4si tmp = butanko_findGround((v4si *)&self->track);
    Model_0018DD84 *model = (Model_0018DD84 *)self->body;
    Vec_0018DD84 pos;
    pos.v = (v4sf)tmp;
    /* matching device: load the model before transferring the point to VU0. */
    asm("" : "+r"(model));
    Vec_0018DD84 d = pos - model->pos;
    f32 h = ((Cfg_0018DD84 *)self->param)->height;
    *(Handler_0018DD84 **)&self->handler = &D_00732B68;
    *(s32 *)&self->mover_handler = 0;
    f32 dy = GetX(__builtin_mips5900_prot3w((v4si)d.v));
    enemy_Butanko_jumpTo(self, &pos, __builtin_fabsf(dy) + h);
    s32 id = InfoId((Res_0018DD84 *)self->table, 18);
    Puppet_play((Model_0018DD84 *)self->body, id, 0, 0);
    return 0;
}
