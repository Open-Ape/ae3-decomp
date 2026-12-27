/* matching device: -mvu0-use-vf1-vf31 is the shared folder option. */
#include "common.h"
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };
typedef void (*State)();

/* A negative count is unused. A maximum of zero or less means unlimited. */
struct Slot {
    s16 count, maximum;
    bool disabled;
    u8 pad5;

    bool ready() const { bool r; if (maximum <= 0 || (r = false, count > 0)) r = true; return r; }
    bool blocked() const { return disabled; }
};

/* The player body, 0x70 bytes into the player. */
struct Body {
    u8 pad0[0x1D0];
    Slot slots[4];
    u8 pad1E8[0x28];
    s128 position;
    u8 pad220[0x4B4];
    f32 speed;
    u8 pad6D8[0x16];
    s16 cameraDelay;
    s16 timerA, timerB;
    s32 flags;
    u8 pad6F8[4];
    s32 debug;
    s32 mode;
    u8 pad704[4];
    s32 weapon;
    u8 pad70C[0x10];
    s32 step;
    u8 pad720[0x20];
    State state;
#ifdef VERSION_SCPS_15096
    u8 pad744[0xC];
#else
    u8 pad744[0x10];
#endif
    bool canClimb, canFall;
#ifdef VERSION_SCPS_15096
    u8 pad752[0x26];
#else
    u8 pad756[0x2A];
#endif
    s32 buzzer;
};

struct Player {
    u8 pad0[0x70];
    Body body;
    u8 pad7F4[0x1C];
};
struct Buttons { s32 held, pressed; };
struct Pad { u8 pad0[0x18]; Buttons buttons; };
struct SaveState { u8 pad0[0x24]; s32 flags; };

extern "C" {
extern s32 game_buildKind, D_00693A4C;
extern f32 game_pictureTime;
extern Pad pads_states;
extern SaveState D_00693A28;
extern const s128 D_00700BB0, D_00700BC0;
extern Name D_00700BD0, D_00700BF0, D_00700C10, D_00700C30, D_00700C50, D_00700C70, D_00700C90;
extern const char D_00700CB0[], D_00700CC8[];
void mgsPlayer_resetViewCamera(Body *, const Name *);
void mgsCamera_startView(const Name *, s32);
void mgsCamera_endView(const Name *, s32);
void MGSBombEntity_detonateOldest();
s32 MGSBombEntity_getCount();
void MGSPlayerBody_readInput(Body *, s32);
s32 MGSPlayerBody_isButtonHeld(Body *, s32);
s32 MGSPlayerBody_isButtonPressed(Body *, s32);
void MGSPlayerBody_showWeapon(Body *);
s32 MGSPlayerBody_isNoseInWater(Body *);
s32 MGSPlayerBody_isInDeathVolume(Body *);
void MGSPlayerBody_keepOffMonkeys(Body *);
void Octaword_fromText(Name *, const char *);
void sound_play(const Name *);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
void MGSPlayerBody_stateFlyFreely();
void MGSPlayerBody_stateDrown();
void MGSPlayerBody_stateFallToDeath();
}

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: read the rotated Y lane as a float. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

#define REFILL(slot, amount) \
    if (slot.count >= 0 && slot.maximum >= 0) { \
        slot.count += amount; \
        if (slot.maximum < slot.count) \
            slot.count = slot.maximum; \
    }

static inline bool usable(Body *body, s32 slot)
{
    if (slot == 3)
        return body->slots[3].ready() || MGSBombEntity_getCount();
    return body->slots[slot].ready();
}

static inline void equip(Player *self, Body *body, s32 slot)
{
    Name name;
    body->weapon = slot;
    MGSPlayerBody_showWeapon(&self->body);
    Octaword_fromText(&name, D_00700CB0);
    sound_playAt(&name, FIELD(self, s128, 0x280), 64, 64, 0, 0, 0, 1.0f);
}

static inline bool shouldFall(Body *body)
{
    bool fall = false;
    if (getY(body->position) < -100.0f || (body->canFall && MGSPlayerBody_isInDeathVolume(body)))
        fall = true;
    return fall;
}

/* Each frame before the state function: resets the flags, reads the pad, switches view and weapon, counts timers and
 * starts drowning or falling to death. */
extern "C" void MGSPlayerEntity_beginUpdate(Player *self)
{
    Body *body = &self->body;
    MGSPlayerBody_keepOffMonkeys(body);
    FIELD(self, s128, 0x2A0) = FIELD(self, s128, 0x2B0);
    FIELD(self, s128, 0x2B0) = D_00700BB0;
    FIELD(self, s128, 0x2C0) = D_00700BC0;
    self->body.flags &= 0xFFF80000;
    if (self->body.flags & 0x2000000) {
        self->body.flags |= 0x20;
        FIELD(self, f32, 0x798) = 1.0f;
    }
    MGSPlayerBody_readInput(body, 0);
    if (self->body.cameraDelay > 0)
        self->body.cameraDelay--;
    if (self->body.timerA > 0)
        self->body.timerA--;
    if (FIELD(self, f32, 0x740) >= 0.0f)
        FIELD(self, f32, 0x740) -= game_pictureTime;
    if (FIELD(self, f32, 0x798) >= 0.0f)
        FIELD(self, f32, 0x798) -= game_pictureTime;

    if (game_buildKind != 2) {
        Pad *pad = &pads_states;
        Buttons *buttons = &pad->buttons;
        if ((pad->buttons.held & 0x4000) && (pad->buttons.pressed & 0x100)) {
            if (self->body.debug & 4)
                self->body.debug &= ~6;
            else if (self->body.debug & 2)
                self->body.debug |= 4;
            else
                self->body.debug |= 2;
        }
        if (((buttons->held & 0x4000) && (buttons->pressed & 0x40)) || ((buttons->pressed & 0x4000) && (buttons->held & 0x40))) {
            s32 debug = body->debug;
            body->debug = (u8)(debug & 1) ? debug & ~1 : debug | 1;
        }
        if ((buttons->held & 0x4000) && (buttons->pressed & 0x200)) {
            REFILL(body->slots[1], 15)
            REFILL(body->slots[2], 15)
            REFILL(body->slots[3], 15)
            D_00693A28.flags |= 1;
        }
    }
    if (game_buildKind != 2 && MGSPlayerBody_isButtonHeld(body, 13) && MGSPlayerBody_isButtonHeld(body, 14)) {
        body->step = 0;
        body->state = MGSPlayerBody_stateFlyFreely;
        body->flags |= 0x10;
    }
    {
        Name name = D_00700BD0;
        mgsCamera_endView(&name, 2);
    }
    if (MGSPlayerBody_isButtonHeld(body, 11) || MGSPlayerBody_isButtonHeld(body, 10) || (body->flags & 0x40000000)) {
        if (!(body->flags & 0x8000000)) {
            if (!(body->flags & 0x800000)) {
                body->flags |= 0x800000;
                if (!(body->flags & 0x1000000)) {
                    {
                        Name name = D_00700BF0;
                        mgsCamera_startView(&name, 0);
                    }
                }
                {
                    Name name = D_00700C10;
                    mgsCamera_startView(&name, 0);
                }
                {
                    Name name = D_00700C30;
                    mgsPlayer_resetViewCamera(&self->body, &name);
                }
                body->cameraDelay = 30;
            }
        } else if (MGSPlayerBody_isButtonPressed(body, 11) || MGSPlayerBody_isButtonPressed(body, 10)) {
            if (body->buzzer < 0) {
                Name name;
                Octaword_fromText(&name, D_00700CC8);
                sound_play(&name);
                body->buzzer = 50;
            }
        }
    }
    if (body->buzzer >= 0)
        body->buzzer--;
    if (body->flags & 0x800000) {
        if ((body->flags & 0x8000000) || (!MGSPlayerBody_isButtonHeld(body, 11) && !MGSPlayerBody_isButtonHeld(body, 10) && !(body->flags & 0x40000000))) {
            body->flags &= ~0x800000;
            /* matching device: read the name after the flag store. */
            asm("" : "=m"(D_00700C50) : "m"(body->flags));
            {
                /* matching device: copy the halves by hand in t5 and t4; the asm lines are empty. */
                register s128 lo asm("t5");
                s128 hi;
                lo = D_00700C50.lo;
                hi = D_00700C50.hi;
                asm("" : "+r"(lo) : : "t6", "t7");
                asm("" : "+r"(hi) : : "t6", "t7");
                Name name;
                name.lo = lo;
                name.hi = hi;
                mgsCamera_endView(&name, 2);
            }
            if (!(body->flags & 0x1000000)) {
                {
                    Name name = D_00700C70;
                    mgsCamera_startView(&name, 0);
                }
            }
            {
                Name name = D_00700C90;
                mgsPlayer_resetViewCamera(&self->body, &name);
            }
        }
        if (body->cameraDelay > 0 && body->speed < 0.2f)
            body->cameraDelay = -1;
    }
    if (!(body->flags & 0x80000)) {
        s32 slot = -1;
        if (MGSPlayerBody_isButtonPressed(body, 6))
            slot = 0;
        else if (MGSPlayerBody_isButtonPressed(body, 7))
            slot = 1;
        else if (MGSPlayerBody_isButtonPressed(body, 9))
            slot = 2;
        else if (MGSPlayerBody_isButtonPressed(body, 8))
            slot = 3;
        if (slot == 3) {
            if ((body->slots[3].ready() || MGSBombEntity_getCount()) && !body->slots[slot].blocked())
                equip(self, body, slot);
        } else if (slot != -1) {
            if (body->slots[slot].ready() && !body->slots[slot].blocked())
                equip(self, body, slot);
        }
        if (body->weapon == 3) {
            if (!body->slots[3].ready() && !MGSBombEntity_getCount())
                equip(self, body, 0);
        } else if (!body->slots[body->weapon].ready())
            equip(self, body, 0);
    }
    body->flags |= 0x10000;
    if (body->weapon == 3 && MGSPlayerBody_isButtonPressed(body, 15)) {
        if ((body->flags & 0x1000000) || (D_00693A4C & 1) == 0 || !MGSPlayerBody_isButtonHeld(body, 12))
            MGSBombEntity_detonateOldest();
    }
    body->mode = 14;
    if (body->canClimb && body->state != MGSPlayerBody_stateDrown && MGSPlayerBody_isNoseInWater(body)) {
        body->state = MGSPlayerBody_stateDrown;
        body->step = 0;
        body->flags |= 0x200010;
    } else if (body->state != MGSPlayerBody_stateFallToDeath && shouldFall(body)) {
        body->step = 0;
        body->flags |= 0x200010;
        body->state = MGSPlayerBody_stateFallToDeath;
    }
}
