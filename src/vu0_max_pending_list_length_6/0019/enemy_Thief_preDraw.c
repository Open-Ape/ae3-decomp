/* matching device: -mvu0-use-vf1-vf31 permits masked row updates. */
/* matching device: --param max-pending-list-length=6 interleaves the two matrices. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Thief.h"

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
void enemySound_keepAlive(void *, s128 *, f32);

/* Applies texture and transform changes, prepares the key and puppet for drawing and keeps any active movement sound
 * alive. */
s32 enemy_Thief_preDraw(enemy_Thief *self)
{
    Matrix out, source, scale, tmp;
    void *obj, *sourceObj;
    s128 initial;
    f32 factor;

    {
        s32 offset = self->unknown_86C * 8;
        s32 arg = self->unknown_870;
        s32 *target = (s32 *)self->body;
        u8 *base = self;
        Puppet_replaceTextureNumber(target, arg, M2C_FIELD(base + offset, s32 *, 0x860));
    }
    {
        s32 offset = self->unknown_8C4 * 8;
        s32 arg = self->unknown_8C8;
        s32 *target = (s32 *)self->body;
        u8 *base = self;
        Puppet_replaceTextureNumber(target, arg, M2C_FIELD(base + offset, s32 *, 0x8B8));
    }
    Zenmai_preDraw((u8 *)self + 0x760);
    Puppet_onLocalMatricesChanged(self->body);
    obj = self->body;
    initial = self->unknown_90;
    factor = getEnemyScale();
    sourceObj = self->unknown_1C;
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
    Puppet_getMarkMatrix(self->body, self->unknown_30, (s128 *)((u8 *)self + 0x40));
    s128 point = M2C_FIELD(self->body, s128 *, 0x40);
    enemySound_keepAlive(&self->handle, &point, 1.0f);
    return 0;
}
