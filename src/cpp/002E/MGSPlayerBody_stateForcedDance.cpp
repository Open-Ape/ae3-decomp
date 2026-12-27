#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Matrix {
    s128 row[4];
};

struct Handle {
    u8 b[4];
    Handle(const Handle &);
};

struct Counter {
    s32 limit, count;
    f32 time;
    bool Done() const
    {
        s32 n = limit;
        bool r = false;
        if (n != 0)
            r = (count + (s32)time < n) == 0;
        return r;
    }
};

struct Actor {
    u8 pad[0x6F4];
    int flags;
    u8 pad6F8[8];
    int mode;
    u8 pad704[0x10];
    s32 limit;
    bool waiting;
    f32 timer, countdown;
    u8 pad724[8];
    f32 duration;
    u8 pad730[0x10];
    void (*next)(Actor *);
#ifdef VERSION_SCPS_15096
    u8 pad744[0x24];
#else
    u8 pad744[0x2C];
#endif
    Counter *counter;
    u8 pad774[8];
    Handle effect;
};

extern "C" {
extern f32 game_pictureTime;
extern Name D_006FF850;
extern Name D_006FF870;
extern char D_006FF890[];
void Matrix_construct(Matrix *);
s32 Puppet_getMarkMatrixByName(Actor *, const Name &, Matrix *);
Handle effects_playAt(Name, s128);
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
void *EffectHandle_placement(Handle *);
void EffectPlacement_setMatrix(void *, const Matrix &);
s32 StruggleCounter_update(Counter *);
int MGSPlayerBody_reactToHit(Actor *);
void MGSPlayerBody_stateStandOrRun(Actor *);
}

/* Player state: has to dance and can do nothing else until the time is over, sooner if the user moves the sticks, or
 * until he is hit. */
extern "C" void MGSPlayerBody_stateForcedDance(Actor *self)
{
    Matrix m;
    Matrix_construct(&m);
    Puppet_getMarkMatrixByName(self, Name(D_006FF850), &m);
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF870, 1.0f, 0);
        self->duration -= game_pictureTime;
        Counter *c = new Counter;
        c->limit = self->limit;
        c->count = 0;
        c->time = 0;
        self->counter = c;
        self->limit = -1;
        self->waiting = false;
        self->countdown = 0;
    }
    self->countdown -= game_pictureTime;
    if (self->countdown < 0) {
        self->effect = effects_playAt(Name(D_006FF890), m.row[3]);
        self->countdown = 1.0f;
    }
    EffectPlacement_setMatrix(EffectHandle_placement(&self->effect), m);
    Counter *c = self->counter;
    if (c)
        StruggleCounter_update(c);
    self->timer += game_pictureTime;
    self->mode = 28;
    self->flags |= 0x20;
    if (MGSPlayerBody_reactToHit(self)) {
        self->waiting = false;
        if (self->counter)
            delete self->counter;
        self->counter = 0;
        return;
    }
    if (c && c->Done()) {
        self->waiting = false;
        if (self->counter)
            delete self->counter;
        self->timer = 0;
        self->next = MGSPlayerBody_stateStandOrRun;
        self->flags |= 0x10;
        self->counter = 0;
    }
}
