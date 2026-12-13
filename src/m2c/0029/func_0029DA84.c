#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK func_002725A8();
M2C_UNK func_002ABCA0(s32, f32, f32);
M2C_UNK func_00362178(const QuadwordPair *);
M2C_UNK func_0038BE60(M2C_UNK *, void (*)(void));
extern M2C_UNK D_006925C8;
extern s32 D_006A3318;
extern QuadwordPair D_006F3090;
void func_0029E43C(void);

void func_0029DA84(void) {
    QuadwordPair key = D_006F3090;
    func_00362178(&key);
    func_002ABCA0(D_006A3318, 0.0f, 0.08f);
    func_002725A8();
    func_0038BE60(&D_006925C8, &func_0029E43C);
}
