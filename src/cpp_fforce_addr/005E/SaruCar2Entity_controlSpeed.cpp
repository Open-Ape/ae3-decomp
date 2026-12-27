/* matching device: -fforce-addr keeps both key halves relative to the actor. */
#include "m2c_ee_packed.h"
#include "name_compare.h"

static inline s32 equalFirst(s128 a, s128 b)
{
    u64 packed = equalWords(a, b);
    /* matching device: keep the first operand pair live until t7 receives the flag. */
    register s32 flag asm("t7");
    /* matching device: keep inversion and the final bit test together. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(packed), "r"(b));
    return flag;
}

struct Name {
    s128 lo, hi;
    bool matchesFirst(const Name &b) const
    {
        return equalFirst(lo, b.lo) && sameName(hi, b.hi);
    }
    bool operator==(const Name &b) const
    {
        return sameName(lo, b.lo) && sameName(hi, b.hi);
    }
};

struct Phase {
    s32 mode;
    f32 time;
};

/* Names inferred from the path parameter, state transitions and timing checks. */
struct Actor {
    u8 pad[0xE0];
    Name name;
    u8 pad100[0xAC];
    f32 position;
    u8 pad1B0[0x124];
    f32 distance;
    s32 state;
    f32 target;
    Phase *phase;
    u8 pad2E4[0x86C];
    f32 remaining;

    bool near() const { return distance < 154.0f; }
};

extern "C" {
extern Name D_00719BC0, D_00719BE0, D_00719C00, D_00719C20, D_00719C40;
extern Name D_00719C60, D_00719C80, D_00719CA0, D_00719CC0;
extern const char D_00719CE0[];
extern f32 game_pictureTime;
extern s32 D_0064991C;
f32 SaruCar2Entity_getStepAtPlayerSpeed(Actor *);
void SaruCar2Entity_setLampColor(Actor *, const Name &);
void luaParam_setNamespaceFromEntity(Actor *);
f32 luaParam_getNumber(const char *, f32);
f32 SaruCar2Entity_getPathTimeBetween(Actor *, f32, f32);
void SaruCar2Entity_approachStep(Actor *, f32, f32);
}

struct Work { Name first, second; };

static inline bool special(Actor *self, Work &w)
{
    w.first = D_00719C20;
    return self->name.matchesFirst(w.first) || (w.second = D_00719C40, self->name == w.second);
}

/* Sets the car's speed: it drives off when the player comes near its path and drops just below his speed when he is
 * close behind; the lamp shows the state. */
extern "C" void SaruCar2Entity_controlSpeed(Actor *self)
{
    Work w;
    f32 step = SaruCar2Entity_getStepAtPlayerSpeed(self);
    switch (self->state) {
    case 0:
        w.first = D_00719BC0;
        SaruCar2Entity_setLampColor(self, w.first);
        self->state = 1;
        break;
    case 1:
        w.first = D_00719BE0;
        SaruCar2Entity_setLampColor(self, w.first);
        if (self->near())
            self->state = 2;
        break;
    case 2: {
        luaParam_setNamespaceFromEntity(self);
        w.first = D_00719C00;
        SaruCar2Entity_setLampColor(self, w.first);
        f32 scale = luaParam_getNumber(D_00719CE0, 1.0f);
        if (!special(self, w))
            scale = scale >? 1.0f;
        f32 speed = scale * 0.0149999978f;
        SaruCar2Entity_approachStep(self, speed, speed * 0.049999997f);
        if (SaruCar2Entity_getPathTimeBetween(self, self->target, self->position) > 0.0f &&
            SaruCar2Entity_getPathTimeBetween(self, self->target, self->position) < 0.5f) {
            w.second = D_00719C60;
            SaruCar2Entity_setLampColor(self, w.second);
            self->state = 3;
            if (self->phase)
                delete self->phase;
            self->phase = new Phase;
            self->phase->time = 0.0f;
            self->phase->mode = 0;
        } else if (!self->near()) {
            self->state = 1;
        }
        break;
    }
    case 3:
        self->phase->time += game_pictureTime;
        if (self->remaining < 4.0f) {
            self->state = 2;
            break;
        }
        if (SaruCar2Entity_getPathTimeBetween(self, self->target, self->position) > 2.0f) {
            w.second = D_00719C80;
            SaruCar2Entity_setLampColor(self, w.second);
            self->state = 2;
            break;
        }
        switch (self->phase->mode) {
        case 0: {
            w.second = D_00719CA0;
            SaruCar2Entity_setLampColor(self, w.second);
            f32 factor = 0.98f;
            /* matching device: load the default factor before reading the mode. */
            asm volatile("" : "+f"(factor));
            if (D_0064991C == 6)
                factor = 0.88f;
            f32 speed = step * factor;
            SaruCar2Entity_approachStep(self, speed, speed * 0.049999997f);
            if (self->phase->time > 3.0f)
                self->phase->mode = 1;
            break;
        }
        case 1:
            w.second = D_00719CC0;
            SaruCar2Entity_setLampColor(self, w.second);
            SaruCar2Entity_approachStep(self, step * 0.8f, step * 0.0399999954f);
            if (self->phase->time > 5.0f)
                self->phase->mode = 0;
            break;
        }
        break;
    }
}
