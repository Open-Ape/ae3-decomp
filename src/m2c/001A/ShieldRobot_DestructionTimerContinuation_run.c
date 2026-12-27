#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 part[2]; } Name;
typedef struct { s128 row[4]; } Matrix;
extern Name D_006D38C0, D_00733CF0;
extern s32 gameRandom;

s32 shieldRobot_playSound(Name *, s128, f32);
s32 Puppet_getNodeMatrices(void *);
s32 Puppet_getNodeCount(void *);
Matrix *Puppet_getMatrix(void *);
s32 Random_int(void *, s32, s32);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, Matrix *, Matrix *);
void *effects_playWithMatrix(void *, Name *, Matrix *);
void Puppet_show(void *, s32);
void *enemy_getCenterMarkName(void);
s32 Puppet_getMarkMatrixByName(void *, const void *, Matrix *);
s32 dropItems(void *, s32, s32, s32);
s32 getAreaValues(void);
void Variables_setNumber(s32 *, s32, s32);

/* Plays an explosion sound and effect on each timer callback and, at count zero, hides the robot, drops items and
 * records destruction in the area. */
void ShieldRobot_DestructionTimerContinuation_run(s32 arg0, s32 arg1, void *self) {
    Name name;
    s128 effect[1];
    Name key;
    Matrix matrix;
    void *actor = M2C_FIELD(self, void **, 0x20);
    Matrix *choices = (Matrix *)Puppet_getNodeMatrices(actor);
    s32 count = Puppet_getNodeCount(actor);
    Matrix *base;
    s128 position;

    position = M2C_FIELD(actor, s128 *, 0x40);
    name = D_006D38C0;
    shieldRobot_playSound(&name, position, 1.0f);
    key = D_00733CF0;
    base = Puppet_getMatrix(actor);
    choices += Random_int(&gameRandom, 0, count);
    Matrix_construct(&matrix);
    Matrix_multiply(&matrix, base, choices);
    /* matching device: pass the local key in a1 after setting up the output pointer. */
    register Name *ptr asm("a1") = &key;
    /* matching device: keep this address in a1 until the call. */
    __asm__("" : "+r"(ptr));
    effects_playWithMatrix(effect, ptr, &matrix);
    if (M2C_FIELD(self, s32 *, 0x608) == 0) {
        Puppet_show(actor, 0);
        M2C_FIELD(actor, s8 *, 0xA2) = 0;
        M2C_FIELD(actor, s32 *, 0xA4) = 0;
        M2C_FIELD(self, s8 *, 0x6D8) = 0;
        Matrix_construct(&matrix);
        Puppet_getMarkMatrixByName(actor, enemy_getCenterMarkName(), &matrix);
        dropItems(&matrix.row[3], 0, M2C_FIELD(M2C_FIELD(self, void **, 0x1C), s32 *, 0x254), 0);
        Variables_setNumber((s32 *)getAreaValues(), M2C_FIELD(self, s32 *, 0x14) + 0x10, 1);
    }
}
