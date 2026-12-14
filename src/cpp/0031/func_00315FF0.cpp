// func_00315FF0: static construction and destruction of the global object at 0x00696C90 (first argument 1
// constructs, 0 destroys; the second is the priority, 0xFFFF).
#include "common.h"

extern "C" {
extern u8 D_00696C90[];
void func_0036D498(void *self) throw();
void func_0036D5A8(void *self) throw();
}

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

extern "C" void func_00315FF0(s32 arg0, s32 arg1)
{
    Scope scope;
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        func_0036D498(D_00696C90);
    }
    if ((temp_s0 | arg0) == 0) {
        func_0036D5A8(D_00696C90);
    }
}
