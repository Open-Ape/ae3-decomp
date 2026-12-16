#include "common.h"
#include "m2c_macros.h"

typedef struct Obj Obj;
typedef struct Deque Deque;
typedef struct Rep {
    s32 len, cap, ref;
} Rep;

extern u8 D_006B3FE8[];
extern Rep D_00772900;

void func_001EF084(Obj *, int);
void func_001F23F0(void *, s32);
void func_001F24D4(void **);
s32 *func_001F273C(Deque **);
int func_003705AC(void);
void func_00626C70(void *);

void func_0036AE80(u8 *self)
{
    u8 allocator[16];
    Deque **queue = (Deque **)(self + 0x18);
    Rep *rep;
    char *empty;

    func_001EF084((Obj *)self, func_003705AC());
    M2C_FIELD(self, void **, 0) = D_006B3FE8;
    func_001F24D4((void **)queue);

    rep = &D_00772900;
    empty = (char *)(rep + 1);
    M2C_FIELD(self, char **, 0x1C) = empty;
    ++rep->ref;
    M2C_FIELD(self, char **, 0x24) = empty;
    M2C_FIELD(self, s32 *, 0x20) = 0;
    ++rep->ref;
    func_00626C70(allocator);

    M2C_FIELD(self, s32 *, 0x14) = 0;
    func_001F23F0(func_001F273C(queue), 3);
    M2C_FIELD(self, s32 *, 0x28) = 0;
}
