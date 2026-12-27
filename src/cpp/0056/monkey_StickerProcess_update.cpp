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
extern "C" int entities_find(int);
extern "C" void monkey_HangingProcess_construct(void *, void *, int, int, Info *, int, int);
extern "C" int monkeyProcess_update(Obj *, int);

/* Finds the object to which the monkey is fixed in the first frame and then runs its hanging action in each frame. */
extern "C" int monkey_StickerProcess_update(X *self, int arg)
{
    void *owner = self->owner;
    if (self->busy == 0) {
        if (self->task == 0) {
            Info *info = self->info;
            int id = 0;
            if (info->count > 0)
                id = entities_find(info->id);
            void *n = _Znwj(0x5C);
            monkey_HangingProcess_construct(n, owner, id, 0, self->info, self->arg18, 1);
            delete self->task;
            self->task = (Obj *)n;
        }
        return monkeyProcess_update(self->task, arg);
    }
    return 0;
}
