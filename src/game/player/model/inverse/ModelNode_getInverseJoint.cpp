/* Belongs to model.cpp. Alone because of its build.flags, which order the stores of the rows. */
#include "game/player/player.h"

/* An AxisMatrix whose rows are vectors of words. */
struct Rows {
    VecWords x, y, z, position;
};

extern "C" Rows *Matrix_invert(Rows *inverse, const Rows *matrix);

/* The inverse of ModelNode_getJoint: from the model to the joint. Without a joint it changes nothing. */
extern "C" Rows *ModelNode_getInverseJoint_into(Rows *out, ModelNode *self, s32 joint) asm("ModelNode_getInverseJoint");
extern "C" Rows *ModelNode_getInverseJoint_into(Rows *out, ModelNode *self, s32 joint)
{
    Rows m;
    if (self->model == 0 || joint < 0) {
        /* matching device: vf0 as a variable of this block. */
        register Vec unit asm("vf0");
        VecPairs zeros = (VecPairs)(u128)0;
        Matrix_construct(&m);
        VecPairs w = __builtin_mips5900_pcpyud(zeros, (VecPairs)__builtin_mips5900_prot3w((VecWords)unit));
        VecPairs y = __builtin_mips5900_pcpyud(w, zeros);
        /* matching device: retain the fourth row through the second row calculation. */
        asm("" : "+r"(w) : "r"(y));
        out->y = (VecWords)y;
        /* matching device: store the second row before the rotations. */
        asm("" : "+r"(y) : "m"(out->y));
        VecWords x = __builtin_mips5900_prot3w((VecWords)y);
        VecWords z = __builtin_mips5900_prot3w(x);
        /* matching device: finish rotating before reusing the second row. */
        asm("" : "+r"(y) : "r"(z));
        out->z = z;
        m.y = (VecWords)y;
        /* matching device: delay the remaining stores until the local row is written. */
        asm("" : "+r"(w), "+r"(x) : "m"(m.y));
        out->position = (VecWords)w;
        out->x = x;
        m.position = (VecWords)w;
        m.x = x;
        m.z = z;
    } else {
        const Rows *source = (const Rows *)ModelNode_getJoint(self, joint);
        Matrix_construct(&m);
        Rows *p = Matrix_invert(&m, source);
        out->x = p->x;
        /* matching device: finish copying x before fetching y. */
        asm("" : "+r"(p) : "m"(out->x));
        out->y = p->y;
        /* matching device: finish copying y before fetching z. */
        asm("" : "+r"(p) : "m"(out->y));
        out->z = p->z;
        out->position = p->position;
    }
    return out;
}
