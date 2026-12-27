/* matching device: limit the scheduler queue to four entries for the name loads. */
#include "common.h"
#include "name_compare.h"

typedef struct { s128 lo, hi; } Name;

typedef struct { u8 changed; f32 left, right, low, high; } Range;
extern "C" {
int cameras_getCurrent(void);
u8 costumeMenu_isOpen(void);
int *playerCamera_getName(void);
s32 PlayerCameraBase_turnByPad(void *, Range *);
void PlayerCameraBase_setAnchored(void *, bool);

/* Reads manual turns from buttons and, on radar, the left stick, suspending automatic turning when either is used. */
void PlayerCamera_readTurnInput(void *self)
{
    f32 limit = 1.5707961f;
    f32 low = -0.95993096f;

    u8 *obj = (u8 *)cameras_getCurrent();
    if (obj == self && !costumeMenu_isOpen()) {
        Range range;
        Name *other = (Name *)playerCamera_getName();

        /* matching device: keep the flag in t4 through the name comparison. */
        register s32 changed asm("t4") = 0;
        /* matching device: retain the flag register. */
        __asm__("" : "+r"(changed));
        s32 same = 0;
        /* matching device: use the EE packed comparison for both halves of the name. */
        if (sameNameAsm2(*(s128 *)(obj + 0x10), other->lo))
            same = sameNameAsm2(*(s128 *)(obj + 0x20), other->hi) != 0;
        if ((same ^ 1) != 0) {
            changed = 1;
            low = -0.3490658f;
        }
        range.changed = changed;
        range.left = limit;
        range.right = limit;
        range.low = low;
        range.high = 1.2217302f;
        if (PlayerCameraBase_turnByPad(obj, &range))
            PlayerCameraBase_setAnchored(obj, 1);
    }
}
}
