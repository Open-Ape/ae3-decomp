// pathSequencePlayer_initStatics: static construction and destruction of the global object at 0x00696C90 (first argument 1
// constructs, 0 destroys; the second is the priority, 0xFFFF).
#include "common.h"

extern "C" {
extern u8 D_00696C90[];
void NameMap_construct(void *self) throw();
void NameMap_destruct(void *self) throw();
}

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

extern "C" void pathSequencePlayer_initStatics(s32 arg0, s32 arg1)
{
    Scope scope;
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        NameMap_construct(D_00696C90);
    }
    if ((temp_s0 | arg0) == 0) {
        NameMap_destruct(D_00696C90);
    }
}
