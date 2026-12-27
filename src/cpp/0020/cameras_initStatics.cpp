// cameras_initStatics: static construction and destruction for this file's globals (first argument 1 constructs,
// 0 destroys; the second is the priority, 0xFFFF): a vector of words at 0x00647A78 and two words of the object at
// 0x00647B30. The vector frees its storage through a temporary allocator object.
#include "common.h"

extern "C" void vector_free_Camera(s32 *p, s32 n);

struct Alloc {
    char pad;
    Alloc() {}
    Alloc(const Alloc &) {}
    void deallocate(s32 *p, s32 n) { vector_free_Camera(p, n); }
};

struct Vector {
    s32 *start;
    s32 *finish;
    s32 *end;
};

struct Object_00647B30 {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
};

extern Vector D_00647A78;
extern Object_00647B30 D_00647B30;

extern "C" void cameras_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00647A78.start = 0;
        D_00647A78.finish = 0;
        D_00647A78.end = 0;
        D_00647B30.unk24 = 0;
        D_00647B30.unk28 = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        Alloc().deallocate(D_00647A78.start, D_00647A78.end - D_00647A78.start);
    }
}
