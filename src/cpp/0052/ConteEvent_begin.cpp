#include "common.h"

/* Field names and virtual slots are inferred from the calls and stores. */
struct Pair {
    u128 a;
    u128 b;
};

struct Handle {
    s32 id;
    u8 pad[0xC];
};

struct Node {
    virtual void v0();
    virtual void v1();
    virtual void set(s32, s32);
};

struct Scene {
    virtual void v0();
    virtual void v1();
    virtual Node *find(u128);
};

struct Actor {
    u8 pad0[5];
    u8 active;
    void setActive(s32 on) { active = on; }
};

struct Obj {
    u8 pad0[4];
    Actor *actor;
    u8 done;
    u8 b9;
    u8 bA;
    u8 padB[5];
    u8 data10[1];
};

extern "C" {
extern u128 D_006EFA80; /* "player" */
extern Pair D_006EFA90;
void EntityKinds_constructFromFour(Handle *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
Scene *getPlayer(void);
void ConteScreen_open(Actor *, u8, u8, void *);
void cameras_changeByName(Pair *, s32, f32);
void effects_setEnabled(s32);
void music_fadeTo(f32, f32);

/* Starts a film shoot: stops most kinds of objects, holds the player, opens the screen and changes to the camera of
 * the set; music goes to 40 percent. */
void ConteEvent_begin(Obj *self) {
    Pair p;
    Handle h;

    EntityKinds_constructFromFour(&h, 1, 2, 5, 0);
    entities_setRunningKinds(h.id);
    getPlayer()->find(D_006EFA80)->set(1, 0);
    ConteScreen_open(self->actor, self->b9, self->bA, self->data10);
    self->actor->setActive(1);

    /* matching device: hold the base for the second quadword in t4. */
    register const Pair *q asm("t4") = &D_006EFA90;
    p = *q;
    cameras_changeByName(&p, 0, 0.0f);
    effects_setEnabled(0);
    music_fadeTo(0.4f, 0.33f);
    self->done = 1;
}
}
