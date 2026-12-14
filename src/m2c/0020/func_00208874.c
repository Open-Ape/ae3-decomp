#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef struct {
    s32 f0;
    s32 count;
} Group;

extern Group D_00649910;
extern const Name D_006DFA80;
void *func_002716BC(void);
void func_0026FA44(Group *);
void func_00371424(void *, Name *, s32);

void func_00208874(void) {
    void *owner = func_002716BC();
    Group *g = &D_00649910;
    Name name;
    g->count = 1;
    func_0026FA44(g);
    func_0026FA44(g);
    name = D_006DFA80;
    func_00371424(owner, &name, 2);
}
