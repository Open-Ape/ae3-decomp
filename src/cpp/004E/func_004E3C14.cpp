#include "common.h"

struct GridPosition;

struct GridLane {
    GridPosition *const p;
    const s32 i;
    GridLane(GridPosition *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct GridPosition {
    u128 q;
    GridLane operator[](s32 i) { return GridLane(this, i); }
};

inline GridLane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Grid dimensions and cell stride follow the clamping and table lookup. */
struct Grid {
    f32 x, z;
    u8 pad[8];
    f32 dx, dz;
    s32 width, height;
    u8 rest[0x30];
    u16 cells[];
};
struct Map { void *vt; Grid *grid; u16 *values; };

extern "C" u16 *func_004E3C14(Map *self, GridPosition pos)
{
    Grid *g = self->grid;
    s32 x = (s32)((pos[0] - g->x) / g->dx);
    s32 z = (s32)((pos[2] - g->z) / g->dz);
    if (x < 0) x = 0;
    if (x >= g->width) x = g->width - 1;
    if (z < 0) z = 0;
    if (z >= g->height) z = g->height - 1;
    return self->values + g->cells[x + z * g->width];
}
