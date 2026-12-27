#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Owner {
    u8 pad[4];
    u8 *target;
    u8 skip[12];
    void *model;
};

extern "C" {
extern Name D_00708C20, D_00708C40, D_00708C60, D_00708C80;
u8 stage_isSnakeGame(void);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void attentionMark_showQuestion(s32, s32);
s32 sound_playAt(Name, s128, s32, s32, s32, s32, s32, f32);
void monkeyBody_showEmotionWithSound(Owner *, Name, Name);

void monkeyBody_showQuestion(Owner *self)
{
    if (stage_isSnakeGame()) {
        Matrix_00277E6C m = Puppet_markMatrixByName(self->model, Name(D_00708C20));
        attentionMark_showQuestion((s32)m.r, (s32)(self->target + 16));
        sound_playAt(D_00708C40, m.r[3], 64, 64, 0, 0, 0, 1.0f);
    } else {
        monkeyBody_showEmotionWithSound(self, D_00708C80, D_00708C60);
    }
}
}
