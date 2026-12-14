#include "common.h"

typedef struct {
    u8 pad[0x10];
    u8 sub[0x73C];
    u8 done;
} Actor;

typedef struct {
    u8 pad[4];
    Actor *actor;
} Obj;

void func_00192238(void *);
s32 func_0018BD84(Actor *, s32);

void func_00191394(Obj *self) {
    Actor *a = self->actor;
    if (a->done) {
        func_0018BD84(a, 1);
    } else {
        func_00192238(a->sub);
        func_0018BD84(self->actor, 10);
    }
}
