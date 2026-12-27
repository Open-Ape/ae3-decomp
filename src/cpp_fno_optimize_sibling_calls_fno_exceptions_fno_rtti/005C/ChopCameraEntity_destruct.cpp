#include "common.h"
extern "C" {
void _ZSt20__throw_out_of_rangePKc(const char *) throw();
bool cameras_remove(void *) throw();
void MessagePipe_destruct(void *) throw();
void vector_free_ChopCameraProcess(s32, s32) throw();
extern char Entity_vtable[];
extern char D_00717390[];
}

struct Element {
    virtual void first();
    virtual void second();
    virtual ~Element();
};

/* The complete destructor is at 005CF37C and the deleting copy at 005CF4BC. */
struct ChopCameraEntity {
    virtual ~ChopCameraEntity() throw();
    u8 pad[0xD4];
    void *owner;
    u8 fieldDC[8];
    Element **first, **last, **end;
    Element *&at(u32 i) {
        if (i >= (u32)(last - first))
            _ZSt20__throw_out_of_rangePKc(D_00717390);
        return first[i];
    }
};

/* matching device: disable sibling calls, exceptions and RTTI for this destructor and its vtable. */
ChopCameraEntity::~ChopCameraEntity() throw() {
    cameras_remove(owner);
    for (int i = 0; i < 10; i++) {
        if (at(i)) {
            delete at(i);
            at(i) = 0;
        }
    }
    vector_free_ChopCameraProcess((s32)first, end - first);
    MessagePipe_destruct(fieldDC);
    *(void **)this = Entity_vtable;
}
