/* Per-frame update: moves the attached model with its bone and keeps the change since the last frame.
 * Built with -mvu0-use-vf1-vf31 for the identity matrix from vf0. */
#include "game/entity/CollidableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };

struct Matrix;
struct Skeleton;
extern "C" {
void Matrix_construct(Matrix *) throw();
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *) throw();
Matrix *Matrix_invert(Matrix *, const Matrix *) throw();
}

struct Matrix {
    s128 row[4];
    enum Raw { kRaw };
    Matrix(Raw) {}
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix Inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*Matrix_invert(&m, &a));
}

/* Layouts inferred from the constructor at 005CF714 and the calls. Names are guesses. */
struct Listener { s32 (**vt)(Listener *, void *); };
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };

static inline bool HasNoBone(const CollidableEntity *self, s32 first) { return first && emptyName(self->settings.bone.hi); }

extern "C" {
void Timer_advance(f32 *, f32);
void playEffectFromMessage(CollidableEntity *, void *);
Matrix *Animator_getLocalMtxArray(Skeleton *);
s32 Animator_findNode(Skeleton *, const Name *);
const Matrix *EntityTransform_makeMatrix(void *);
void CollidableEntity_update(CollidableEntity *self);
}

void CollidableEntity_update(CollidableEntity *self)
{
    ++self->frames;
    Timer_advance(&self->time, 1.0f);
    playEffectFromMessage(self, self->messages);
    if (self->settings.listener)
        ((Listener *)self->settings.listener)->vt[1]((Listener *)self->settings.listener, &self->event);

    Matrix local(Matrix::kRaw);
    const Name *bone = (const Name *)&self->settings.bone;
    s32 first;
    {
        /* Identity matrix, built in a scratch copy and in the result. */
        Matrix scratch;
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        local.row[0] = x;
        scratch.row[3] = w;
        scratch.row[1] = y;
        local.row[1] = y;
        local.row[3] = w;
        u64 mask = equalWords(bone->q[0], 0);
        /* matching device: the row operands place the last matrix stores around
         * the first half of the empty-name test. */
        __asm__("nor %0,$0,%1" : "=r"(mask) : "r"(mask), "m"(local.row[2]));
        local.row[2] = z;
        __asm__("sltiu %0,%1,1" : "=r"(first)
                : "r"(mask), "m"(local.row[2]), "m"(scratch.row[0]), "m"(scratch.row[2]));
        scratch.row[0] = x;
        scratch.row[2] = z;
    }
    if (!HasNoBone(self, first)) {
        Skeleton *skeleton = ((Model *)self->model)->skeleton;
        if (skeleton) {
            Matrix *bones = Animator_getLocalMtxArray(skeleton);
            s32 index = Animator_findNode(skeleton, bone);
            if (index >= 0) {
                local.row[0] = bones[index].row[0];
                local.row[1] = bones[index].row[1];
                local.row[2] = bones[index].row[2];
                local.row[3] = bones[index].row[3];
            }
        }
    }
    Matrix world(*EntityTransform_makeMatrix(&self->settings.transform) * local);
    Matrix change(world * Inverse(*(Matrix *)self->world));
    *(Matrix *)self->drag = change;
    *(Matrix *)self->world = world;
}
