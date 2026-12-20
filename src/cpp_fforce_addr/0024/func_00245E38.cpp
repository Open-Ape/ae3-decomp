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
Matrix *func_0023CE90(TransformSource *);
s32 func_0023C168(TransformSource *, TransformNode *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_002906C8(Matrix *, void *, void *);
}

extern "C" s32 func_00245E38(Group *group, void *arg)
{
    if (!(group->end - group->begin))
        return 0;

    Matrix *transforms = func_0023CE90(group->model);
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
            index = func_0023C168(group->model, *it);
            if (index < 0)
                index = 0;
        }
        (*it)->index = index;
        Matrix *transform = &transforms[index];
        Matrix result;
        func_00441F40(&result);
        func_00441F70(&result, &base, transform);
        func_002906C8(&result, (*it)->data, arg);
    }
    ++it;
    goto next;
}
