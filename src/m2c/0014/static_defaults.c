typedef int Vec4Bits __attribute__((vector_size(16)));

static inline Vec4Bits packVector(float x, float y, float z, float w)
{
    Vec4Bits xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern Vec4Bits D_00730DC0, D_00730DD0;

/* Fills the start and end point of the camera glide for the removal screen at program start. */
void castRemoval_initStatics(int init, int priority)
{
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00730DC0 = packVector(0, 14, 100, 0);
        D_00730DD0 = packVector(0, 13, 40, 0);
    }
}

extern Vec4Bits D_00745280;

/* Sets the constant step of 2.5 units downwards per frame with which a stone falls; runs once at the start of the game. */
void stone_initStatics(int init, int priority)
{
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00745280 = packVector(0, -2.5, 0, 0);
    }
}
