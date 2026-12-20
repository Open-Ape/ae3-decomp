#include "m2c_ee_packed.h"

/* Virtual slots and frame fields are inferred from sampling and releasing the track. */
typedef float Vec __attribute__((vector_size(16)));
struct Frame { s128 pos; f32 x, y, z, w; s128 scale; };
struct Track {
    virtual void slot0() = 0;
    virtual void release() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Frame *, s32, f32) = 0;
};
struct Handle {
    Track *track;
    ~Handle() {
        if (track)
            track->release();
    }
};
struct Matrix { s128 row[4]; };
struct Self {
    u8 pad[0x190];
    s32 motion;
    u8 gap[12];
    Matrix world;
    u8 gap1E0[0x100];
    s128 position;
};

extern "C" {
void func_0025F5DC(Handle *, s32);
void func_00441F40(Matrix *);
Matrix *func_0047DAE4(Matrix *, Vec);
Matrix *func_00359E74(Matrix *, Vec);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);

s128 func_005D59A4(Self *self, f32 time)
{
    Frame frame;
    /* matching device: keep a copy of the sampled vector in the stack slot after the frame. */
    volatile s128 saved;
    Matrix result, local, rotation, scratch;
    Handle *handle = (Handle *)::operator new(sizeof(Handle));
    func_0025F5DC(handle, self->motion);
    handle->track->sample(&frame, 0x111, time);
    delete handle;

    s128 pos = frame.pos;
    saved = pos;
    /* matching device: pack the four rotation components from their scalar words. */
    s128 quat = m2c_ee_vec4_bits(frame.x, frame.y, frame.z, frame.w);
    func_00441F40(&rotation);
    local = *func_0047DAE4(&rotation, (Vec)pos);
    func_00441F40(&scratch);
    rotation = *func_00359E74(&scratch, (Vec)quat);
    func_00441F40(&result);
    func_00441F70(&result, &local, &rotation);
    s128 x = result.row[0];
    /* matching device: keep Y in t6 while the other three rows are loaded. */
    register s128 y asm("t6") = result.row[1];
    s128 z = result.row[2];
    s128 w = result.row[3];
    self->world.row[0] = x;
    self->world.row[1] = y;
    self->world.row[2] = z;
    self->world.row[3] = w;
    self->position = pos;
    return pos;
}
}
