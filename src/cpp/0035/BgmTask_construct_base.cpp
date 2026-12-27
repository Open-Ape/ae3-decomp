#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern char BgmTask_vtable[];
s32 SHandle_none(void) throw();
void CTask_construct_base(void *self, s32 a) throw();
void *operator_new(s32 size) throw();
void BgmTaskState_construct(void *p, s32 a) throw();
void BgmTask_setVolume(void *self, f32 f) throw();
Name Octaword_fromText(const char *s) throw();
}

struct Obj {
    void *vt;
    s32 pad[4];
    void *p;
    u8 flag;
    u8 pad2[7];
    Name name;
};



/* Makes a task for a piece of music; the copy of the constructor for derived classes, never called. */
extern "C" void BgmTask_construct_base(Obj *self, s32 arg)
{
    void *p;

    CTask_construct_base(self, SHandle_none());
    self->vt = BgmTask_vtable;
    self->flag = 0;
    p = operator_new(0x2C);
    BgmTaskState_construct(p, arg);
    self->p = p;
    BgmTask_setVolume(self, 1.0f);
    self->name = Octaword_fromText("noname-bgm");
}
