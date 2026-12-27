/* matching device: -Os -G0 -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"

extern const void *PowerLoader_SpinHammerMoveContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&PowerLoader_SpinHammerMoveContinuation_vtable) {}
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

struct Name {
    char s[32];
} __attribute__((aligned(16)));

struct Mover {
    u8 pad[0x4];
    void *body;
    u8 pad8[0x44 - 0x8];
    f32 unk44;
    u8 pad48[0x5C - 0x48];
    s32 mode;
    u8 pad60[0x64 - 0x60];
    s32 unk64;
    u8 b68;
    bool b69;
    u8 pad6A[0x78 - 0x6A];
    Handler *handler;
    u8 pad7C[0x84 - 0x7C];
    u8 steps[4];
};

struct Owner {
    u8 pad[0x30];
    void *body;
    u8 pad34[0x3F0 - 0x34];
    Mover mover;
    u8 pad478[0x6FD - 0x478];
    u8 b6FD;
    u8 pad6FE[0x2FF0 - 0x6FE];
    u8 unk2FF0[1];
};

struct Step {
    u8 pad[0x4];
    Owner *owner;
    s32 unk8;
    s32 unkC;
    bool b10;
};

extern "C" void *Puppet_getMatrix(void *) throw();
extern "C" s32 enemyEffect_playWithMatrix(void *, const Name &, void *, s32) throw();
extern "C" void enemy_Move_begin(Mover *, f32, f32, f32);

/* Enables the reaction guard, resets the spin timers and starts movement with the running effect before accepting the
 * action. */
extern "C" int PowerLoaderSpinHammer_tryStart(Step *self)
{
    self->b10 = 0;
    Owner *o = self->owner;
    o->b6FD = 1;
    Name name = {"fx_zak_TnkRun_m"};
    self->unk8 = 0;
    /* matching device: Keep the action pointer live between the two clears. */
    __asm__("" : "+r"(self));
    self->unkC = 0;
    enemyEffect_playWithMatrix(self->owner->unk2FF0, name, Puppet_getMatrix(o->body), 1);
    int speed = 70;
    f32 turn = 6.981316f;
    f32 accel = 100.0f;
    static Handler handler;
    Owner *o2 = self->owner;
    self->b10 = 1;
    /* matching device: Keep acceleration in the FPU through the guard check. */
    __asm__("" : "+f"(accel) : : "memory");
    o2->mover.mode = 2;
    o2->mover.body = o2->body;
    o2->mover.b69 = 1;
    enemy_Move_begin(&o2->mover, speed, accel, turn);
    /* matching device: Keep the owner reload after the mover call. */
    __asm__ volatile("" : : "r"(self));
    Owner *o3 = self->owner;
    o3->mover.handler = &handler;
    o3->mover.unk64 = 0;
    o3->mover.b68 = 0;
    o3->mover.unk44 = 50.0f;
    o3->mover.b69 = 1;
    enemy_ActionMachine_dispatch(o3->mover.steps, 3);
    return 1;
}
