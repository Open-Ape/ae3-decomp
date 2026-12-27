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
extern Name D_00708B90, D_00708BB0, D_00708BD0, D_00708BF0;
u8 stage_isSnakeGame(void);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void attentionMark_showExclamation(s32, s32);
s32 sound_playAt(Name, s128, s32, s32, s32, s32, s32, f32);
void monkeyBody_showEmotionWithSound(Owner *, Name, Name);

void monkeyBody_showExclamation(Owner *self)
{
    if (stage_isSnakeGame()) {
        Matrix_00277E6C m = Puppet_markMatrixByName(self->model, Name(D_00708B90));
        attentionMark_showExclamation((s32)m.r, (s32)(self->target + 16));
        sound_playAt(D_00708BB0, m.r[3], 64, 64, 0, 0, 0, 1.0f);
    } else {
        monkeyBody_showEmotionWithSound(self, D_00708BF0, D_00708BD0);
    }
}
}
