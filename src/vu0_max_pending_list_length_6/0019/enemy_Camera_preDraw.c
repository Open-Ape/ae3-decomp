/* matching device: -mvu0-use-vf1-vf31 permits masked row updates. */
/* matching device: --param max-pending-list-length=6 interleaves the two matrices. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Camera.h"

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
s32 enemy_CameraLook_preDraw(void *);
void Puppet_onLocalMatricesChanged(void *);
void Puppet_preDraw(void *);
s32 Puppet_getMarkMatrix(void *, s32, s128 *);
void enemySound_keepAlive(void *, s128 *, f32);

typedef struct { s128 lo, hi; } Name;
typedef struct Obj Obj;
struct Obj {
    struct {
        void *pad[2];
        s32 (*lookup)(Obj *, s128);
    } *vt;
};

Obj *entities_find(Name *);
void Octaword_fromText(Name *, const char *);
void collision_addSphere(s32, s128, f32, s32, s32);
extern s128 D_006D2790;

/* Resolves any pending manager name, prepares textures, joints and puppet placement, refreshes the center mark and
 * registers a 10-unit collision sphere before drawing. */
s32 enemy_Camera_preDraw(enemy_Camera *self)
{
    Name cleared;
    Matrix out, source, scale, tmp;
    void *obj, *sourceObj;
    s128 initial;
    f32 factor;
    s32 empty = 0;

    /* matching device: test each quadword with the packed zero comparison. */
    s32 lo = emptyNameAsm4(self->unknown_790);
    Name *name = (Name *)(&self->unknown_790);
    if (lo)
        empty = emptyNameAsm4(self->unknown_7A0) != 0;
    if (!(empty & 0xFF)) {
        Obj *o = entities_find(name);
        self->unknown_10 = o->vt->lookup(o, D_006D2790);
        Octaword_fromText(&cleared, 0);
        *(Name *)&self->unknown_790 = cleared;
    }

    {
        s32 offset = self->unknown_8FC * 8;
        s32 arg = self->unknown_900;
        s32 *target = (s32 *)self->body;
        u8 *base = self;
        Puppet_replaceTextureNumber(target, arg, M2C_FIELD(base + offset, s32 *, 0x8F0));
    }
    {
        s32 offset = self->unknown_954 * 8;
        s32 arg = self->unknown_958;
        s32 *target = (s32 *)self->body;
        u8 *base = self;
        Puppet_replaceTextureNumber(target, arg, M2C_FIELD(base + offset, s32 *, 0x948));
    }
    Zenmai_preDraw((u8 *)self + 0x7F0);
    enemy_CameraLook_preDraw(&self->unknown_660);
    Puppet_onLocalMatricesChanged(self->body);
    obj = self->body;
    initial = self->unknown_80;
    factor = getEnemyScale();
    sourceObj = self->state;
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
    Puppet_preDraw(self->body);
    Puppet_getMarkMatrix(self->body, self->unknown_20, (s128 *)((u8 *)self + 0x30));
    collision_addSphere(1, self->unknown_60, 10.0f, self->unknown_4, 0);
    s128 point = M2C_FIELD(self->body, s128 *, 0x40);
    enemySound_keepAlive(&self->handle, &point, 1.0f);
    return 0;
}
