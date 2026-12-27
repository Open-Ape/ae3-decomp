/* matching device: compile with -Os -G0 --param max-pending-list-length=8 to preserve instruction order and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

typedef struct { u8 pad[0x40]; v4si q40; v4si q50; } O;
typedef struct {
    u8 pad[0x20]; O *h20; u8 pad24[0x654]; u8 h678[0x1C]; u8 h694; u8 h695;
    u8 pad696[0x2A]; v4si q6C0; u8 pad6D0[0x2910]; u8 h2FE0[4];
} S;
extern u8 preference_enemy_debug;
extern u8 preference_hideAll;
s128 PowerLoader_getPlayerPoint(u8 *);
void SightSensor_update(void *, v4si *, v4si *, v4si *);
s32 Puppet_getMatrix(O *);
s32 enemyEffect_updateMatrix(s32 *, s32);

/* Tracks the player's nearest target point, tests sight and updates the running effect during approach. */
s32 PowerLoader_updateApproach(S *self)
{
    u8 flag;
    u8 enabled;
    self->q6C0 = (v4si)PowerLoader_getPlayerPoint((u8 *)self);
    u8 *dest = self->h678;
    flag = 0;
    if (preference_enemy_debug) {
        flag = preference_hideAll == 0;
    }
    enabled = flag;
    /* matching device: end the flag calculation before storing both bytes. */
    __asm__("" : "+r"(flag));
    self->h694 = enabled;
    self->h695 = 1;
    {
        O *obj = self->h20;
        v4si b;
        v4si a;
        b = obj->q50;
        a = obj->q40;
        v4si *second = &b;
        SightSensor_update(dest, &a, second, &self->q6C0);
    }
    /* matching device: finish the vector call before reloading the object. */
    __asm__ volatile("" ::: "memory");
    enemyEffect_updateMatrix((s32 *)self->h2FE0, Puppet_getMatrix(self->h20));
    return 0;
}
