#include "common.h"

/* The adjacent digit update reads the same handle and value. */
typedef struct {
    s32 handle, mode, value;
} Counter;

extern const char D_006E4EB0[], D_006E4EC0[], D_006E4ED0[];
void func_002A88C0(s32, const char *, s32);
void func_002A89A0(s32, const char *, f32);
void func_00221E40(Counter *, s32);
void func_00221D38(Counter *);

void func_00221E58(Counter *counter, s32 mode)
{
    switch (mode) {
    case 0:
        func_002A88C0(counter->handle, D_006E4EB0, 1);
        func_002A89A0(counter->handle, D_006E4EB0, 0.0f);
        func_002A89A0(counter->handle, D_006E4EC0, 10.0f);
        func_002A89A0(counter->handle, D_006E4ED0, 10.0f);
        func_00221E40(counter, 0);
        break;
    case 1:
        func_002A88C0(counter->handle, D_006E4EB0, 1);
        func_002A89A0(counter->handle, D_006E4EB0, 2.0f);
        func_00221D38(counter);
        break;
    case 2:
        func_002A88C0(counter->handle, D_006E4EB0, 0);
        func_00221D38(counter);
        break;
    case 3:
        func_002A88C0(counter->handle, D_006E4EB0, 1);
        func_002A89A0(counter->handle, D_006E4EB0, 1.0f);
        func_00221D38(counter);
        break;
    }
    counter->mode = mode;
}
