#pragma interface
#include "common.h"

struct B_0020B3B8 {
    s32 raw[2];
    ~B_0020B3B8() throw();
};

extern "C" char Entity_vtable[];

struct MGSGeneratorEntity {
    virtual ~MGSGeneratorEntity();
    unsigned char reserved_4[0x1AC];
    char *buf;
    s32 pad1B4;
    B_0020B3B8 *items;
};

MGSGeneratorEntity::~MGSGeneratorEntity() {
    delete[] buf;
    delete[] items;
    *(void **)this = Entity_vtable;
}
