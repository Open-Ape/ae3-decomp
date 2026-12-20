#include "common.h"

/* The last row is updated through three successive lane references. */
struct Matrix { u128 row[4]; };
struct Ref { u128 *row; s32 lane; };
struct Scene { void *model; u8 pad[0x1C]; f32 first, second; };
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00275FF8(void *);
u128 func_0044BD80(u128, s32, f32);
void func_00278014(void *);
s32 func_00275F78(void *, Matrix *);

void func_004E429C(Scene *self, f32 t)
{
    Matrix mat;
    Ref x, y, z;
    func_00441F40(&mat);
    mat = *func_00275FF8(self->model);
    x.row = &mat.row[3];
    x.lane = 0;
    mat.row[3] = func_0044BD80(*x.row, x.lane, -6.0f);
    y.row = &mat.row[3];
    y.lane = 1;
    mat.row[3] = func_0044BD80(*y.row, y.lane, 31.0f);
    z.row = &mat.row[3];
    z.lane = 2;
    mat.row[3] = func_0044BD80(*z.row, z.lane, 296.0f - t * 1000.0f);
    func_00278014(self->model);
    func_00275F78(self->model, &mat);
    if (self->first >= 3.14f)
        self->first = -3.14f;
    else
        self->first += 0.03f;
    if (self->second >= 3.14f)
        self->second = -3.14f;
    else if (self->second < 0.0f)
        self->second += 0.02f;
    else
        self->second += 0.06f;
}
}
