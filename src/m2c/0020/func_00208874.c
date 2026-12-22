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

#ifdef VERSION_SCPS_15096
extern const Name D_006DFAA0;
void *func_00271668(void);
s32 func_00208734(void);

void func_00208874(void) {
    Group *g = &D_00649910;
    void *cards = func_00271668();
    void *owner = func_002716BC();
    Name name;

    name = D_006DFAA0;
    func_00371424(cards, &name, func_00208734());
#else
void func_00208874(void) {
    void *owner = func_002716BC();
    Group *g = &D_00649910;
    Name name;
#endif
    g->count = 1;
    func_0026FA44(g);
    func_0026FA44(g);
    name = D_006DFA80;
    func_00371424(owner, &name, 2);
}
