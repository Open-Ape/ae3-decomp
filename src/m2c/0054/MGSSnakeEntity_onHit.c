#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSSnakeEntity.h"
void stageCommand_killPlayer(s32);
char *mgsGameoverScreen_pickStreamForSnake(void);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
M2C_UNK sound_playAt(void *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
f32 MGSSnakeEntity_playMotion(void *, void *, f32);
extern M2C_UNK D_006FCF00;
extern M2C_UNK D_006FCF10;
extern M2C_UNK D_006FCF28;
extern M2C_UNK D_006FCF38;
extern M2C_UNK D_006FCF50;
extern M2C_UNK D_006FCF68;
extern M2C_UNK D_006FCF78;

s32 MGSSnakeEntity_onHit(MGSSnakeEntity *self, s32 arg1, s32 arg2, void *arg3) {
    Name name;
    f32 temp_f2;
    s32 var_v0;

    var_v0 = 0;
    temp_f2 = M2C_FIELD(arg3, f32 *, 0x20);
    if (!(self->reactionTime > 0.0f)) {
        if (temp_f2 < 10.0f) {
            name = Octaword_fromText((const char *)&D_006FCF00);
            self->reactionTime = MGSSnakeEntity_playMotion(self, &name, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF10);
            sound_playAt(&name, self->place, 0x40, 0x40, 0, 0, 0, 1.0f);
        } else if (temp_f2 < 20.0f) {
            name = Octaword_fromText((const char *)&D_006FCF28);
            self->reactionTime = MGSSnakeEntity_playMotion(self, &name, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF38);
            sound_playAt(&name, self->place, 0x40, 0x40, 0, 0, 0, 1.0f);
        } else if (temp_f2 <= 30.0f) {
            name = Octaword_fromText((const char *)&D_006FCF50);
            sound_playAt(&name, self->place, 0x40, 0x40, 0, 0, 0, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF68);
            self->reactionTime = MGSSnakeEntity_playMotion(self, &name, 1.0f);
        } else {
            name = Octaword_fromText((const char *)&D_006FCF68);
            self->reactionTime = MGSSnakeEntity_playMotion(self, &name, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF78);
            sound_playAt(&name, self->place, 0x40, 0x40, 0, 0, 0, 1.0f);
            mgsGameoverScreen_pickStreamForSnake();
            stageCommand_killPlayer(1);
        }
        var_v0 = 1;
    }
    return var_v0;
}
