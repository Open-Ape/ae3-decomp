#include "common.h"

/* The dimensions and byte array follow from the allocation and cell writes. */
typedef struct {
    s32 field0;
    u8 *cells;
    u8 pad[0xC];
    s32 width;
    s32 height;
} Grid;

void _ZdaPv(void *);
void *_Znaj(u32);
u8 func_00256F90(Grid *, s32, s32, s32);

void func_00256DA4(Grid *grid, s32 width, s32 height, s32 right, s32 bottom)
{
    s32 x;
    /* matching device: carry the column in s2 and the bottom edge in s3. */
    register s32 column asm("s2") = height;
    register s32 bottomValue asm("s3");
    s32 edgeValue = bottom & 0xFF;
    grid->width = width;
    grid->height = height;
    u8 *old = grid->cells;
    s32 rightFlag = right & 0xFF;
    if (old)
        _ZdaPv(old);
    u32 size = (width + 1u) * (column + 1u);
    s32 y = 0;
    grid->cells = _Znaj(size);

    s32 normal = -1;
    s32 edge = -2;
    /* matching device: retain the common default for both conditional moves. */
    asm("" : "+r"(normal));
    bottomValue = edgeValue ? edge : normal;
    edgeValue = rightFlag ? edge : normal;
    if (grid->height > 0) {
        do {
            x = 0;
            if (grid->width > 0) {
                /* matching device: only the first iteration copies the initial column here. */
                asm("" : "+r"(x));
                column = x;
                asm("move %0,%1" : "=r"(x) : "r"(column));
                do {
                    func_00256F90(grid, x, y, 0);
                    /* matching device: keep the increment after the call and before reloading width. */
                    asm volatile("" : "+r"(column));
                    column++;
                    asm("" :: "r"(column) : "memory");
                    x = column;
                } while (column < grid->width);
            }
            func_00256F90(grid, x, y++, edgeValue);
        } while (y < grid->height);
    }

    if (grid->width >= 0) {
        /* matching device: seed the inclusive bottom row loop from a1. */
        register s32 first asm("a1") = 0;
        asm("" : "+r"(first) : "r"(grid));
        y = first;
        do {
            func_00256F90(grid, y, grid->height, bottomValue);
            y++;
        } while (grid->width >= y);
    }
    /* matching device: keep the saved column live through the final row. */
    asm volatile("" :: "r"(column));
}
