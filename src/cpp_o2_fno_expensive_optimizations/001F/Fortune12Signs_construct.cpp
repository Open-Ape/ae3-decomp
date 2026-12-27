/* matching device: -fno-expensive-optimizations preserves the instruction order and register allocation. */
#include "common.h"

struct Step;
struct Base_001F3224 {
    u8 pad0[0x238];
};
struct A_001F3224 {
    u8 pad0[0x758 - 0x23C];
};
struct CursorGrid {
    u8 pad0[0x1C];
};
struct FortuneDate {
    u8 pad0[0x7F4 - 0x7D8];
};

extern "C" {
void TaskList_construct_base(Base_001F3224 *);
void GameLayoutSet_construct(A_001F3224 *);
void CursorGrid_construct(CursorGrid *);
void FortuneDate_construct(FortuneDate *);
extern void *Fortune12Signs_vtable;
}

struct Obj_001F3224 : Base_001F3224 {
    s32 f238;
    A_001F3224 f23C;
    void Fortune12Signs(Step *) __asm__("Fortune12Signs_run");
};
typedef void (Obj_001F3224::*Handler)(Step *);
extern "C" void *Fortune12Signs_addTask(void *, const char *, Handler, s32);

struct Full_001F3224 {
    void *vt;
    u8 pad4[0x238 - 0x4];
    s32 f238;
    A_001F3224 f23C;
    CursorGrid f758;
    u8 pad774[0x7D8 - 0x774];
    FortuneDate f7D8;
    CursorGrid f7F4;
    CursorGrid f810[2];
    u8 pad848[0x8A0 - 0x848];
    s32 f8A0;
    s32 f8A4;
    s32 f8A8;
};

/* Prepares the menu of the fortune by star sign and starts its task; called when that fortune is chosen in the title. */
extern "C" void Fortune12Signs_construct(Full_001F3224 *self)
{
    CursorGrid *p = self->f810;
    TaskList_construct_base((Base_001F3224 *)self);
    self->f238 = 0;
    self->vt = &Fortune12Signs_vtable;
    GameLayoutSet_construct(&self->f23C);
    CursorGrid_construct(&self->f758);
    FortuneDate_construct(&self->f7D8);
    CursorGrid_construct(&self->f7F4);
    {
        s32 i = 1;
    loop:
        CursorGrid_construct(p);
        i--;
        p++;
        if (i != -1)
            goto loop;
    }
    self->f8A0 = 0;
    self->f8A4 = 0;
    self->f8A8 = 0;
    Fortune12Signs_addTask(self, "Fortune12Signs", &Obj_001F3224::Fortune12Signs, 0x10);
}
