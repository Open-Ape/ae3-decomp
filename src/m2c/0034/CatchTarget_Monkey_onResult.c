#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void CaughtNames_show(s32 **, s32);
void monkeyParry_check(void *);
void CatchTarget_Monkey_answerParry(void *);
Entity *AimTarget_getEntity(void *);
s32 Random_int(void *, s32, s32);
void Matrix_construct(void *);
s32 **CaughtNames_get(s32);
extern s32 gameRandom;
extern s128 D_007128C0; /* "monkey" */
extern s32 D_00712938[4];

/* Mode and choice are inferred from the conditional second draw and the saved index. */
s32 CatchTarget_Monkey_onResult(void *self, s32 requested)
{
    s32 choices[4];
    s128 matrix[4];
    s32 choice;
    /* matching device: retain the selected mode in s4 and the manager in s5. */
    register s32 mode asm("s4");
    register Entity *manager asm("s5");
    MonkeyPart *monkey;
    void *previous, *object, *vt;

    mode = requested;
    if (!requested)
        mode = M2C_FIELD(self, s32 *, 0x70);
    if (mode == 1) {
        CatchTarget_Monkey_answerParry(self);
    } else {
        previous = M2C_FIELD(self, void **, 0x80);
        if (previous) {
            monkeyParry_check(previous);
            M2C_FIELD(self, void **, 0x80) = NULL;
            M2C_FIELD(previous, s8 *, 4) = 0;
        }
        manager = AimTarget_getEntity(self);
        monkey = manager->vtable->query(manager, D_007128C0);
        monkey->vtable->virtual_1C(monkey);

        __builtin_memcpy(choices, D_00712938, sizeof(choices));
        choice = choices[Random_int(&gameRandom, 0, 4)];
        if (mode == 0x12)
            choice = choices[Random_int(&gameRandom, 2, 4)];
        M2C_FIELD(self, s32 *, 0x88) = choice;
        Matrix_construct(matrix);
        M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *, s128 *), 0x10)(self, matrix);
        monkey->vtable->virtual_20(monkey, choice, (const struct Matrix *)matrix);

        vt = (void *)monkey->vtable;
        manager->runsAlways = 1;
        object = ((const MonkeyPartMethods *)vt)->record(monkey);
        CaughtNames_show(CaughtNames_get(0), M2C_FIELD(object, s32 *, 0x3B8));
        M2C_FIELD(self, s32 *, 0x74) = 1;
        M2C_FIELD(self, s128 *, 0x10) = matrix[3];
    }
    return mode;
}
