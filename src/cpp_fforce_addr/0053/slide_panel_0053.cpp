/* matching device: folder forces addresses into registers to preserve the row addressing. */
#include "common.h"

/* Layout inferred from the four part lists and the per-row slide values. */
struct SlidePanel {
    s32 group;
    s32 parts[4][5];
    f32 slide[5], speed[5];
    bool settling[5];
    s32 delay[5];
};

extern "C" {
void func_0038D9CC(s32, s32);
void func_0038EC34(s32, s32, f32, f32);
}

extern "C" void func_00536760(SlidePanel *self)
{
    func_0038D9CC(self->group, 8);
    for (s32 i = 0; i < 5; i++) {
        func_0038EC34(self->group, self->parts[0][4 - i], self->slide[i] * 0.4f + -0.4f, 0.0f);
        func_0038EC34(self->group, self->parts[1][4 - i], self->slide[i] * 0.4f + -0.4f, 0.0f);
        func_0038EC34(self->group, self->parts[2][i], 0.4f - self->slide[i] * 0.4f, 0.0f);
        func_0038EC34(self->group, self->parts[3][i], 0.4f - self->slide[i] * 0.4f, 0.0f);
        if (self->delay[i] <= 0) {
            if (self->slide[i] > 1.0f) {
                self->slide[i] -= self->speed[i];
                self->settling[i] = true;
            } else if (self->slide[i] < 1.0f) {
                self->slide[i] += self->speed[i];
            }
            self->speed[i] *= 0.86f;
            if (self->settling[i])
                self->speed[i] *= 0.64f;
        } else {
            self->delay[i]--;
        }
    }
}
