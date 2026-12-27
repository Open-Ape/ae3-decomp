#include "common.h"

struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; char *refcopy() { ref++; return (char *)(this + 1); } };
struct String { char *p; };

extern "C" {
extern char CVabdescTask_vtable[];
extern Rep D_00772900;
void *SHandle_none(void) throw();
void CTask_construct_base(void *self, void *p) throw();
void allocator_destruct_Char(Alloc *a) throw();
}
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

static inline void init_string(String *s)
{
    Alloc a;
    s->p = D_00772900.refcopy();
}

struct Obj {
    void *vt;
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
    String s1C;
    String s20;
    s32 f24;
    s32 f28;
    u8 f2C;
};

/* Makes the empty task for a set of instruments, before its files are loaded. */
extern "C" void CVabdescTask_construct(Obj *self)
{
    CTask_construct_base(self, SHandle_none());
    self->vt = CVabdescTask_vtable;
    init_string(&self->s1C);
    init_string(&self->s20);
    self->f24 = 0;
    self->f2C = 0;
    self->f28 = 0;
    self->f14 = 0;
    self->f18 = 0;
}
