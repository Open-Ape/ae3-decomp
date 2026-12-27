/* matching device: -Os -G0 -mvu0-use-vf1-vf31 --param max-pending-list-length=1 for this instruction order. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Field roles inferred from the grid indices and position differences. */
typedef struct {
    u8 pad[0x80];
    v4sf pos;
} Point;

typedef struct {
    Point **points;
    s32 *cells;
    s32 width;
    s32 height;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[4];
    v4sf origin;
    v4sf rowStep;
    v4sf colStep;
} Grid;

/* Initializes floor grid dimensions and storage, clears all cells and derives row and column steps from the first
 * models. */
void enemy_MonkeyRobotFloorGrid_initialize(Grid *g, Point **points, s32 *cells, s32 width, s32 height, s32 arg5)
{
    s32 count = width * height;
    s32 i;

    /* matching device: keep the multiplication before the stores. */
    while (0) {}
    g->points = points;
    g->unk10 = arg5;
    g->cells = cells;
    g->width = width;
    g->height = height;
    g->unk14 = 0;
    g->unk18 = 0;
    for (i = 0; i < count; i++) {
        cells[i] = 0;
    }

    Point *first = points[0];
    Point **row = (Point **)((u32)height << 2);
    Point *next;
    /* matching device: load the adjacent point between the index shift and the row addition. */
    asm("lw %0,%3\n\taddu %1,%1,%2"
        : "=&r"(next), "+r"(row) : "r"(points), "m"(points[1]));
    Point *last = *row;
    u128 base = (u128)first->pos;
    /* matching device: finish the point loads before storing the origin. */
    asm("" : "+r"(g) : : "memory");
    g->origin = (v4sf)base;
    g->colStep = __builtin_mips5900_vsub(15, next->pos, (v4sf)base, (v4sf)base);
    g->rowStep = __builtin_mips5900_vsub(15, last->pos, (v4sf)base, (v4sf)base);
}
