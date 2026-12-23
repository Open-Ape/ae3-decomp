#include "common.h"
void func_00285774(int, u128, float, void *, int);
void func_00285EEC(u128, void *, float, float);

void MGSBombEntity_preDraw(u8 *p) {
    *(u128 *)(p + 0x30) = *(u128 *)(p + 0x60);
    func_00285774(4, *(u128 *)(p + 0x60), *(float *)(*(u8 **)(p + 0x78) + 0x1C4), p, 0);
    func_00285EEC(*(u128 *)(p + 0x60), 0, *(float *)(*(u8 **)(p + 0x78) + 0x1C8), 80.0f);
}
