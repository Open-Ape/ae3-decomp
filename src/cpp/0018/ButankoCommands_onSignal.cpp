#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Handle {
    s16 a, b;
    Handle() : a(-1), b(-1) {}
};

struct Info {
    u8 pad0[0x14];
    const char *start;
    const char *stop;
};

struct Model {
    u8 pad0[0x40];
    u128 pos;
};

struct Params {
    u8 pad0[0x208];
    f32 angle;
};

struct Elem {
    u8 pad[0xD0];
};

struct Body {
    u8 pad0[0x10];
    u8 unk10[0x1C];
    Params *params;
    Model *model;
    u8 pad34[0x460 - 0x34];
    u8 unk460[4];
    Model *model464;
    u8 pad468[0x4A4 - 0x468];
    f32 unk4A4;
    u8 pad4A8[0x4BC - 0x4A8];
    s32 unk4BC;
    u8 pad4C0[4];
    f32 unk4C4;
    bool unk4C8;
    bool unk4C9;
    u8 pad4CA[0x4D8 - 0x4CA];
    s32 unk4D8;
    u8 pad4DC[8];
    u8 unk4E4[0x790 - 0x4E4];
    u128 unk790;
    u8 pad7A0[0x7E0 - 0x7A0];
    Elem elems[1];
};

struct Self {
    u8 pad0[4];
    Body *body;
};

extern "C" {
extern Name D_006D0E70, D_006D0E90, D_006D0EB0, D_006D0ED0, D_006D0EF0, D_006D0F10, D_006D0F30;
extern u8 D_006D1580[];
Name Octaword_fromText(const char *) throw();
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
void Zenmai_initialize(void *, Model *, const char *, s32, void *);
void Zenmai_show(void *, s32);
void Zenmai_setDirection(void *, f32);
void Pulse_start(void *);
void ClutAnimation_setClip(void *, void *);
s32 butanko_playSound(const Name &, u128, f32);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void enemyEffect_playWithMatrix(Handle *, const Name &, const Matrix_00277E6C &, s32);
void enemy_Move_begin(void *, f32, f32, f32);
s128 enemy_Butanko_getPlayerPoint(void *);
v4si butanko_findGround(u128 *);
s32 enemy_ActionMachine_dispatch(void *, s32);
}

/* Applies motion commands to the wind-up key, countdown palette or rush movement, sounds and leg effects. */
extern "C" void ButankoCommands_onSignal(Self *self, s32 a1, s32 a2, char **argv)
{
    Name cmd = Octaword_fromText(argv[0]);
    Name c;

    c = D_006D0E70;
    if (cmd == c) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], "init") == 0) {
            Zenmai_initialize(&self->body->elems[idx], self->body->model, argv[3], atoi(argv[4]), (u8 *)self->body + 0xDA0);
        } else if (strcmp(argv[2], "rotate") == 0) {
            Zenmai_show(&self->body->elems[idx], 1);
            Zenmai_setDirection(&self->body->elems[idx], atoff(argv[3]));
            Pulse_start((u8 *)&self->body->elems[idx] + 0xA0);
        }
        return;
    }
    c = D_006D0E90;
    if (cmd == c) {
        switch (atoi(argv[1])) {
        case 1:
            ClutAnimation_setClip((u8 *)self->body + 0xCF8, D_006D1580);
            break;
        case 2:
            ClutAnimation_setClip((u8 *)self->body + 0xCF8, D_006D1580);
            break;
        case 3:
            ClutAnimation_setClip((u8 *)self->body + 0xCF8, D_006D1580);
            break;
        }
        return;
    }
    c = D_006D0EB0;
    if (cmd == c) {
        if (strcmp(argv[1], "start") == 0) {
            f32 t = atoff(argv[2]);
            u128 pos = self->body->model->pos;
            butanko_playSound(Octaword_fromText((*(Info **)((u8 *)self->body + 0xDA8))->start), pos, 1.0f);
            Handle h;
            enemyEffect_playWithMatrix(&h, Name(D_006D0EF0), Puppet_markMatrixByName(self->body->model, Name(D_006D0ED0)), 1);
            enemyEffect_playWithMatrix(&h, Name(D_006D0F30), Puppet_markMatrixByName(self->body->model, Name(D_006D0F10)), 1);
            Body *b = self->body;
            b->model464 = b->model;
            b->unk4C9 = 1;
            b->unk4BC = 2;
            enemy_Move_begin(b->unk460, t, 0.0f, b->params->angle * 0.017453290f);
            Body *c = self->body;
            c->unk4A4 = t;
            c->unk4C4 = 3.0f;
            c->unk4C8 = 0;
            u128 v = enemy_Butanko_getPlayerPoint(c->unk10);
            c->unk790 = (u128)butanko_findGround(&v);
            enemy_ActionMachine_dispatch(self->body->unk4E4, 3);
        } else if (strcmp(argv[1], "stop") == 0) {
            u128 pos = self->body->model->pos;
            butanko_playSound(Octaword_fromText((*(Info **)((u8 *)self->body + 0xDA8))->stop), pos, 1.0f);
            self->body->unk4D8 = 0;
            enemy_ActionMachine_dispatch(self->body->unk4E4, 1);
        }
    }
}
