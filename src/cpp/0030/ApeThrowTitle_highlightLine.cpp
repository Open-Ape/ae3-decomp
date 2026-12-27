#include "common.h"

struct Pair {
    int a, b;
};
struct Grid {
    u8 pad[0x80];
    int state[32];
    u8 pad100[0x100];
    f32 x[32], y[32], z[32], w[32];
    void set(int n, int mode, f32 alpha) {
        y[n] = alpha;
        state[n] = mode;
    }
    void show(int n, f32 v, f32 end) {
        w[n] = end;
        x[n] = v;
        y[n] = v;
        z[n] = v;
        state[n] = 1;
    }
};
struct Obj {
    u8 pad[0x23C];
    Grid grid;
    u8 extra[0x8E0 - 0x23C - sizeof(Grid)];
    u8 selection[8];
};
extern "C" void *CursorGrid_getPlace(s32);

/* Lets the picture of the selected menu line play its animation and rests the others; with the flag set, the selected
 * one stands still as chosen. */
extern "C" void ApeThrowTitle_highlightLine(Obj *self, bool active)
{
    Pair pair = *(Pair *)CursorGrid_getPlace((s32)self->selection);
    for (int i = 0; i < 4; ++i) {
        if (i == pair.b) {
            if (active)
                self->grid.set(i + 2, 0, 1.0f);
            else
                self->grid.show(i + 2, 2.0f, 25.0f);
        } else {
            self->grid.set(i + 2, 0, 0.0f);
        }
    }
}
