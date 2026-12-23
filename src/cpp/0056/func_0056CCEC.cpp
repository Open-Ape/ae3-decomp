#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct Info {
    u8 pad[0x48];
    int id;
    int count;
};
struct X {
    int unk0;
    void *owner;
    int busy;
    Obj *task;
    int pad10;
    Info *info;
    int arg18;
};
extern "C" void *_Znwj(unsigned int);
extern "C" int entities_find_0020B130(int);
extern "C" void func_0056D460(void *, void *, int, int, Info *, int, int);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_0056CCEC(X *self, int arg)
{
    void *owner = self->owner;
    if (self->busy == 0) {
        if (self->task == 0) {
            Info *info = self->info;
            int id = 0;
            if (info->count > 0)
                id = entities_find_0020B130(info->id);
            void *n = _Znwj(0x5C);
            func_0056D460(n, owner, id, 0, self->info, self->arg18, 1);
            delete self->task;
            self->task = (Obj *)n;
        }
        return func_00316174(self->task, arg);
    }
    return 0;
}
