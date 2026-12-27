#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
};

namespace {
struct Matrix {
    s128 row[4];
};

/* Field roles inferred from the state transitions and the damage call. */
struct Actor {
    u8 pad[0x210];
    s128 position;
    v4sf direction;
    u8 pad230[0x4C4];
    u32 flags;
    u32 pad6F8, status;
    s32 mode, pad704, selected, health;
    s32 pad710, pending;
    u8 active;
    f32 timer;
    u8 pad720[0x20];
    void (*next)(Actor *);
    u8 pad744[8];
    f32 damage;
};
}

extern "C" {
extern Name D_006FF520, D_006FF540, D_006FF560;
extern const char D_006FF580[], D_006FF598[], D_006FF5B0[], D_006FF5B8[];
extern const char D_006FF5C0[], D_006FF5D8[];
void MGSPlayerBody_addHealth(Actor *, s32);
int sound_playAt(const Name &, s128, int, int, int, int, int, f32);
char *mgsGameoverScreen_pickStream();
void stageCommand_killPlayer(int);
s32 vibration_play(s32, const Name &, f32, f32) throw();
Matrix Puppet_markMatrixByName(Actor *, const Name &);
void mgsCamera_endView(Name, s32);
void MGSPlayerBody_stateDieInTunnel(Actor *);
void MGSPlayerBody_stateDieStart(Actor *);
void MGSPlayerBody_stateForcedDance(Actor *);
void MGSPlayerBody_stateHeld(Actor *);
void MGSPlayerBody_stateBigDamage(Actor *);
void MGSPlayerBody_stateCrawlDamage(Actor *);
void MGSPlayerBody_stateHangDamage(Actor *);
void MGSPlayerBody_stateSmallDamage(Actor *);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: lane extract */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline v4sf UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

static inline void ChangeState(Actor *self, void (*next)(Actor *))
{
    self->flags |= 0x10;
    self->next = next;
    self->timer = 0;
}

/* Checks in every state whether the player was hit, takes the damage and changes to the fitting damage, death, dance
 * or held state; 1 if the state changed. */
extern "C" s32 MGSPlayerBody_reactToHit(Actor *self)
{
    self->flags &= ~0x10000;
    if (!(self->flags & 0x200000))
        return 0;
    if (self->damage > 0.0f) {
        if (!(self->status & 2)) {
            int amount = (int)(self->damage + 0.001f);
            if (amount > 2)
                amount = 2;
            MGSPlayerBody_addHealth(self, -amount);
        }
        if (self->damage >= 2.0f) {
            sound_playAt(Name(D_006FF580), self->position, 64, 64, 0, 0, 0, 1.0f);
            sound_playAt(Name(D_006FF598), self->position, 64, 64, 0, 0, 0, 1.0f);
        } else {
            sound_playAt(Name(D_006FF5C0), self->position, 64, 64, 0, 0, 0, 1.0f);
            sound_playAt(Name(D_006FF5D8), self->position, 64, 64, 0, 0, 0, 1.0f);
        }
        if (!self->health) {
            if (self->flags & 0x1000000)
                ChangeState(self, MGSPlayerBody_stateDieInTunnel);
            else
                ChangeState(self, MGSPlayerBody_stateDieStart);
            self->mode = 15;
            mgsGameoverScreen_pickStream();
            stageCommand_killPlayer(0);
            vibration_play(0, Name(D_006FF5B8), 1.0f, 1.0f);
            return 1;
        }
        vibration_play(0, Name(D_006FF5B0), 1.0f, 1.0f);
    }
    if (self->pending > 0) {
        if (self->flags & 0x1000000) {
            self->pending = -1;
            return 0;
        }
        self->flags = (self->flags | 0x10) & ~0x200000;
        self->next = MGSPlayerBody_stateForcedDance;
        self->timer = 0;
    } else if (self->active) {
        self->flags = (self->flags | 0x10) & ~0x200000;
        self->next = MGSPlayerBody_stateHeld;
        self->timer = 0;
        self->mode = 28;
    } else if (self->flags & 0x400000) {
        if (self->damage > 1.0f && !(self->flags & 0x1000000)) {
            self->flags &= ~0x400000;
            self->next = MGSPlayerBody_stateBigDamage;
            self->timer = 0;
            self->flags |= 0x10;
        } else {
            ChangeState(self, MGSPlayerBody_stateCrawlDamage);
        }
    } else if (self->flags & 0x4000) {
        ChangeState(self, MGSPlayerBody_stateHangDamage);
    } else if (self->flags & 2) {
        if (self->selected) {
            Matrix m = Puppet_markMatrixByName(self, Name(D_006FF520));
            self->position = m.row[3];
        }
        if (Dot(self->direction, UnitZ()) > 0.1f)
            mgsCamera_endView(D_006FF540, 0);
        else
            mgsCamera_endView(D_006FF560, 2);
        self->next = MGSPlayerBody_stateSmallDamage;
        self->timer = 0;
        self->flags |= 0x10;
    } else if ((bool)(self->flags & 1)) {
        ChangeState(self, MGSPlayerBody_stateSmallDamage);
    } else if (self->flags & 0x2000) {
        self->flags &= ~0x8000000;
        self->next = MGSPlayerBody_stateSmallDamage;
        self->timer = 0;
        self->flags |= 0x10;
    } else {
        if (self->damage > 1.0f)
            ChangeState(self, MGSPlayerBody_stateBigDamage);
        else
            ChangeState(self, MGSPlayerBody_stateSmallDamage);
        self->flags &= ~0x8000000;
    }
    return 1;
}
