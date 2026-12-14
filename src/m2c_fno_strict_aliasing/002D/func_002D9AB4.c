#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef struct {
    s32 a;
    s32 b;
    s32 pad;
    void *view;
} State;

extern State *D_00693D24;
extern const Name D_006FD860;
void *func_00281870(void);
void *func_0028197C(void *, Name *);
void func_0027F7FC(void *, s32);
void func_002CC6E4(void *);

void func_002D9AB4(void) {
    State *st = D_00693D24;
    Name name;
    st->a = 0;
    st->b = 0;
    name = D_006FD860;
    func_0027F7FC(func_0028197C(func_00281870(), &name), 0);
    func_002CC6E4(st->view);
}
