#include "common.h"

/* Layout inferred from the destructor, the two players and the eight-entry playback loop. */
extern "C" {
void func_0038D4FC(void *) throw();
void func_0053F634(void *) throw();
void func_0053F648(void *) throw();
void func_0053F698(void *) throw();
void func_0053F6E8(void *) throw();
void func_0053F738(void *) throw();
void func_0053F788(void *) throw();
void func_0053F7D8(void *) throw();
void func_00254FF0(void *) throw();
}

struct Inner { ~Inner() { func_0053F634(this); } };
struct Holder { Inner *p; ~Holder() { func_0038D4FC(p); delete p; } };
struct T1 { ~T1() { func_0053F648(this); } };
struct T2 { ~T2() { func_0053F698(this); } };
struct T3 { ~T3() { func_0053F6E8(this); } };
struct T4 { ~T4() { func_0053F738(this); } };
struct T5 { ~T5() { func_0053F788(this); } };
struct T6 { ~T6() { func_0053F7D8(this); } };
struct Scene { ~Scene() { func_00254FF0(this); } };
struct Player { u8 data[0x18]; };
struct Table {
    Player players[2];
    bool done[2];
    void *entries[8];
    char text[32];
    s32 next, timer, index, state;
    f32 alpha;
};
struct Menu {
    void *vt;
    u8 pad4;
    bool enabled;
    Scene *scene;
    u8 padC[0x34];
    bool active;
    s32 key, current, pending, previous;
};
struct Cursor { void *data; };
struct Name { u128 lo, hi; };

extern "C" {
extern Holder *D_006926FC;
extern T1 *D_006926F8;
extern T2 *D_00692700;
extern T3 *D_00692704;
extern T4 *D_00692708;
extern T5 *D_0069270C;
extern T6 *D_00692710;
extern Table *D_00692714;
extern s32 D_006926F0, D_0073FF28;
extern bool D_0073FF3A, D_0073FF24;
extern const Name D_006F8510;
extern const char D_006F8530[], D_006F8540[];
extern char D_0073FF50[][64];
void func_0054035C(Menu *);
void func_0038BE20(void *);
void *func_002716BC();
void func_003714F4(void *, const Name *, const char *);
void func_00288530(s32);
void func_0038BE74(void *);
void func_0036EE10();
void *func_00252E1C();
void *func_00252CD8(void *, s32, s32);
void func_0026E704(Cursor *, void *);
void func_0026EA7C(Cursor *);
s32 func_00252CBC(void *, s32, s32);
void func_0026E7D8(Cursor *);
void func_00252CA4(void *, s32, s32);
void *func_00281870();
void *func_00281994(void *);
void Octaword_fromText(Name *, const char *);
void *func_00280190(void *, const Name *);
u8 func_0026AFD8(void *, const Name *, const Name *);
void func_0026EA64(Cursor *);
void *func_0026EA10(Cursor *, s32);
void func_003199F8(Player *, void *);
const Name *func_0026E8BC(Cursor *, s32);
void func_0053F828(Table *);
}

extern "C" void func_0053F1D8(Menu *self)
{
    Name name, key;
    Cursor old, next;
    if (!D_0073FF3A)
        func_0054035C(self);
    if (!self->enabled)
        return;

    func_0038BE20(&D_006926F0);
    void *state = func_002716BC();
    Name *copy = &name;
    *copy = D_006F8510;
    func_003714F4(state, copy, D_0073FF50[D_0073FF28]);
    if (D_0073FF24) {
        delete D_006926FC;
        delete D_006926F8;
        delete D_00692700;
        delete D_00692704;
        delete D_00692708;
        delete D_0069270C;
        delete D_00692710;
        func_00288530(15);
        func_0038BE74(&D_006926F0);
        delete self->scene;
        func_0036EE10();
        self->active = false;
        self->enabled = false;
        D_0073FF24 = false;
    }

    void *mgr = func_00252E1C();
    if (self->previous >= 0) {
        Cursor *c = &old;
        func_0026E704(c, func_00252CD8(mgr, self->key, self->previous));
        func_0026EA7C(c);
        func_00252CBC(mgr, self->key, self->previous);
        self->previous = -1;
        func_0026E7D8(c);
    }
    if (self->pending < 0) {
        if (self->current != D_0073FF28) {
            self->pending = D_0073FF28;
            func_00252CA4(mgr, self->key, self->pending);
            void *root = func_00281994(func_00281870());
            Octaword_fromText(&name, D_006F8530);
            void *item = func_00280190(root, &name);
            Octaword_fromText(&key, D_006F8540);
            Octaword_fromText(&name, D_006F8540);
            func_0026AFD8(item, &key, &name);
            Table *table = D_00692714;
            table->done[1] = table->done[0] = true;
        }
    } else if (self->pending != self->current && func_00252CD8(mgr, self->key, self->pending)) {
        Cursor *c = &next;
        func_0026E704(c, func_00252CD8(mgr, self->key, self->pending));
        func_0026EA64(c);
        for (s32 i = 0; i < 8; ++i) {
            Table *table = D_00692714;
            void *entry = func_0026EA10(c, i);
            /* matching device: add the byte offset to the table base before the field displacement. */
            *(void **)((u8 *)table->entries + (i << 2)) = entry;
            table->next = 2;
            table->index = 0;
            table->timer = 0;
            table->state = 0;
            table->alpha = 1.0f;
        }
        Table *first = D_00692714;
        func_003199F8(&first->players[0], first->entries[0]);
        first->done[0] = false;
        Table *second = D_00692714;
        func_003199F8(&second->players[1], second->entries[1]);
        second->done[1] = false;
        void *root = func_00281994(func_00281870());
        Octaword_fromText(&key, D_006F8530);
        void *item = func_00280190(root, &key);
        Octaword_fromText(&key, D_006F8540);
        func_0026AFD8(item, &key, func_0026E8BC(c, 0));
        self->previous = self->current;
        self->current = self->pending;
        self->pending = -1;
        func_0026E7D8(c);
    }
    func_0053F828(D_00692714);
}
