/* matching device: -mvu0-use-vf1-vf31 for the vector offset. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
/* Position and query fields inferred from the vector add and the two calls on the same subobject. */
struct Self {
    u8 pad[0x4D0];
    s128 pos;
    u8 pad4E0[0x1A4];
    u8 query[8];
};

extern "C" {
extern const Name D_00716510;
s32 MessagePipe_takeName(void *, const Name &, Name *);
void *func_00207574(Name *);
s32 func_00371DE4(void *);
/* The wrapper forwards the float argument to func_004D2DF4 in f12. */
void func_00207650(s32, s128, s128, s32, s32, s32, f32);
void func_0037B540(Self *, void *);

void func_005C2F40(Self *self)
{
    Name result;
    Name key = D_00716510;
    if (MessagePipe_takeName(self->query, key, &result)) {
#ifdef VERSION_SCPS_15096
        Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 1.0f);
        Vec pos = (Vec)self->pos;
        s128 point = (s128)__builtin_mips5900_vadd(15, pos, offset, pos);
        s128 unit = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
        func_00207650(0, point, unit, (s32)func_00207574(&result), 1, 0, 0.0f);
#else
        void *object = func_00207574(&result);
        /* matching device: reuse the packed upper lanes for the two vectors. */
        s128 unit = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
        Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 1.0f);
        Vec pos = (Vec)self->pos;
        s128 point = (s128)__builtin_mips5900_vadd(15, pos, offset, pos);
        func_00207650(0, point, unit, func_00371DE4(object), 1, 0, 0.0f);
#endif
    }
    func_0037B540(self, self->query);
}
}
