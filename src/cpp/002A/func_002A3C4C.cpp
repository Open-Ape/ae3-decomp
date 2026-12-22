// Confirm handler of the options list: plays a sound for the selected entry and, on the third page, opens the
// screen position (state 5) or brightness (state 7) page. Returns 1 when the menu closes.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { u128 a, b; };
/* A table entry is copied out as one vector and one unused quadword. */
struct Value { v4si vector; u128 rest; };

/* The list handlers use adjacent state and index fields at 0x188 and 0x18c. */
struct State {
    u8 pad0[0x188];
    u32 state;
    s32 index;
    v4si value;
    u8 pad1A0[0x18];
    s32 f1B8;
};

extern "C" {
extern Name D_006F4EF0, D_006F4F10, D_006F4F30, D_006F4F50, D_006F4F70;
extern Name D_006F4F90, D_006F4FB0, D_006F4FD0, D_006F4FF0, D_006F5010, D_006F5030;
void *func_002716BC(void);
Value func_003714A0(void *, const Name &);
void func_002A36D4(State *);
void func_002A36FC(State *, s32);
void func_00362178(const Name &);
}

extern "C" s32 func_002A3C4C(State *p)
{
    u32 state = p->state;
    if (state < 2) {
        if (p->index == 5) {
            func_00362178(Name(D_006F4EF0));
            func_002A36D4(p);
        }
        if (p->index == 6) {
            func_00362178(Name(D_006F4F10));
            func_002A36FC(p, 1);
            return 1;
        }
    } else if (state == 2) {
        if (p->index == 4) {
            func_00362178(Name(D_006F4F30));
            func_002A36D4(p);
        }
        if (p->index == 5) {
            func_00362178(Name(D_006F4F50));
            func_002A36FC(p, 1);
            return 1;
        }
    } else if (state == 3) {
        if (p->index == 2) {
            void *table = func_002716BC();
            Name key = D_006F4F70;
            p->value = func_003714A0(table, key).vector;
            p->f1B8 = 0;
            p->state = 5;
            func_002A36FC(p, 1);
            func_00362178(Name(D_006F4F90));
        }
        if (p->index == 3) {
            p->state = 7;
            func_002A36FC(p, 0);
            func_00362178(Name(D_006F4FB0));
        }
        if (p->index == 4) {
            func_00362178(Name(D_006F4FD0));
            func_002A36D4(p);
        }
        if (p->index == 5) {
            func_00362178(Name(D_006F4FF0));
            func_002A36FC(p, 1);
            return 1;
        }
    } else if (state == 5) {
        p->state = 6;
        func_00362178(Name(D_006F5010));
    } else if (state == 7) {
        p->state = 8;
        func_00362178(Name(D_006F5030));
    }
    return 0;
}
