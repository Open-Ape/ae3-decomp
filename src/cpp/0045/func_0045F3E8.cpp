#include "common.h"
extern "C" {
s32 func_0010CD14(u8 *);
s32 func_0010D13C(u8 *, u8 *, void *, s32, s32);
s32 func_0010D1AC(u8 *, void *);
void func_0010D6D4(u8 *, u8 *, void *, s32);
extern u8 D_006BB560[], D_006BB808[], D_006BB818[], D_006BB828[], D_006BB838[], D_006BBC98[], D_006BBD98[];

/* Two `for (int i ...)` loops: each has its own counter, which is what keeps the second counter in s3. */
void func_0045F3E8(u8 *self) {
    for (int i = 0; i < 4; i++) {
        u8 *part = self + i * 0xE0 + 0x1B0;
        func_0010D13C(part, self, D_006BB560, 8, 8);
        func_0010CD14(part);
    }
    func_0010D1AC(self + 0x1B0, D_006BB808);
    func_0010D1AC(self + 0x290, D_006BB818);
    func_0010D1AC(self + 0x370, D_006BB828);
    func_0010D1AC(self + 0x450, D_006BB838);
    func_0010D6D4(self + 0x530, self, D_006BBD98, 0);
    func_0010CD14(self + 0x530);
    for (int i = 0; i < 3; i++) {
        func_0010D6D4(self + 0x5B0 + i * 0x80, self, D_006BBC98, 0);
    }
}
}
