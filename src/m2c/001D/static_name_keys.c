#include "m2c_ee_packed.h"

extern char D_00693A28[];
extern void MGSPlayStatus_beginGame(void *);

/* Gives the record of the running Mesal Gear Solid game its start values when the program starts. */
void mgsPlayStatus_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00693A28[0] = 0;
        MGSPlayStatus_beginGame(D_00693A28);
        __asm__ volatile ("" ::: "memory");
    }
}

extern s128 D_00745140;
extern s128 D_00745240;

/* Sets where the player is held, 15 units below the bar, when the program starts. */
void hanger_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00745140 = m2c_ee_vec4_bits(0.0f, -15.0f, 0.0f, 1.0f);
    }
}

/* Sets the constant offset of 5 units upwards at which the player is held while he leaves a rope. */
void rope_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00745240 = m2c_ee_vec4_bits(0.0f, 5.0f, 0.0f, 1.0f);
    }
}
