#include "common.h"

/* The saved name spans two quadwords and the rates are stored at 0xA7C. */
struct Name {
    s128 x, y;
    Name() {}
    Name(const Name &n) { x = n.x; y = n.y; }
};
struct Entry { u8 pad[0x10]; Name name; };
struct VehicleEntity_tank {
    u8 pad[0xA40];
    Name saved;
    u8 gap[4];
    s32 a64, a68;
    u8 reserved[12];
    s32 a78;
    f32 rate;
};

extern "C" {
extern f32 D_00635488;
extern Name D_0071FAC0;
extern const char D_0071FAE0[], D_0071FAF8[];
Entry *func_0020BA94();
void func_0020BD78(const Name &, s32, f32);
Name Octaword_fromText(const char *);
void func_00362178(const Name &);

void VehicleEntity_tank_virtual_34(VehicleEntity_tank *p, u8 enable)
{
    if (enable) {
        p->saved = func_0020BA94()->name;
        func_0020BD78(Name(D_0071FAC0), 0, D_00635488 * 10.0f);
        p->a78 = 0;
        p->rate = 0.07f;
        func_00362178(Octaword_fromText(D_0071FAE0));
    } else {
        func_0020BD78(p->saved, 0, D_00635488 * 10.0f);
        p->rate = -0.07f;
        func_00362178(Octaword_fromText(D_0071FAF8));
    }
    p->a68 = p->a64 = 0;
}
}
