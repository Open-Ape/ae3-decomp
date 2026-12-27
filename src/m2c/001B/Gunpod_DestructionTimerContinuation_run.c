/* The two 32-byte blocks are inferred to be names from their use in the lookup and dispatch. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 first, second; } Name;
typedef struct Mat276 Mat276;

extern s32 *effects_playWithMatrix(s32 *, s128 *, s32 *);
extern s32 elephant_playSound(void *, s128, f32);
extern Mat276 *Puppet_getMatrix(void *);
extern void Puppet_show(void *, s32);
extern void Puppet_play(void *, s32, u32, s32);
extern Name D_006D63C0;
extern Name D_007353E0;

void Gunpod_DestructionTimerContinuation_run(s32 arg0, s32 arg1, void *self)
{
    s32 handle[4];
    Name first, second;
    void *actor = M2C_FIELD(self, void **, 0x9D0);
    first = D_007353E0;
    effects_playWithMatrix(handle, &first.first, (s32 *)Puppet_getMatrix(actor));

    f32 scale = 1.0f;
    /* matching device: prepare the scale with the address of the second name. */
    __asm__("" : "+f"(scale) : "r"(&second));
    s128 position = M2C_FIELD(actor, s128 *, 0x40);
    second = D_006D63C0;
    elephant_playSound(&second, position, scale);
    if (!M2C_FIELD(self, s32 *, 0xD74)) {
        void *table = M2C_FIELD(self, void **, 0x70);
        s32 limit = 2;
        s32 value;
        if (limit < M2C_FIELD(table, s32 *, 0x3C))
            value = M2C_FIELD(M2C_FIELD(table, void **, 0x38), s32 *, 8);
        else
            value = 0;
        Puppet_play(actor, value, 0, 0);
        Puppet_show(actor, 0);
        actor = M2C_FIELD(self, void **, 0xF68);
        if (actor != NULL)
            Puppet_show(actor, 0);
    }
}
