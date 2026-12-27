/* matching device: -fforce-addr to reproduce register allocation and scheduling */
#include "common.h"
#include "name_compare.h"

typedef struct {
    u128 name;
    f32 frame;
} Key;

typedef struct {
    u8 pad[0xFC];
    s32 index;
} Body;

struct MonkeyMotion {
    Body *body;
    f32 times[6];
    s32 count;
    f32 rate, inverse;
    MonkeyMotion(Body *, void *, f32);
};

extern "C" {
extern u128 D_00707810, D_00707820;
#ifdef VERSION_SCPS_15096
extern f32 game_pictureTime;
#endif
void *getMotionTable(void);
void *MotionTable_findProperty(void *, s32, u128);
s32 MotionTable_getEventCount(void *, s32);
s32 MotionTable_getEvent(void *, s32, s32, Key **, s32 *);
s32 Puppet_setMotion(Body *, void *, s32, s32, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, s32, s32);
void Puppet_setRate(Body *, u32, f32);
f32 atoff(const char *);
}

MonkeyMotion::MonkeyMotion(Body *body, void *name, f32 rate)
{
#ifdef VERSION_SCPS_15096
    /* The older version takes the current frame time. */
    f32 frameTime = game_pictureTime;
#else
    const f32 frameTime = 1.0f / 59.94f;
#endif
    Key *key;
    s32 extra;
    this->body = body;
    this->count = 0;
    /* matching device: keep the animation set through the key loop */
    register void *anims asm("s3") = getMotionTable();
    asm("" : "+r"(anims));
    Body *model = this->body;
    if (Puppet_setMotion(model, name, 1, 0, 0.0f))
        Puppet_applyMotions(model);
    Puppet_getMotionLength(model, 0, 0);
    /* matching device: retain the output address over the parameter lookup */
    register f32 *out asm("s0") = &this->rate;
    asm("" : "+r"(out));
    /* matching device: keep the base pointer across the name load */
    register Body *source asm("t7") = this->body;
    u128 keyName = D_00707810;
    asm("" : "+r"(keyName));
    s32 index = source->index;
    const char *value = (const char *)MotionTable_findProperty(anims, index, keyName);
    f32 speed = value ? atoff(value) * rate : rate;
    *out = speed;
    if (this->rate != 1.0f)
        Puppet_setRate(this->body, 0, this->rate);
    this->inverse = 1.0f / this->rate;
    s32 total = MotionTable_getEventCount(anims, index);
    s32 i;
    for (i = 0; i < total; ++i) {
        MotionTable_getEvent(anims, index, i, &key, &extra);
        if (sameName(key->name, D_00707820)) {
            this->times[this->count++] = key->frame * frameTime;
            if (this->count == 6)
                return;
        }
    }
}
