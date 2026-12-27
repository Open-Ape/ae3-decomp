#include "common.h"
#include "m2c_macros.h"
#include "game/movies/ScopeCamera.h"

s32 pauseMenu_isOpen(void);
void FirstPersonHelp_show(void *, s32);
void PlayerCameraBase_zoomByStick(void *);
void ScopeCamera_readTurnInput(void *);
void ScopeCamera_updateView(void *);
s32 rcCar_getCar(void);
s32 PlayerBody_drivesCar(void *);
s32 **FirstPersonHelp_get(s32);

/* Updates the scope and its help each frame, suspending the view while paused and waiting 0.22 seconds after entry
 * before accepting turn or zoom input. */
void ScopeCamera_moveView(ScopeCamera *self)
{
    s32 mode;
    s32 active;
    /* matching device: reuse the saved mode register for the lookup result. */
    register s32 found asm("s1");
    void *state;
    /* matching device: keep the updated state in the first argument register. */
    register void *updated asm("a0");

    active = pauseMenu_isOpen();
    state = FirstPersonHelp_get(0);
    if (active) {
        if (M2C_FIELD(state, s32 *, 0x10) == 2) {
            updated = FirstPersonHelp_get(0);
            mode = 3;
            goto change;
        }
    } else if (M2C_FIELD(state, s32 *, 0x10) == 3) {
        updated = FirstPersonHelp_get(0);
        mode = 2;
change:
        FirstPersonHelp_show(updated, mode);
    }

    if (!active) {
        if (self->unknown_3A0 >= 0.22f) {
            ScopeCamera_readTurnInput(self);
            found = 0;
            if (rcCar_getCar()) {
                void *owner = *(void **)&self->body;
                found = PlayerBody_drivesCar(M2C_FIELD(owner, void **, 0x40));
                found = found != 0;
            }
            if (!(found & 0xFF)) {
                /* matching device: keep the unmasked result live through the branch. */
                __asm__("" : : "r"(found));
                PlayerCameraBase_zoomByStick(self);
            }
        }
        ScopeCamera_updateView(self);
        if (*(u8 *)&self->released && self->unknown_434 != rcCar_getCar())
            *(u8 *)&self->released = 0;
        self->unknown_434 = rcCar_getCar();
    }
}
