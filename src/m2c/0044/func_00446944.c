/* Step, panel and animation fields are inferred from the calls. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104434(void *, s32);
void func_00104470(void *, s32);
void func_0010A73C(char *, s32);
void func_0010A744(char *, s32);
void func_0010CD14(void **);
void func_0010D080(void *, s128);
void func_0010EFE0(u8 *, const char *);
s32 func_0010F56C(s32, void *, const void *);
void func_0044809C(void *);
void func_00448BD0(void *);
s32 func_004496A8(void *);
extern const char *D_0062FED0;
extern const char *D_0062FED4;
extern const char *D_0062FED8;
extern const char *D_0062FEDC;
extern M2C_UNK D_006B9380;

/* The controller starts at zero in Japan. The later parts also
 * lose 0x20 bytes before the extra models. */
#ifdef VERSION_SCPS_15096
#define PART(offset) (self + ((offset) < 0x210 ? (offset) - 0x10 : (offset) - 0x30))
#else
#define PART(offset) (self + (offset))
#endif
#define BOSS_FIELD(type, offset) M2C_FIELD(PART(offset), type, 0)

void func_00446944(void *self)
{
    const char *names[4];
    s128 matrix[4];
    const char *name;
    const char *other;
    void *timer;
    char *panel;
    void *controller;
    void *effect;
    u8 *part;
    s32 current;
    s32 state;
    s32 id;
    s32 count;
    f32 delay;
    s32 step = -1;

    if (!BOSS_FIELD(u8 *, 0x88) && !(BOSS_FIELD(f32 *, 0x7C) > 0.0f)) {
        step = BOSS_FIELD(s32 *, 0x70);
    }
    switch (step) {
    case 0:
        func_00104470(PART(0x10), 1);
        panel = PART(0x1CE0);
        names[0] = D_0062FED8;
        names[1] = D_0062FED0;
        names[2] = D_0062FED4;
        names[3] = D_0062FEDC;
        name = names[func_004496A8(self)];
        func_0010EFE0(BOSS_FIELD(u8 **, 0xF0), name);
        func_0010EFE0(BOSS_FIELD(u8 **, 0x210), name);
        BOSS_FIELD(f32 *, 0x7C) = 0.6f;
        func_0010A744(panel, 1);
        /* matching device: preserve the instruction order for the panel update. */
        __asm__("" ::: "memory");
        func_0010A73C(panel, 1);
        /* Fall through. */
    case -1:
    default:
    update:
        func_0044809C(self);
        break;

    case 1:
        func_00448BD0(self);
        func_00104470(PART(0x10), 1);
        delay = 1.0f;
    set_delay:
        BOSS_FIELD(f32 *, 0x7C) = delay;
        goto update;

    case 2:
        func_0010F56C((s32)matrix, BOSS_FIELD(void **, 0x210), &D_006B9380);
        effect = PART(0xC70);
        func_0010D080(effect, matrix[3]);
        func_0010CD14(effect);
        func_0010CD14(PART(0x18C0));
        s32 previous = BOSS_FIELD(s32 *, 0x68);
        id = BOSS_FIELD(s32 *, 0x2160);
        controller = PART(0x10);
        if (id != previous) {
            count = BOSS_FIELD(s32 *, 0x2164) - 1;
            BOSS_FIELD(s32 *, 0x2164) = count;
            if (count <= 0) {
                func_00104434(controller, 4);
                BOSS_FIELD(s32 *, 0x84) = 0;
                BOSS_FIELD(_Bool *, 0x88) = 1;
            } else {
                func_00104434(controller, 3);
            }
            goto update;
        }
    reset:
        func_001043E8(controller, 3, 1);
        break;

    case 3:
        names[0] = D_0062FED8;
        names[1] = D_0062FED0;
        names[2] = D_0062FED4;
        names[3] = D_0062FEDC;
        timer = PART(0x10);
        other = names[func_004496A8(self)];
        part = BOSS_FIELD(u8 **, 0xF0);
        M2C_FIELD(part, f32 *, 0x114) = 0.25f;
        M2C_FIELD(BOSS_FIELD(u8 **, 0x210), f32 *, 0x114) = 0.25f;
        func_0010EFE0(part, other);
        func_0010EFE0(BOSS_FIELD(u8 **, 0x210), other);
        M2C_FIELD(BOSS_FIELD(u8 **, 0xF0), f32 *, 0x114) = 0.083333f;
        M2C_FIELD(BOSS_FIELD(u8 **, 0x210), f32 *, 0x114) = 0.083333f;
        func_00104434(timer, 1);
        delay = 0.5f;
        goto set_delay;

    case 4:
        current = BOSS_FIELD(s32 *, 0x68);
        state = BOSS_FIELD(s32 *, 0x2160);
        controller = PART(0x10);
        if (state == current) {
            goto reset;
        }
        func_001043E8(controller, state, 1);
        goto update;
    }
}
