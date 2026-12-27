/* matching device: -mvu0-use-vf1-vf31 permits masked row updates. */
/* matching device: --param max-pending-list-length=6 interleaves the two matrices. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Butanko.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
/* matching device: use the homogeneous VU row. */
register Vec vf0 asm("vf0");

s32 Puppet_replaceTextureNumber(s32 *, s32, s32);
f32 getEnemyScale(void);
void Debris_getMatrix(Matrix *, void *);
void Matrix_construct(void *);
Vec *Matrix_multiply(Vec *, Vec *, Vec *);
s32 Puppet_setMatrix(void *, Vec *);
void Zenmai_preDraw(void *);
void Puppet_onLocalMatricesChanged(void *);
void Puppet_preDraw(void *);
s32 Puppet_getMarkMatrix(void *, s32, s128 *);
Matrix Puppet_markMatrixByName(void *, void *);
s32 Puppet_isOnScreen(void *, s32);
void collision_addSphere(s32, s128, f32, s32, s32);
void NavMover_draw(void *);
extern u8 D_00732730[];
extern u8 preference_enemy_debug, preference_hideAll;

/* The update slot and the state address follow the virtual call at offset 0x54. */
typedef struct Obj Obj;
struct Obj {
    struct {
        u8 pad[0x54];
        s32 (*update)(Obj *, void *);
    } *vt;
};

/* Prepares textures, scale, debris transform and wind-up key, draws the helmet at its mark in mode 1 and registers the
 * 10-unit collision sphere. */
s32 enemy_Butanko_preDraw(enemy_Butanko *self)
{
    Matrix out, source, scale, tmp;
    void *obj, *sourceObj;
    s128 initial;
    f32 factor;

    {
        s32 offset = self->unknown_CCC * 8;
        s32 arg = self->unknown_CD0;
        s32 *target = (s32 *)self->body;
        u8 *base = self;
        Puppet_replaceTextureNumber(target, arg, M2C_FIELD(base + offset, s32 *, 0xCC0));
    }
    {
        s32 offset = self->unknown_D24 * 8;
        s32 arg = self->unknown_D28;
        s32 *target = (s32 *)self->body;
        u8 *base = self;
        Puppet_replaceTextureNumber(target, arg, M2C_FIELD(base + offset, s32 *, 0xD18));
    }
    obj = self->body;
    initial = self->unknown_80;
    factor = getEnemyScale();
    sourceObj = self->unknown_D90;
    M2C_FIELD(obj, Vec *, 0x80) = __builtin_mips5900_vmulf(15, (Vec)initial, factor, (Vec)initial);
    if (sourceObj) {
        Vec input, x, y, z;
        /* matching device: share vf1 across the three row masks. */
        register Vec v asm("vf1");
        Debris_getMatrix(&source, sourceObj);
        input = M2C_FIELD(self->body, Vec *, 0x80);
        Matrix_construct(&tmp);
        /* Leave only one input component in each of the first three rows. */
        v = input;
        scale.row[3] = vf0;
        tmp.row[3] = vf0;
        x = __builtin_mips5900_vsub(14, v, v, v);
        y = __builtin_mips5900_vsub(13, v, v, v);
        z = __builtin_mips5900_vsub(11, v, v, v);
        tmp.row[0] = x;
        scale.row[0] = x;
        scale.row[1] = y;
        tmp.row[2] = z;
        scale.row[2] = z;
        tmp.row[1] = y;
        Matrix_construct(&out);
        /* matching device: pass the source matrix in a1. */
        register Vec *src asm("a1") = source.row;
        /* matching device: keep a1 live after setting up the output. */
        asm("" : "+r"(src));
        Matrix_multiply(out.row, src, scale.row);
        Puppet_setMatrix(self->body, out.row);
    }
    Zenmai_preDraw((u8 *)self + 0x7D0);
    if (!self->unknown_D94)
        Puppet_onLocalMatricesChanged(self->body);
    Puppet_preDraw(self->body);
    Puppet_getMarkMatrix(self->body, self->unknown_28, (s128 *)((u8 *)self + 0x30));
    if (self->mode == 1) {
        void *extra;
        Obj *o;
        u8 *state = &self->unknown_8A0;
        tmp = Puppet_markMatrixByName(self->body, D_00732730);
        extra = self->unknown_8BC;
        if (extra)
            Puppet_setMatrix(extra, tmp.row);
        o = self->unknown_8A0;
        o->vt->update(o, state);
        if (self->unknown_C74) {
            void *body = self->body;
            M2C_FIELD(body, u8 *, 0x176) = Puppet_isOnScreen(self->unknown_8BC, 0) ^ 1;
        }
    }
    collision_addSphere(1, self->unknown_60, 10.0f, (s32)self->owner, 0);
    s32 enabled = 0;
    if (preference_enemy_debug)
        enabled = !preference_hideAll;
    if (enabled & 0xFF)
        NavMover_draw(&self->unknown_3D0);
    return 0;
}
