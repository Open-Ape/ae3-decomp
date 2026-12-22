#include "common.h"

/* Name size and virtual slots inferred from the two lookups. */
typedef struct { s128 a, b; } Name;
typedef struct Handler Handler;
typedef struct Manager Manager;

struct Handler {
    struct {
        void *pad[10];
        s32 (*activate)(Handler *, s32, s128, s128, s32);
    } *vt;
};

struct Manager {
    struct {
        void *pad[2];
        Handler *(*find)(Manager *, s128);
    } *vt;
};

extern s128 D_00708940;
extern const Name D_00708990, D_007089B0;
extern u8 D_00696CA5, D_00696CD5;
Manager *func_00221644(void);
s32 *func_00271710(void);
void func_00371424(s32 *, s32, s32);
void func_003154D8(void *);
void _ZdlPv(void *);

/* What was dropped, the net or the club. The later versions count from one. */
#ifdef VERSION_SCPS_15096
enum { DROPPED_NET = 1 };
#else
enum { DROPPED_NET = 2 };
#endif

void func_003172F0(s32 *self, s128 first, s128 second)
{
    Manager *manager = func_00221644();
    Handler *handler = manager->vt->find(manager, D_00708940);
    Name name;
    s32 mode;
    if (*self == DROPPED_NET) {
        mode = 2;
        s32 *p = func_00271710();
        name = D_00708990;
        func_00371424(p, (s32)&name, -1);
        D_00696CA5 = 0;
    } else {
        mode = 1;
        s32 *p = func_00271710();
        name = D_007089B0;
        func_00371424(p, (s32)&name, -1);
        D_00696CD5 = 0;
    }
    handler->vt->activate(handler, mode, first, second, 1);
    func_003154D8(self);
    _ZdlPv(self);
}
