// enemy_MonkeyUfo_LaserLookAtContinuation_run: takes the matrix of the model's node named D_006D5280, passes it with the name D_006D52A0 to the
// object at +0x1950 (enemyEffect_playWithMatrix), then resets the step state (table D_00734D00, handler: a static declared here
// whose constructor sets its vtable enemy_MonkeyUfo_LaserAnimContinuation_vtable, guard D_007350F0) and restarts the step counter at +0x608.
// Both calls in one expression keep the two Name copies in separate stack slots (retail 0x90 frame).
#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};

extern const void *enemy_MonkeyUfo_LaserAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_MonkeyUfo_LaserAnimContinuation_vtable) {}
};


struct Owner {
    u8 pad[0x40];
    v4si pos;
};

struct State {
    void *table;
    u8 pad4[4];
    s32 timer;
    bool flag, pad, active;
    u8 pad13[9];
    Handler *handler;
};

struct Model;
struct Self {
    u8 pad[0x34];
    Model *model;
    u8 pad38[0x5E4 - 0x38];
    State state;
    u8 pad600[8];
    u8 steps[0x1950 - 0x608];
    u8 target[1];
};

struct Model;
extern const Name D_006D5280;
extern const Name D_006D52A0;
extern u8 D_00734D00[];
extern "C" Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
extern "C" void enemyEffect_playWithMatrix(void *, Name, const Matrix_00277E6C &, s32) throw();
extern "C" int enemy_ActionMachine_dispatch(void *, int);

extern "C" void enemy_MonkeyUfo_LaserLookAtContinuation_run(void *, void *, Self *self)
{
    static Handler handler;
    enemyEffect_playWithMatrix(self->target, D_006D52A0, Puppet_markMatrixByName(self->model, Name(D_006D5280)), 1);
    self->state.timer = 0;
    self->state.flag = 0;
    self->state.table = D_00734D00;
    self->state.active = 0;
    self->state.handler = &handler;
    enemy_ActionMachine_dispatch(self->steps, 3);
}
