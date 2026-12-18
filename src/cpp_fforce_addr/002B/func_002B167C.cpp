/* matching device: -fforce-addr preserves the indexed slot and saved pointer. */
#include "common.h"

/* The layout follows the 28-byte allocation and the indexed panel stores. */
struct Model {
    void *f0;
    f32 f4, f8, fC, f10, f14, f18;
    void Clear()
    {
        f0 = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};

extern "C" {
u32 func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
s32 func_0038E4BC(Model *, const char *);
}

struct Panel {
    s32 f0, f4;
    float x, y, z;
    int parts[5];
    int pad[5];
    s32 f3C, f40;
    Model *model[8];
    u8 enabled[8];
    float frame[8], end[8];
};

extern char D_006F7188[], D_006F7198[], D_006F71A8[], D_006F71B8[], D_006F71C8[];
extern "C" bool func_00288498(int, int, int);

extern "C" void func_002B167C(Panel *p, int a, int b, int c, int d, int e, int f, int g, int h)
{
    func_00288498(23, 16, 0);
    int ids[8] = {a, b, c, d, e, f, g, h};
    for (int i = 0; i < 8; i++) {
        if (ids[i]) {
            Model *m = new Model;
            /* matching device: save the newly allocated model across the first call. */
            register Model *saved asm("s1") = m;
            /* matching device: keep the original pointer available for clearing. */
            asm("" : "+r"(saved));
            m->Clear();
            p->model[i] = m;
            func_0038D2DC(m, ids[i]);
            func_0038D610(saved, 23);
            func_0038DA5C(p->model[i], 4);
        }
        p->frame[i] = 0;
        p->enabled[i] = 0;
        p->end[i] = 0;
    }
    p->f0 = 0;
    p->f4 = 0;
    p->f3C = 0;
    p->f40 = 0;
    p->parts[0] = func_0038E4BC(p->model[0], D_006F7188);
    p->parts[1] = func_0038E4BC(p->model[0], D_006F7198);
    p->parts[2] = func_0038E4BC(p->model[0], D_006F71A8);
    p->parts[3] = func_0038E4BC(p->model[0], D_006F71B8);
    p->parts[4] = func_0038E4BC(p->model[0], D_006F71C8);
    p->x = p->y = p->z = 1;
}
