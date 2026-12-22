/* Diagnostic draft only. See NOTE.md. */
/* matching device: -O2 -G0 -fno-strict-aliasing --param max-pending-list-length=2 for the diagnostic schedule. */
#include "common.h"

typedef f32 Vec[4] __attribute__((aligned(16)));

void func_003BDD08(Vec, Vec *, Vec);
void func_003BDCF0(Vec, Vec, f32);

void func_003BE3E0(s32 *out, Vec *matrix, Vec input, s32 mode)
{
    Vec tmp;
    func_003BDD08(tmp, matrix, input);
    func_003BDCF0(tmp, tmp, 1.0f / tmp[3]);
    out[0] = (s32)(tmp[0] * 16.0f);
    out[1] = (s32)(tmp[1] * 16.0f);
    switch (mode) {
    case 0:
        out[3] = (s32)(tmp[3] * 16.0f);
        out[2] = (s32)(tmp[2] * 16.0f);
        break;
    case 1:
        out[3] = (s32)tmp[3];
        out[2] = (s32)tmp[2];
        break;
    }
}
