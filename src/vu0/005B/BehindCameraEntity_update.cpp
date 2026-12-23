/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "game/entity/BehindCameraEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix { s128 row[4]; };
/* The camera: where it is and what it looks at. */
struct Camera { u8 pad[0x30]; s128 position, target; };

extern "C" {
extern const char D_00715EE0[];
extern const char D_00715EE8[];
s128 func_0037A948();
s128 func_0037ACFC();
s128 func_0044BE04(s128);
f32 func_004748AC(s128, s128);
s128 func_0044C3C8(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00468E24(Matrix *, s128);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
s32 MessagePipe_takeText(void *, const char *);
void func_0020BD78(void *, s32, f32);
/* matching device: the definition takes no second integer argument; this caller clears a1. */
void func_0020BC3C(void *, s32, f32);
void *func_003216BC();
}

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(s128 from, s128 to)
{
    f32 dot = func_004748AC(from, to) + 1.0f;
    Vec axis = Cross((Vec)from, (Vec)to);
    f32 length = __builtin_sqrtf(dot + dot);
    axis = Scale(axis, 1.0f / length);
    return func_0044C3C8((s128)axis, length * 0.5f);
}

static inline Matrix RotationMatrix(s128 rotation)
{
    Matrix scratch;
    func_00441F40(&scratch);
    return *func_00359E74(&scratch, rotation);
}

extern "C" void BehindCameraEntity_update(BehindCameraEntity *self)
{
    self->frames++;
    s128 origin = func_0037A948();
    {
        Camera *camera = (Camera *)self->camera;
        Matrix turn = RotationMatrix(Rotation(packLowFirst(0.0f, 0.0f, 1.0f, 0.0f), func_0044BE04(func_0037ACFC())));
        camera->position = raw(Add((Vec)origin, (Vec)func_00468E24(&turn, func_0044BD3C(self->startX, self->startY, self->startZ, 1.0f))));
    }
    {
        Camera *camera = (Camera *)self->camera;
        Matrix turn = RotationMatrix(Rotation(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044BE04(func_0037ACFC())));
        camera->target = raw(Add((Vec)origin, (Vec)func_00468E24(&turn, func_0044BD3C(self->endX, self->endY, self->endZ, 1.0f))));
    }
    if (!self->on) {
        if (MessagePipe_takeText(self->messages, D_00715EE0)) {
            func_0020BD78(&self->cameraName, 0, self->fadeIn);
            self->on = true;
        }
    } else if (MessagePipe_takeText(self->messages, D_00715EE8)) {
        func_0020BC3C(func_003216BC(), 0, self->fadeOut);
        self->on = false;
    }
}
