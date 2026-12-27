#include "common.h"

struct Rep { u32 len, cap; s32 ref; };
struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    void clear();
};
extern "C" void string_M_mutate(Str *s, u32 pos, u32 n1, u32 n2) throw();
extern "C" Str *string_append(Str *s, const Str &o) throw();
inline void Str::clear() { string_M_mutate(this, 0, size(), 0); }

struct Obj;
struct ObjVt { void (*f0)(Obj *, Str *); };
struct Obj {
    ObjVt *vt;
    Str s4;
    void *v[3];
    Str s14;
    Str s18;
};

struct Mgr { s32 f0; s32 f4; };
extern "C" Mgr *D_00697D28;
extern "C" void RemoteCommand_parseLine(Obj *self, const Str &arg) throw();
extern "C" const Str &remoteConsole_joinLogTexts(void) throw();
extern "C" s32 remoteConsole_clearLog(void) throw();
extern "C" s32 RemoteConnection_sendIfOpen(s32 a, Str *s) throw();

/* Runs the command with a received line and sends its answer, followed by the collected log texts, to the development
 * computer. */
extern "C" void RemoteCommand_execute(Obj *self, const Str &arg)
{
    self->s18.clear();
    RemoteCommand_parseLine(self, arg);
    self->vt->f0(self, &self->s4);
    string_append(&self->s18, remoteConsole_joinLogTexts());
    remoteConsole_clearLog();
    RemoteConnection_sendIfOpen(D_00697D28->f4, &self->s18);
    self->s18.clear();
}
