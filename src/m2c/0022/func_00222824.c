#include "common.h"

typedef struct { u128 low, high; } Name;
typedef struct { u8 pad[0xC4]; s32 chips; } Status;
typedef struct { u8 pad[0x40]; f32 timer; } Display;

extern Status D_00649910;
extern Display *D_006AE478;
extern const char D_006E4FD0[];

void func_0022235C(s32 *, s32, u8);
s32 func_0026FAC0(Status *, s32);
s32 func_0029157C(void);
void func_002915EC(s32, s32);
void func_0029161C(s32, s32);
Name Octaword_fromText(const char *);
s32 func_00362178(const Name *);

void func_00222824(s32 *self, s32 delta)
{
    s32 display = func_0029157C();
    func_0026FAC0(&D_00649910, delta);
    if (delta < -100) {
        delta = -100;
        func_002915EC(display, D_00649910.chips + 100);
    }
    func_0029161C(display, delta);
    func_0022235C(self, 300, 0);
    if (delta > 0) {
        Name name = Octaword_fromText(D_006E4FD0);
        func_00362178(&name);
    }
    if (D_006AE478)
        D_006AE478->timer = 0.03f;
}
