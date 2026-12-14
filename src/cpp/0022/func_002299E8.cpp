#include "common.h"

extern "C" {
void func_0026CF50(f32);
void func_004ED768(void *);
void func_0038D4FC(void *) throw();
void func_002299E8(void);
}

struct Inner {
    ~Inner() { func_0038D4FC(this); }
};

struct Holder {
    Inner *p;
    ~Holder() { func_0038D4FC(p); delete p; }
};

struct Holder2 {
    Inner *p;
    char pad[0x14];
    Inner *q;
    ~Holder2() { func_0038D4FC(p); delete p; func_0038D4FC(q); delete q; }
};

struct Node { s32 unk0; s32 flags; };
struct Pair { Node *a; Node *b; ~Pair() {} };
struct State { s32 unk0; u8 ready; };

extern State D_00647C40;
extern Pair *D_00647C60;
extern Holder *D_00647C68, *D_00647C6C, *D_00647C70, *D_00647C74, *D_00647C7C, *D_00647C80, *D_00647C84, *D_00647C88;
extern Holder2 *D_00647C78;
extern s32 D_0073B6B0;
extern u8 D_0073B654;

void func_002299E8(void)
{
    State *s = &D_00647C40;

    if (!s->ready) {
        func_0026CF50(0.1f);
        s->ready = 1;
        D_0073B6B0 = 0;
    }
    D_00647C60->a->flags |= 0xC;
    D_00647C60->b->flags |= 0xC;
    func_004ED768(D_00647C60);
    if (D_0073B6B0++ < 6) {
        return;
    }
    D_0073B654 = 1;
    delete D_00647C70;
    delete D_00647C74;
    delete D_00647C78;
    delete D_00647C68;
    delete D_00647C6C;
    delete D_00647C60;
    delete D_00647C7C;
    delete D_00647C80;
    delete D_00647C84;
    delete D_00647C88;
}
