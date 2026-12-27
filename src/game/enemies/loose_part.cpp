/*
 * LoosePart: a part of a destroyed machine that falls and rolls by itself.
 */
#include "game/enemies/loose_part.h"
#include "game/enemies/matrix_functions.h"

extern "C" {
extern f32 game_pictureTime;                          /* seconds since the last frame */

EnemyMatrix *Puppet_getMatrix(Puppet *puppet);     /* the model in the world */
EnemyMatrix *Puppet_getNodeMatrices(Puppet *puppet);     /* the nodes in the space of the model */

/* The functions of the ball. */
void SoftBall_place(PartBall *self, const EnemyMatrix *matrix);      /* begins as a ball of radius 1, moved by this matrix */
void SoftBall_getScaledMatrix(const PartBall *self, EnemyMatrix *out);         /* the matrix that would make it from such a ball */
void SoftBall_move(PartBall *self);                                 /* adds the movements to the positions */
void SoftBall_addVelocity(PartBall *self, s128 change);                    /* adds this to all movements */
void SoftBall_keepShape(PartBall *self, f32 share);                      /* pulls the points towards their right distances */
void SoftBall_follow(PartBall *self, const PartBall *next);           /* takes over the new positions; the movements follow */
s32 SoftBall_collide(PartBall *self, PartBall *old, s32 pushesBack, struct Entity *owner, s32); /* looks for the ground */
}

extern "C" {
void LoosePart_release(LoosePart *self)
{
    if (self->puppet) {
        /* The matrix that makes the ball of the part from a ball of radius 1 around the origin of the node. */
        EnemyMatrix shape = scaleMatrix(getW(*self->shape));
        shape.row[3] = asPoint(*self->shape);
        EnemyMatrix *world = Puppet_getMatrix(self->puppet);
        EnemyMatrix *nodes = Puppet_getNodeMatrices(self->puppet);
        EnemyMatrix ball = *world * nodes[self->node] * shape;
        SoftBall_place(&self->ball, &ball);
        self->isLoose = true;
    }
}

void LoosePart_preDraw(LoosePart *self)
{
    if (self->isLoose) {
        if (self->ball.contacts >= LoosePart::CONTACTS_UNTIL_GONE) {
            u128 zero = (u128)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
            EnemyMatrix &node = Puppet_getNodeMatrices(self->puppet)[self->node];
            node.row[0] = zero;
            node.row[1] = zero;
            node.row[2] = zero;
        } else {
            EnemyMatrix matrix;
            SoftBall_getScaledMatrix(&self->ball, &matrix);
            EnemyMatrix shape = scaleMatrix(getW(*self->shape));
            shape.row[3] = asPoint(*self->shape);
            shape = invert(shape);
            EnemyMatrix toModel = invert(*Puppet_getMatrix(self->puppet));
            matrix = toModel * matrix;
            Puppet_getNodeMatrices(self->puppet)[self->node] = matrix * shape;
        }
    }
}

void LoosePart_update(LoosePart *self)
{
    if (self->isLoose && self->ball.contacts < LoosePart::CONTACTS_UNTIL_GONE) {
        f32 fall = game_pictureTime * 3.92f;
        PartBall next = self->ball;
        SoftBall_addVelocity(&next, m2c_ee_vec4_bits(0.0f, -fall, 0.0f, 1.0f));
        SoftBall_move(&next);
        f32 share = 0.26f / next.radius;
        for (s32 i = 2; i >= 0; --i)
            SoftBall_keepShape(&next, share);
        SoftBall_collide(&next, &self->ball, 1, self->puppet->owner, 0);
        SoftBall_follow(&self->ball, &next);
    }
}
}
