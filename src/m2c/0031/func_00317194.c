#include "common.h"
#include "dropped_gadget.h"

/* Name size and virtual slots inferred from the two lookups. */
typedef struct { s128 a, b; } Name;
typedef struct Handler Handler;
typedef struct Manager Manager;

struct Handler {
    struct {
        void *pad[9];
        s32 (*select)(Handler *, s32);
    } *vt;
};

struct Manager {
    struct {
        void *pad[2];
        Handler *(*find)(Manager *, s128);
    } *vt;
};

extern s128 D_00708940;
extern const Name D_00708950, D_00708970;

Manager *func_00221644(void);
s32 *func_00271710(void);
void func_00371424(s32 *, s32, s32);
void *_Znwj(u32);
void func_00315464(void *, s32);

/* Lets a monkey pick up the gadget that lies there: takes it from the ground, notes the monkey and makes the object for
   it. */
void *func_00317194(s32 id)
{
    Manager *manager = func_00221644();
    Handler *handler = manager->vt->find(manager, D_00708940);
    Name name;
    void *obj;
    func_0057BA00(&D_00696CA0);
    if (D_00696CA0.lies) {
        handler->vt->select(handler, 2);
        s32 *p = func_00271710();
        name = D_00708950;
        func_00371424(p, (s32)&name, id);
        D_00696CA0.known = 0;
        obj = _Znwj(0x10);
        func_00315464(obj, DROPPED_NET);
        return obj;
    }
    func_0057BA00(&D_00696CD0);
    if (D_00696CD0.lies) {
        handler->vt->select(handler, 1);
        s32 *p = func_00271710();
        name = D_00708970;
        func_00371424(p, (s32)&name, id);
        D_00696CD0.known = 0;
        obj = _Znwj(0x10);
        func_00315464(obj, DROPPED_CLUB);
        return obj;
    }
    return NULL;
}
