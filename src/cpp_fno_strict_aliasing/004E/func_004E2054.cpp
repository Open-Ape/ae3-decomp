/* matching device: -fno-strict-aliasing orders the guard and member stores */
#include "mpeg2_stream.h"

struct Child { virtual ~Child(); };
struct Obj {
    void *vt;
    u8 pad[0x34];
    u8 group[0x68];
    u8 member[0x7C];
    Child *first, *second;
};
extern "C" {
extern char D_006ADFA8[], D_006A5AE8[];
void func_0021AF60();
void func_002841B0(u8);
void func_002B5700(void *);
void func_002B4490(void *);
void func_0031A1B4(Mpeg2Stream *);
void func_0038D4FC(void *);
}

extern "C" void func_004E2054(Obj *self)
{
    void *group = self->group;
    self->vt = D_006ADFA8;
    func_0031A1B4(&getMovie<func_0021AF60>());
    delete self->first;
    delete self->second;
    func_002841B0(1);
    func_002B5700(self->member);
    func_002B4490(group);
    func_0038D4FC(group);
    self->vt = D_006A5AE8;
    ::operator delete(self);
}
