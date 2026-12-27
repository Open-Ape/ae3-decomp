#pragma interface
#include "common.h"

struct EntityHandle {
    s32 raw[2];
    ~EntityHandle() throw();
};

extern "C" char Entity_vtable[];

struct MGSGeneratorEntity {
    virtual ~MGSGeneratorEntity();
    unsigned char reserved_4[0x1AC];
    char *buf;
    s32 pad1B4;
    EntityHandle *items;
};

MGSGeneratorEntity::~MGSGeneratorEntity() {
    delete[] buf;
    delete[] items;
    *(void **)this = Entity_vtable;
}
