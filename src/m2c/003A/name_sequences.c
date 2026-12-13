#include "quadword_pair.h"

s32 func_00362178(const QuadwordPair *name);
void func_003A6AE4(s32 value);

extern QuadwordPair D_0071FE30;
extern QuadwordPair D_0071FE50;
extern QuadwordPair D_0071FE70;
extern QuadwordPair D_0071FE90;
extern QuadwordPair D_0071FEB0;

void func_003A5FA0(void)
{
    QuadwordPair name = D_0071FE30;
    func_00362178(&name);
    name = D_0071FE50;
    func_00362178(&name);
}

void func_003A5FF4(void)
{
    QuadwordPair name = D_0071FE70;
    func_00362178(&name);
    name = D_0071FE90;
    func_00362178(&name);
    name = D_0071FEB0;
    func_00362178(&name);
    func_003A6AE4(0x3C);
}
