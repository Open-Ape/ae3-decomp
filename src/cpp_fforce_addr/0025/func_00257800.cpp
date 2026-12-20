/* matching device: -fforce-addr keeps the field addresses across calls. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
/* The array sizes and their initialization loops imply two distinct element types. */
struct Cell {
    s32 value;
    Cell() : value(0) {}
};
struct Vector {
    u128 value;
    Vector() {}
};
struct Grid {
    u8 pad[0x20];
    u128 origin;
    u8 pad30[0x80];
    Cell *cells;
    Vector *vectors;
};

extern "C" {
void func_00256DA4(Grid *, s32, s32, s32, s32);
void func_002578F0(Grid *);
}

extern "C" void func_00257800(Grid *self, s32 width, s32 height, s32 a, s32 b)
{
    func_00256DA4(self, width, height, (u8)a, (u8)b);
    func_002578F0(self);
    self->cells = new Cell[width * height];
    self->vectors = new Vector[width * height];
    /* matching device: pack the zero vector from scalar lanes. */
    u128 pair;
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(0));
    self->origin = (u128)__builtin_mips5900_ppacw((v4si)pair, (v4si)pair);
}
