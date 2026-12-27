/* matching device: -fforce-addr holds the matrix addresses across calls. */
#include "common.h"

/* The transforms are four quadwords. Entries cache a transform index at 0x28. */
struct Matrix {
    u128 row[4];
    Matrix() {}
    Matrix(const Matrix &m) {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};
struct TransformNode { u8 pad[0x20]; void *data; s32 field24, index; };
struct TransformSource { u8 pad[0x80]; Matrix transform; };
struct Group { TransformSource *model; TransformNode **begin, **end; };

extern "C" {
Matrix *Animator_getModelMtxArray(TransformSource *);
s32 Animator_findNode(TransformSource *, TransformNode *);
void Matrix_construct(Matrix *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void collisionWorld_add(Matrix *, void *, void *);
}

/* Enters all meshes of the model into the collision world of this frame, each at the present place of its node;
 * returns 0 if there are none. */
extern "C" s32 ModelCollisionImpl_submit(Group *group, void *arg)
{
    if (!(group->end - group->begin))
        return 0;

    Matrix *transforms = Animator_getModelMtxArray(group->model);
    Matrix base(group->model->transform);
    TransformNode **it = group->begin;
next:
    if (it != group->end)
        goto item;
    /* matching device: keep the success exit before the loop body. */
    asm("" ::: "memory");
    return 1;
item:
    {
        s32 index = (*it)->index;
        if (index < 0) {
            index = Animator_findNode(group->model, *it);
            if (index < 0)
                index = 0;
        }
        (*it)->index = index;
        Matrix *transform = &transforms[index];
        Matrix result;
        Matrix_construct(&result);
        Matrix_multiply(&result, &base, transform);
        collisionWorld_add(&result, (*it)->data, arg);
    }
    ++it;
    goto next;
}
