typedef struct { int pad; signed char *cells; int pad08[3]; int width; } Grid;
void func_00256F90(Grid *grid, int x, int y, int value) {
    grid->cells[x + y*(grid->width+1)] = value;
}

int func_00257080(Grid *grid, int x, int y) {
    return grid->cells[x + y*(grid->width+1)];
}
