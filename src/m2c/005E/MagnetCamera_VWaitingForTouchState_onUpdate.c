#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void cameras_changeByName(void *, M2C_UNK, f32);
/* Name constructor with explicit destination storage. */
void Octaword_fromText(void *, const void *);
void EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(void *, f32);
f32 Timer_get();
void Timer_advance(M2C_UNK **, f32);
extern M2C_UNK MagnetCamera_VWaitingForEscape_vtable;
extern M2C_UNK D_00719450;

/* Switches the view to the magnet camera once the player has been in its area for more than 0.1 seconds, then waits
 * for the player to leave. */
void MagnetCamera_VWaitingForTouchState_onUpdate(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    s32 var_t6;
    void *temp_a0;

    temp_s0 = arg0 + 0x40;
    Timer_advance(temp_s0, 1.0f);
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    if (Timer_get(temp_s0) > 0.1f) {
        var_t6 = 1;
        if (!(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0x1D4) > 0.1f)) {
            var_t6 = 0;
        }
        if (var_t6 & 0xFF) {
            temp_s0_2 = _Znwj(0x50);
            Octaword_fromText(sp, &D_00719450);
            {
                /* matching device: keep the a0 argument live during call setup. */
                register __typeof__(temp_s0_2) arg asm("a0") = temp_s0_2;
                __asm__("" : "+r"(arg));
                EntityState_construct_base(arg, sp);
            }
            *temp_s0_2 = &MagnetCamera_VWaitingForEscape_vtable;
            Timer_set((u8 *)temp_s0_2 + 0x40, 0.0f);
            EntityState_changeTo(arg0, temp_s0_2);
            temp_a0 = M2C_FIELD(arg0, void **, 0x14);
            cameras_changeByName(temp_a0 + 0x80, 0, M2C_FIELD(temp_a0, f32 *, 0xE0));
        }
    }
}
