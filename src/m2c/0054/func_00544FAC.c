#include "common.h"
void func_00285774(int, u128, void *, int, float);
void func_00285EEC(u128, void *, float, float);

void func_00544FAC(u8 *p) {
    *(u128 *)(p + 0x30) = *(u128 *)(p + 0x60);
    func_00285774(4, *(u128 *)(p + 0x60), p, 0, *(float *)(*(u8 **)(p + 0x78) + 0x1C4));
    func_00285EEC(*(u128 *)(p + 0x60), 0, *(float *)(*(u8 **)(p + 0x78) + 0x1C8), 80.0f);
}
