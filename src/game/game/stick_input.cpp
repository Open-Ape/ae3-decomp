/*
 * The sticks of the two controllers, once per frame: direction, direction in the world, turns. And two small helpers that count
 * with them: two buttons pressed together, and the shaking that frees the player.
 */
#include "game/game/stick_input.h"
#include "game/screen/pad_input.h"
#include "game/game/vector_math.h"

extern "C" {
extern PadInput pads_states[2];                          /* what the controllers do in this frame */
extern f32 game_pictureTime;                                  /* seconds of this frame */

void Stick_construct(Stick *self, s32 controller, s32 side);
void StickInput_construct_empty(StickInput *self);
void StickInput_update(StickInput *self);
void Stick_update(Stick *self);
void Stick_updateDirection(Stick *self);
void Stick_updateTurns(Stick *self);
}

static inline const PadInput *padOf(s32 controller)
{
    return &pads_states[stickInputs[controller].controller];
}

extern "C" {

void stickInputs_initialize()
{
    for (s32 i = 0; i < 2; i++) {
        StickInput *input = &stickInputs[i];
        StickInput made(i);
        *input = made;
    }
}

/* Nothing has to be given back. */
void stickInputs_finish()
{
}

void stickInputs_update()
{
    for (s32 i = 0; i < 2; ++i)
        StickInput_update(&stickInputs[i]);
}

}

/* matching device: a stick is copied in seven parts of 16 bytes. */
struct StickPart {
    u128 quad;
    StickPart() {}
    StickPart &operator=(const StickPart &other) { quad = other.quad; return *this; }
};

struct StickParts {
    StickPart a, b, c, d, e, f, g;
    StickParts() {}
};

/* Stick_construct with a stick as its result. */
extern "C" StickParts Stick_make(s32 controller, s32 side) asm("Stick_construct");

StickInput::StickInput(s32 controller) : controller(controller)
{
    for (s32 i = 0; i < 2; i++) {
        /* matching device: the distance is added before the address of the object. */
        *(StickParts *)(i * sizeof(Stick) + (u32)this + 0x10) = Stick_make(controller, i);
    }
}

extern "C" {

void StickInput_update(StickInput *self)
{
    for (s32 i = 0; i < 2; ++i)
        Stick_update(&self->sticks[i]);
}

void Stick_update(Stick *self)
{
    Stick_updateDirection(self);
    Stick_updateTurns(self);
}

/* Stick_updateDirection is in src/game/game/stick_input/Stick_updateDirection.cpp. */

/* A turn is a change by more than 90 degrees since the last one, without letting go. Moves such as the whirl with the club
 * count them (turns), and StruggleCounter counts the changes. */
void Stick_updateTurns(Stick *self)
{
    const PadInput *pad = &pads_states[stickInputs[self->controller].controller];
    s128 pushed;
    if (self->side == 1)
        pushed = makeVector(pad->right.x, 0.0f, pad->right.y, 0.0f);
    else
        pushed = makeVector(pad->left.x, 0.0f, pad->left.y, 0.0f);
    Vec v = (Vec)pushed;
    s128 direction = raw(normalize(v));
    f32 length = __builtin_sqrtf(dot(v, v));
    self->turned = false;
    self->changed = false;
    Vec old = (Vec)self->turnDirection.quad;
    f32 oldLength = __builtin_sqrtf(dot(old, old));
    if (length > 0.0f) {
        if (oldLength == 0.0f || dot(old, (Vec)direction) < 0.0f) {
            self->turnedRight = getY(cross(old, (Vec)direction)) < 0.0f;
            self->turnDirection.quad = direction;
            self->turnTime = 0.5f;
            if (oldLength > 0.0f)
                self->turned = true;
            self->changed = true;
        }
    } else if (oldLength > 0.0f) {
        self->turnDirection.quad = makeVector(0.0f, 0.0f, 0.0f, 0.0f);
        self->changed = true;
    }
    if (self->changed)
        self->changes++;
    if (self->turned) {
        self->turns++;
        self->calm = false;
    } else {
        self->turnTime -= game_pictureTime;
        if (self->turnTime <= 0.0f) {
            self->turnTime = 0.0f;
            self->calm = true;
            self->turns = 0;
            self->changes = 0;
        }
    }
}

static inline s32 isHeld(s32 controller, s32 button) { return (padOf(controller)->held & (1 << button)) != 0; }
static inline s32 isPressed(s32 controller, s32 button) { return (padOf(controller)->pressed & (1 << button)) != 0; }

/* A button that is let go while the window is open is seen as well. */
void ButtonPair_update(ButtonPair *self)
{
    s32 pressed1 = isPressed(self->controller, self->first);
    s32 held1 = isHeld(self->controller, self->first);
    s32 pressed2 = isPressed(self->controller, self->second);
    s32 held2 = isHeld(self->controller, self->second);
    if (self->framesLeft == 0) {
        s32 now = pressed1 | (pressed2 << 1);
        if (now) {
            self->seen = now;
            self->framesLeft = self->window;
        }
    } else if (--self->framesLeft == 0) {
        self->framesLeft = 0;
        self->together = false;
    }
    if (self->framesLeft != 0) {
        s32 released1 = !held1;
        s32 released2 = !held2;
        released2 = (self->seen & 2) ? released2 : 0;
        released1 = (self->seen & 1) ? released1 : 0;
        self->seen = (pressed1 | self->seen) | (released1 | ((pressed2 | released2) << 1));
        if (self->seen == 3)
            self->together = true;
    }
}

/* Only the first controller. */
s32 StruggleCounter_update(StruggleCounter *self)
{
    f32 frames = game_pictureTime * 30.0f;
    /* matching device: the result is counted in its register from the beginning. */
    register s32 thrown asm("$2") = stickInputs[0].sticks[0].changed != 0;
    if (stickInputs[0].sticks[1].changed)
        thrown++;
    self->count += thrown;
    self->time += frames;
    return thrown;
}

/* The initialiser of this file, as the compiler makes it: constructs the two StickInput before main. */
void stickInputs_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        s32 left = 1;
        StickInput *input = stickInputs;
        do {
            left--;
            StickInput_construct_empty(input);
            input++;
        } while (left != -1);
    }
}

void stickInputs_runInitStatics()
{
    stickInputs_initStatics(1, 0xFFFF);
}

/* What the original had inside the classes. */

void Stick_construct(Stick *self, s32 controller, s32 side)
{
    self->controller = controller;
    self->side = side;
    self->pushed = false;
    self->pushedBefore = false;
    self->unknown_0A = false;
    self->turnDirection.quad = 0;
    self->length = 0;
    self->turned = false;
    self->calm = false;
    self->turns = 0;
    self->turnTime = 0;
    self->changed = false;
    self->changes = 0;
}

/* The constructor for the two variables of the program: it goes over both sticks, whose constructors do nothing. */
void StickInput_construct_empty(StickInput *)
{
    s32 left = 1;
    while (left--) {
    }
}

}
