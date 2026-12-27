/*
 * Zenmai: the wind-up key on the back of an enemy.
 */
#include "game/enemies/zenmai.h"
#include "game/enemies/matrix_functions.h"

using simd::Octaword;
using simd::Vector;

/* A loose piece: here only what the key needs of it. */
struct Debris {
    enum { OVER = 4 };

    u8 pad00[0x4C];
    s32 state;                          /* 0x4C */
};

extern "C" {
Octaword Octaword_fromText(const char *text) throw();

s32 Puppet_findNode(Puppet *puppet, Octaword *node, s32) throw(); /* the number of a node; -1: there is none */
EnemyMatrix *Puppet_getLocalMatrices(Puppet *puppet) throw();     /* the matrices of all nodes in the space of their parents */
EnemyMatrix *Puppet_getNodeMatrices(Puppet *puppet);             /* and in the space of the model */
void Puppet_onNodeMatricesChanged(Puppet *puppet);                     /* after changes in them */
EnemyMatrix *Puppet_getMatrix(Puppet *puppet);             /* the model in the world */

void Debris_update(Debris *self);                       /* one frame of a loose piece */
EnemyMatrix Debris_getMatrix(Debris *self);                /* where it is */
/* Makes a loose piece, if there is none yet. direction has no effect. pivot: from its position to the point around which it
 * turns. */
void EnemyDebris_addPiece(EnemyDebris *self, s32 piece, s32 kind, s128 position, s128 direction, s128 pivot);
void Pulse_update(KeySpinner *self);                   /* one frame of the turning and beating */
}

static inline void setRows(EnemyMatrix &m, u128 x, u128 y, u128 z, u128 position)
{
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = position;
}

/* Rotations around one axis. */
static inline EnemyMatrix rotationX(f32 angle)
{
    EnemyMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = (u128)makeVector(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    setRows(m, x, y, z, position);
    return EnemyMatrix(m);
}

static inline EnemyMatrix rotationY(f32 angle)
{
    EnemyMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = (u128)makeVector(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    setRows(m, x, y, z, position);
    return EnemyMatrix(m);
}

static inline EnemyMatrix rotationZ(f32 angle)
{
    EnemyMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = (u128)makeVector(c, s, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    setRows(m, x, y, z, position);
    return EnemyMatrix(m);
}

/* The matrix that makes everything as small as a point. */
static inline EnemyMatrix hiddenMatrix()
{
    /* matching device: keep the zero across the constructor of the matrix. */
    register f32 zero asm("s0") = 0.0f;
    EnemyMatrix m;
    m2c_ee_v4si pair;
    /* matching device: build the zero vector in the general registers, and before it is spread. */
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(zero));
    u128 quad = (u128)__builtin_mips5900_ppacw(pair, pair);
    asm("" : "+r"(quad));
    Floats v = (Floats)quad;
    setDiagonal(m, v);
    return EnemyMatrix(m);
}

/* A direction in the space of a node. */
struct NodeAxis {
    s128 quad;

    NodeAxis(f32 x, f32 y, f32 z) { quad = makeVector(x, y, z, 0.0f); }
};

/* The matrix of a node. matching device: the offset is added first. */
static inline EnemyMatrix *nodeAt(s32 node, EnemyMatrix *matrices)
{
    return (EnemyMatrix *)(((u32)node << 6) + (u32)matrices);
}

/* The same for the result. matching device: in s3, so that the three rotations share their end. */
static inline EnemyMatrix *resultAt(EnemyMatrix *matrices, Zenmai *self)
{
    register EnemyMatrix *out asm("s3") = (EnemyMatrix *)(((u32)self->node << 6) + (u32)matrices);
    asm("" : "+r"(out));
    return out;
}

extern "C" {
void Zenmai_initialize(Zenmai *self, Puppet *puppet, const char *node, s32 axis, EnemyDebris *debris)
{
    s32 *number = &self->node;
    self->puppet = puppet;
    Octaword name = Octaword_fromText(node);
    *number = Puppet_findNode(puppet, &name, 0);
    if (*number < 0) {
        self->puppet = 0;
        return;
    }
    self->axis = axis;
    self->shown = false;
    EnemyMatrix *matrices = Puppet_getLocalMatrices(puppet);
    self->isGone = true;
    self->debris = debris;
    self->angle = 0.0f;
    self->direction = 0.0f;
    self->rest = matrices[*number];
    NodeFilter_initialize(&self->onlyKey, puppet, number, 1);
}

void Zenmai_preDraw(Zenmai *self)
{
    if (!self->puppet)
        return;
    EnemyMatrix *local = Puppet_getLocalMatrices(self->puppet);
    if (self->debris) {
        bool changed = false;
        NodeFilter *filter = &self->onlyKey;
        if (!self->onlyKey.showsAll) {
            NodeFilter_apply(filter);
            changed = true;
        }
        Debris *key = self->debris->pieces[EnemyDebris::KEY];
        if (key) {
            EnemyMatrix *nodes = Puppet_getNodeMatrices(self->puppet);
            if (self->isGone) {
                EnemyMatrix *out = nodeAt(self->node, nodes);
                *out = hiddenMatrix();
                self->matrix = *(EnemyMatrix *)((u32)nodes + ((u32)self->node << 6));
            } else {
                /* From the world into the space of the model. A key on the ground is larger than one on a back. */
                EnemyMatrix *out = nodeAt(self->node, nodes);
                *out = (invert(*Puppet_getMatrix(self->puppet)) * Debris_getMatrix(key)) *
                    scaleMatrix(__builtin_mips5900_vmulf(15, floats(self->puppet->scale), 1.75f, floats(self->puppet->scale)));
                self->matrix = *(EnemyMatrix *)((u32)nodes + ((u32)self->node << 6));
            }
            changed = true;
        }
        if (changed) {
            Puppet_onNodeMatricesChanged(self->puppet);
            return;
        }
    } else {
        EnemyMatrix *nodes = Puppet_getNodeMatrices(self->puppet);
        self->matrix = *nodeAt(self->node, nodes);
    }

    if (self->shown) {
        switch (self->axis) {
        case 0:
            *resultAt(local, self) = self->rest * rotationX(self->angle) * scaleMatrix(self->spinner.scale);
            break;
        case 1:
            *resultAt(local, self) = self->rest * rotationY(self->angle) * scaleMatrix(self->spinner.scale);
            break;
        case 2:
            *resultAt(local, self) = self->rest * rotationZ(self->angle) * scaleMatrix(self->spinner.scale);
            break;
        }
    } else {
        EnemyMatrix *out = nodeAt(self->node, local);
        *out = *out * scaleMatrix(0.0f);
    }
}

void Zenmai_update(Zenmai *self)
{
    if (self->puppet == 0)
        return;
    if (!self->shown)
        return;
    /* matching device: keep self live here. */
    asm volatile("" : : "r"(self));
    EnemyDebris *debris = self->debris;
    Debris *key;
    if (debris != 0 && (key = debris->pieces[EnemyDebris::KEY]) != 0) {
        Debris_update(key);
        if (key->state != Debris::OVER)
            return;
        if (self->isGone)
            return;
        if (self->listener)
            self->listener->onGone(self);
        self->shown = false;
        self->isGone = true;
    } else {
        Pulse_update(&self->spinner);
        f32 &out = self->angle;
        f32 angle;
        if (self->direction < 0.0f)
            angle = -self->spinner.angle;
        else
            angle = self->spinner.angle;
        out = angle;
    }
}

void Zenmai_show(Zenmai *self, s32 shown)
{
    *(u8 *)&self->shown = shown;
}

void Zenmai_showBody(Zenmai *self, s32 shown)
{
    *(u8 *)&self->onlyKey.showsAll = shown;
}

void Zenmai_setDirection(Zenmai *self, f32 direction)
{
    self->direction = direction;
}

void Zenmai_fallOff(Zenmai *self)
{
    if (!self->debris)
        return;
    EnemyMatrix *nodes = Puppet_getNodeMatrices(self->puppet);
    static NodeAxis axes[3] = { NodeAxis(-1.0f, 0.0f, 0.0f), NodeAxis(0.0f, -1.0f, 0.0f), NodeAxis(0.0f, 0.0f, -1.0f) };
    Puppet *puppet = self->puppet;
    s128 direction = puppet->direction.quad;
    s128 pivot = scaleQuad(axes[self->axis].quad, 1.75f);
    EnemyMatrix *world = Puppet_getMatrix(puppet);
    EnemyMatrix matrix = *world * nodes[self->node];
    EnemyDebris_addPiece(self->debris, EnemyDebris::KEY, 2, matrix.row[3].quad, direction, pivot);
    self->isGone = false;
}

u128 Zenmai_getPosition(Zenmai *self)
{
    EnemyMatrix *world = Puppet_getMatrix(self->puppet);
    EnemyMatrix matrix;
    Matrix_multiply(&matrix, world, &self->matrix);
    return matrix.row[3];
}
}
