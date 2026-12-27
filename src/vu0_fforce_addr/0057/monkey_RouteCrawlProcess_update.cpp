/* matching device: -fforce-addr schedules the Name copy around the argument loads. */
#include "common.h"
#include "m2c_macros.h"

struct Name {
    s128 a, b;
};

extern "C" {
s32 *getMotionTable(void);
s32 MotionTable_find(s32 *, s32);
void I3dMotionHandle_construct(void ***, s32);
void Puppet_setPosition(void *, s128 *);
void Puppet_turnTo(void *, s128);
void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, const Name &, s32, s32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);
void monkeyBody_findTriangle(void *, s32);
extern f32 game_pictureTime;
extern Name D_00708650;
extern Name D_00708670;
extern Name D_00708690;
}

typedef float Vec __attribute__((vector_size(16)));

/* Moves the monkey in a straight line to the point while the two motions for a hole play, and puts it exactly there at
 * the end. */
extern "C" s32 monkey_RouteCrawlProcess_update(void *self)
{
    Name name;
    void **clip;
    s128 position;
    f32 elapsed;
    f32 t;
    f32 firstDuration;
    f32 previous;
    s32 handle;
    s32 result;
    void *owner;
    void *actor;

    previous = M2C_FIELD(self, f32 *, 0x30);
    owner = M2C_FIELD(self, void **, 4);
    actor = M2C_FIELD(owner, void **, 0x14);
    if (previous < 0.0f) {
        name = D_00708650;
        handle = MotionTable_find(getMotionTable(), (s32)&name);
        name = D_00708670;
        if (Puppet_setMotion(actor, name, 0, 0, 0.0f) != 0) {
            Puppet_applyMotions(actor);
        }
        M2C_FIELD(self, f32 *, 0x34) = (f32) (Puppet_getMotionLength(actor, 0, 0) - game_pictureTime);
        I3dMotionHandle_construct(&clip, handle);
        M2C_FIELD(self, f32 *, 0x38) = (f32) (M2C_FIELD(*clip, f32 (**)(void **), 0x18)(clip) - game_pictureTime);
        if (clip != NULL) {
            M2C_FIELD(*clip, void (**)(void **), 4)(clip);
        }
        result = 0;
        M2C_FIELD(self, s128 *, 0x10) = (s128) M2C_FIELD(actor, s128 *, 0x40);
        M2C_FIELD(self, f32 *, 0x30) = 0.0f;
        M2C_FIELD(self, s128 *, 0x20) = (s128) M2C_FIELD(M2C_FIELD(self, void **, 8), s128 *, 0x20);
    } else {
        firstDuration = M2C_FIELD(self, f32 *, 0x34);
        elapsed = previous + game_pictureTime;
        M2C_FIELD(self, f32 *, 0x30) = elapsed;
        if (elapsed < (firstDuration + M2C_FIELD(self, f32 *, 0x38))) {
            if (firstDuration <= elapsed) {
                name = D_00708690;
                if (Puppet_setMotion(actor, name, 0, 0, 0.0f) != 0) {
                    Puppet_applyMotions(actor);
                }
                Puppet_getMotionLength(actor, 0, 0);
            }
            t = M2C_FIELD(self, f32 *, 0x30) / (M2C_FIELD(self, f32 *, 0x34) + M2C_FIELD(self, f32 *, 0x38));
            Vec from = M2C_FIELD(self, Vec *, 0x10);
            Vec to = M2C_FIELD(self, Vec *, 0x20);
            Vec a = __builtin_mips5900_vmulf(15, from, 1.0f - t, from);
            Vec b = __builtin_mips5900_vmulf(15, to, t, to);
            position = (s128)__builtin_mips5900_vadd(15, a, b, a);
            Puppet_setPosition(actor, &position);
            Vec end = M2C_FIELD(self, Vec *, 0x20);
            Vec start = M2C_FIELD(self, Vec *, 0x10);
            Puppet_turnTo(actor, (s128)__builtin_mips5900_vsub(15, end, start, end));
            result = 0;
        } else {
            Puppet_setPosition(actor, (s128 *)((u8 *)self + 0x20));
            monkeyBody_findTriangle(owner, 0);
            result = 2;
        }
    }
    return result;
}
