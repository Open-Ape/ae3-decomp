typedef int Vec4Bits __attribute__((vector_size(16)));

static inline Vec4Bits packVector(float x, float y, float z, float w)
{
    Vec4Bits xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern Vec4Bits D_00730DC0, D_00730DD0;

void func_0014BA98(int init, int priority)
{
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00730DC0 = packVector(0, 14, 100, 0);
        D_00730DD0 = packVector(0, 13, 40, 0);
    }
}

extern Vec4Bits D_00745280;

void func_00383610(int init, int priority)
{
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00745280 = packVector(0, -2.5, 0, 0);
    }
}

typedef struct { void *table; int value; char flag; } Obj22E144;
extern Obj22E144 D_00647C98;
extern char D_006AE8C8[], D_006AE6C8[];

void func_0022E144(int init, int priority)
{
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00647C98.table = D_006AE8C8;
        D_00647C98.value = 0;
        D_00647C98.flag = 0;
    }
    if (!((priority ^ 0xFFFF) | init))
        D_00647C98.table = D_006AE6C8;
}
