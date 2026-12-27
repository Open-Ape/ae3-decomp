#include "game/entity/MatTriggerEntity.h"

struct Name { s128 a, b; };
struct Model {
    u8 pad[0xFC];
    void *handle;
};

struct Callback {
    void (**vtable)(Callback *, s32);
};

extern "C" {
extern f32 game_pictureTime;
extern const Name D_00719750, D_00719770;
extern const char D_00719790[], D_00719798[], D_007197A0[];
void Animator_setMotionByName(void *, const Name *);
void Animator_setFirstTime(void *, f32);
f32 Animator_getLength(void *, s32);
void luaParam_setNamespaceFromEntity(MatTriggerEntity *);
/* The first argument is the storage for the returned name. */
void luaParam_getNameOrGivenName(Name *, const char *, const Name &);
void playSoundIfNamed(const Name &);
s32 MessagePipe_takeText(void *, const char *);
}

static inline void SetSwitch(MatTriggerEntity *self, s32 active)
{
    self->animationTime = 0.0f;
    ((Callback *)&self->trigger)->vtable[0]((Callback *)&self->trigger, active);
    self->side = active + 1;
    self->time = 0.0f;
}

extern "C" void MatTriggerEntity_update(MatTriggerEntity *self)
{
    void *handle = ((Model *)self->model)->handle;
    self->time += game_pictureTime;
    if (++self->updates <= 10)
        return;

    s32 state = self->side;
    /* matching device: read the state before building the empty key. */
    while (0) {}
    Name key;
    s128 zero = 0;
    /* matching device: materialize the first case value before storing the key. */
    asm("" : "+r"(zero) : "r"(1));
    key.b = zero;
    key.a = zero;
    Name onSound, fallback, offSound, autoSound;
    switch (state) {
    case 1:
        key = (Name &)self->animationOff;
        if (self->touched == 1 && self->time > 0.2f) {
            key = (Name &)self->animationOn;
            SetSwitch(self, 1);
            if (self->updates > 30) {
                luaParam_setNamespaceFromEntity(self);
                fallback = D_00719750;
                luaParam_getNameOrGivenName(&onSound, D_007197A0, fallback);
                playSoundIfNamed(onSound);
            }
        }
        break;
    case 2:
        key = (Name &)self->animationOn;
        if (self->time > 0.2f) {
            if (!self->once) {
                if (!self->touched) {
                    SetSwitch(self, 0);
                    if (self->updates > 30) {
                        luaParam_setNamespaceFromEntity(self);
                        fallback = D_00719770;
                        luaParam_getNameOrGivenName(&offSound, D_00719798, fallback);
                        playSoundIfNamed(offSound);
                    }
                    key = (Name &)self->animationOff;
                }
            } else if (MessagePipe_takeText(self->messages, D_00719790)) {
                SetSwitch(self, 0);
                if (self->updates > 30) {
                    luaParam_setNamespaceFromEntity(self);
                    fallback = D_00719770;
                    luaParam_getNameOrGivenName(&autoSound, D_00719798, fallback);
                    playSoundIfNamed(autoSound);
                }
                self->touches = 0;
                key = (Name &)self->animationOff;
            }
        }
        break;
    }
    Animator_setMotionByName(handle, &key);
    Animator_setFirstTime(handle, self->animationTime);
    f32 time = self->animationTime + game_pictureTime;
    self->animationTime = time <? Animator_getLength(handle, 0);
}
