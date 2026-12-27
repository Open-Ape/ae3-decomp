#include "common.h"
#include "game/text/RemoteCommand.h"

inline void *operator new(unsigned int, void *p) { return p; }

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;
extern "C" char RemoteCommand_vtable[];

struct Hider {
    char *p;
    Hider(char *d, const Alloc &) : p(d) {}
};
struct Str;
extern "C" Str *string_assign(Str *a, const Str &b) throw();
struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Str &operator=(const Str &o) { string_assign(this, o); return *this; }
};

struct VAlloc { VAlloc() {} VAlloc(const VAlloc &) {} ~VAlloc() {} };

inline void vinit(RemoteCommand *self, const VAlloc &) { self->unknown_8 = 0; self->v_f = 0; self->v_e = 0; }

/* Base constructor of a command of the remote console; takes the name under which the command is found. This copy
 * serves the derived classes. */
extern "C" void RemoteCommand_construct_base(RemoteCommand *self, const Str &arg)
{
    Str &name = *(Str *)&self->unknown_14;
    self->vtable = RemoteCommand_vtable;
    new ((Str *)&self->unknown_4) Str;
    vinit(self, VAlloc());
    new ((Str *)&self->unknown_14) Str;
    new ((Str *)&self->stream) Str;
    name = arg;
}
