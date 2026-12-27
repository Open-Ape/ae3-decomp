// Constructor of an object that holds a matrix and takes the next of sixteen rotating slot numbers. Retail keeps
// both constructor copies: the base-object one (C2) at 0x003134AC and the complete-object one (C1) at 0x003134F0.
#include "common.h"

struct Matrix {
    u128 r[4];
    Matrix();
};

extern "C" {
extern s32 D_00696C84;
}

struct MonkeyTransmitter {
    Matrix matrix;
    s32 slot;
    bool f44;
    bool f45;
    MonkeyTransmitter();
};

MonkeyTransmitter::MonkeyTransmitter()
{
    f44 = false;
    f45 = false;
    D_00696C84 = (D_00696C84 + 1) & 0xF;
    slot = D_00696C84;
}
