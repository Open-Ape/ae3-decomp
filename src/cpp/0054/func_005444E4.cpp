#pragma interface
#include "common.h"

struct B_0020B3B8 {
    s32 raw[2];
    ~B_0020B3B8() throw();
};

extern "C" char D_006A2E98[];

struct C_006B0448 {
    virtual ~C_006B0448();
    unsigned char reserved_4[0x1AC];
    char *buf;
    s32 pad1B4;
    B_0020B3B8 *items;
};

C_006B0448::~C_006B0448() {
    delete[] buf;
    delete[] items;
    *(void **)this = D_006A2E98;
}
