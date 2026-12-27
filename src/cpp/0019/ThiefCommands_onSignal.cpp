#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

/* The pose holds three unit rows and a position. */
struct Matrix { u128 row[4]; };
struct Handle { s16 index, id; };
struct Params {
    u8 pad0[0x208];
    f32 angle;
};
struct Model {
    u8 pad0[0x40];
    u128 pos;
    u8 pad50[0xA2 - 0x50];
    bool paused;
    u8 padA3;
    s32 frame;
};
struct Component { u8 body[0xA0], blend[0x30]; };
struct State {
    u8 pad0[0x38];
    Params *params;
    Model *model;
    u8 pad40[0x430 - 0x40];
    u8 mover[4];
    Model *moving;
    u8 pad438[0x474 - 0x438];
    f32 limit;
    u8 pad478[0x48C - 0x478];
    s32 mode;
    u8 pad490[4];
    f32 elapsed;
    bool arrived, active;
    u8 pad49A[0x4A8 - 0x49A];
    s32 pending;
    u8 pad4AC[8];
    u8 sequence[0x704 - 0x4B4];
    void *mesh;
    u8 pad708[8];
    u128 target;
    u8 pad720[0x760 - 0x720];
    bool visible;
    u8 pad761[0xF];
    Component components[1];
};
struct Self {
    void *owner;
    State *state;
};

extern "C" {
extern const Name D_006D17F0, D_006D1810, D_006D1830, D_006D1850, D_006D1870;
Name Octaword_fromText(const char *) throw();
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
/* matching device: the definition types the last two arguments as pointer and integer. */
void Zenmai_initialize(void *, Model *, const char *, s32, void *);
void Zenmai_show(void *, s32);
void Zenmai_setDirection(void *, f32);
void Pulse_start(void *);
void enemy_Move_begin(void *, f32, f32, f32);
u128 entity_getNearestTargetPoint(void *, u128);
u128 thief_findGround(u128 *);
s32 enemy_ActionMachine_dispatch(void *, s32);
void Puppet_show(Model *, s32);
void Matrix_construct(Matrix *);
void *enemy_getCenterMarkName();
/* matching device: the second argument is a pointer here; the result is not used. */
s32 Puppet_getMarkMatrixByName(Model *, void *, Matrix *);
/* matching device: typed arguments; the returned pointer is not used here. */
void effects_playWithMatrix(Handle *, const Name *, const Matrix *);
}

/* Turns the wind-up key, starts or cancels rush movement, or hides the thief with the teleport effects and has its
 * entity removed, as the motion data asks. */
extern "C" void ThiefCommands_onSignal(Self *self, s32, s32, char **argv)
{
    Name cmd = Octaword_fromText(argv[0]);
    Name c;

    c = D_006D17F0;
    if (cmd == c) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], "init") == 0) {
            Zenmai_initialize(&self->state->components[idx], self->state->model, argv[3], atoi(argv[4]), 0);
        } else if (strcmp(argv[2], "rotate") == 0) {
            Zenmai_show(&self->state->components[idx], 1);
            Zenmai_setDirection(&self->state->components[idx], atoff(argv[3]));
            Pulse_start(self->state->components[idx].blend);
        }
        return;
    }
    c = D_006D1810;
    if (cmd == c) {
        if (strcmp(argv[1], "start") == 0) {
            State *b = self->state;
            f32 zero = 0.0f;
            b->moving = b->model;
            b->active = true;
            b->mode = 2;
            f32 angle = b->params->angle * 0.017453290f;
            enemy_Move_begin(self->state->mover, atoff(argv[2]), zero, angle);
            State *s = self->state;
            s->elapsed = zero;
            s->arrived = false;
            s->limit = 300.0f;
            u128 pos = entity_getNearestTargetPoint(s->mesh, s->model->pos);
            s->target = thief_findGround(&pos);
            enemy_ActionMachine_dispatch(self->state->sequence, 3);
        } else if (strcmp(argv[1], "stop") == 0) {
            self->state->pending = 0;
            enemy_ActionMachine_dispatch(self->state->sequence, 1);
        }
        return;
    }
    c = D_006D1830;
    if (cmd == c) {
        Matrix m;
        Handle result;
        Name first, source, second;
        Puppet_show(self->state->model, 0);
        Model *model = self->state->model;
        model->frame = 0;
        model->paused = false;
        Matrix_construct(&m);
        Puppet_getMarkMatrixByName(self->state->model, enemy_getCenterMarkName(), &m);
        source = D_006D1850;
        first = source;
        effects_playWithMatrix(&result, &first, &m);
        source = D_006D1870;
        second = source;
        effects_playWithMatrix(&result, &second, &m);
        self->state->visible = false;
    }
}
