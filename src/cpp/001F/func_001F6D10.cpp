// Constructor of an object made of three 28-byte records: one on its own and an array of two. Retail keeps both
// constructor copies: the base-object one (C2) at 0x001F6D10 and the complete-object one (C1) at 0x001F6D5C.
#include "common.h"

struct Record_001F6D10;
extern "C" {
void func_001F792C(Record_001F6D10 *) throw();
}

struct Record_001F6D10 {
    s32 f[7];
    Record_001F6D10() { func_001F792C(this); }
};

struct B_001F6D10 {
    Record_001F6D10 first;
    Record_001F6D10 rest[2];
    B_001F6D10();
};

B_001F6D10::B_001F6D10()
{
}
