/* matching device: -mvu0-use-vf1-vf31 enables the VU0 matrix transform. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar pairs without converting the floats. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Layouts and names are inferred from the accesses. */
struct Quad { f32 x, y, z, w; };
struct Pose { Quad position, rotation, scale; };
struct Matrix { u128 row[4]; };

/* The motion made by I3dMotionHandle_construct; only the slots used here are known. */
struct Motion {
    virtual ~Motion();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void sample(Pose *, s32, f32);
};
struct MotionHandle {
    Motion *motion;
    ~MotionHandle() { delete motion; }
};
struct View {
    u8 pad[0x30];
    u128 eye, target;
};
struct Camera {
    s32 index;
    u32 motions[16];
    f32 time;
    s32 f48;
    View *view;
};

extern "C" {
void I3dMotionHandle_construct(MotionHandle *, u32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);

/* Samples the current camera motion, then places the eye and a target 100 units along the view axis. */
void DemoCameraPlayer_moveCamera(Camera *self)
{
    Pose pose;
    MotionHandle *handle = (MotionHandle *)::operator new(sizeof(MotionHandle));
    I3dMotionHandle_construct(handle, self->motions[self->index]);
    handle->motion->sample(&pose, 0x111, self->time);
    delete handle;

    u128 eye = Pack(pose.position.x, pose.position.y, pose.position.z, pose.position.w);
    self->view->eye = eye;
    u128 rotation = Pack(pose.rotation.x, pose.rotation.y, pose.rotation.z, pose.rotation.w);

    /* matching device: copy the rows through vector locals into quadword fields. The transform then uses the VU0
       registers, and the load of the view pointer below does not wait for the row stores. */
    Matrix matrix, original;
    Matrix_construct(&original);
    const Matrix *rotated = Matrix_fromQuaternion(&original, rotation);
    Vec row0 = (Vec)rotated->row[0];
    matrix.row[0] = (u128)row0;
    Vec row1 = (Vec)rotated->row[1];
    matrix.row[1] = (u128)row1;
    Vec row2 = (Vec)rotated->row[2];
    matrix.row[2] = (u128)row2;
    Vec row3 = (Vec)rotated->row[3];
    matrix.row[3] = (u128)row3;

    Vec axis = (Vec)Pack(0.0f, 0.0f, 100.0f, 1.0f);
    Vec acc = __builtin_mips5900_vmulbc(15, row0, axis, 1, axis);
    acc = __builtin_mips5900_vmaddbc(15, acc, row1, axis, 2, axis);
    acc = __builtin_mips5900_vmaddbc(15, acc, row2, axis, 4, axis);
    Vec offset = __builtin_mips5900_vmaddbc(15, acc, row3, axis, 8, axis);
    self->view->target = (u128)__builtin_mips5900_vsub(15, (Vec)eye, offset, (Vec)eye);
}
}
