/* matching device: compile with -Os -G0 --param max-pending-list-length=3 to preserve instruction order and register allocation. */
#include "common.h"

typedef unsigned int size_t;
void *operator new(size_t);

struct Data_001E0F20 {
    u128 q[5];
};
struct Self_001E0F20;
/* matching device: reserve the temporary allocator slot during initialization. */
struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
extern "C" void deque_constructIterator_ConsoleLine(void *) throw();
extern "C" void deque_initializeMap_ConsoleLine(void *, s32) throw();
struct M_001E0F20 {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x10];
    u8 unk18[0x10];
    void init()
    {
        const Alloc &a = Alloc();
        deque_constructIterator_ConsoleLine(unk8);
        deque_constructIterator_ConsoleLine(unk18);
        deque_initializeMap_ConsoleLine(this, 0);
    }
};
struct Obj_001E0F20 {
    s32 unk0;
    s32 unk4;
    M_001E0F20 m;
    Self_001E0F20 *owner;
    s32 unk34;
    s32 unk38;
    u8 unk3C;
    u8 unk3D;
    s32 unk40;
};
struct Self_001E0F20 {
    Data_001E0F20 data;
    Obj_001E0F20 *obj;
};

/* Sets up a console from its settings (name, frame, line height, limit) without lines; copy for derived classes, never
 * called. */
extern "C" void ScrollConsole_construct_base(Self_001E0F20 *self, const Data_001E0F20 *d)
{
    self->data = *d;
    Obj_001E0F20 *o = (Obj_001E0F20 *)operator new(sizeof(Obj_001E0F20));
    o->m.unk0 = 0;
    o->m.unk4 = 0;
    o->m.init();
    s32 one = 1;
    /* matching device: finish initialization before linking the new object. */
    __asm__ volatile ("" ::: "memory");
    self->obj = o;
    o->owner = self;
    o->unk3C = one;
    o->unk34 = 0;
    o->unk4 = 0;
    o->unk0 = 0;
    o->unk38 = one;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(o));
    o->unk3D = one;
    o->unk40 = 0;
}
