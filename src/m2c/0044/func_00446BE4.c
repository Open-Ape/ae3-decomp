/* The controller, panel and step fields are inferred. */
#include "common.h"
#include "m2c_macros.h"

typedef struct Entry Entry;
typedef struct Key { s128 a, b; } Key;
void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104434(void *, s32);
void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);
s32 boss_Cutin_create(void *, u8, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010EFE0(u8 *, const char *);
s32 func_0010F56C(s32, void *, const void *);
Entry *entities_find_0020B130(const Key *);
void func_0044809C(void *);
void func_00448D58(void *);
s32 func_004496A8(void *);
void boss_Dinamite_construct(void *);
extern _Bool D_006A3240;
extern char D_006B8380[];
extern char D_006B8408[];
extern char D_006B8438[];
extern M2C_UNK D_006B93C0;
extern M2C_UNK D_006B93D0;
extern s32 D_0072C6BC;

/* The controller starts at zero in Japan. The later parts also
 * lose 0x20 bytes before the extra models. */
#ifdef VERSION_SCPS_15096
#define PART(offset) (self + ((offset) < 0x210 ? (offset) - 0x10 : (offset) - 0x30))
#else
#define PART(offset) (self + (offset))
#endif
#define BOSS_FIELD(type, offset) M2C_FIELD(PART(offset), type, 0)

void func_00446BE4(void *self)
{
    u8 scratch[0x60] __attribute__((aligned(16)));
    s32 next;
    s32 count;
    s32 remaining;
    s32 step;
    void *controller;
    void *clock;
    void *panel;
    void *created;
    Entry *entry;
    void *timer;
    step = -1;
    if (!BOSS_FIELD(u8 *, 0x88) && !(BOSS_FIELD(f32 *, 0x7C) > 0.0f)) {
        step = BOSS_FIELD(s32 *, 0x70);
    }
    switch (step) {
    case 0:
        timer = PART(0x10);
        BOSS_FIELD(f32 *, 0x2144) = (f32) (BOSS_FIELD(f32 *, 0x1D5C));
        panel = PART(0x1CE0);
        BOSS_FIELD(f32 *, 0x2168) = 2.0f;
        func_0010EFE0(BOSS_FIELD(u8 **, 0xF0), D_006B8408);
        func_0010EFE0(BOSS_FIELD(u8 **, 0x210), D_006B8408);
        func_0010EFE0(BOSS_FIELD(u8 **, 0x214), D_006B8408);
        func_00104470(timer, 1);
        BOSS_FIELD(_Bool *, 0x88) = 1U;
        BOSS_FIELD(s32 *, 0x84) = 0;
        func_0010A744(panel, 1);
        func_0010A73C(panel, 1);
        count = D_0072C6BC + 1;
        D_0072C6BC = count;
        if (count == 3) {
            D_0072C6BC = 0;
            D_006A3240 = 1;
            boss_Cutin_create(&D_006B93C0, 1, 1.5f);
            func_0010CD64(PART(0x1440), 1.8f);
            BOSS_FIELD(s32 *, 0x2164) = count;
            BOSS_FIELD(f32 *, 0x8C) = 4.0f;
        } else {
            D_006A3240 = 0;
        }

        /* Fall through. */
    case -1:
    default:
    update:
        func_0044809C(self);
        break;

    case 1:
        /* matching device: keep the three calls in each branch so the compiler can merge the tail. */
        if (func_004496A8(self) == 3) {
            func_0010EFE0(BOSS_FIELD(u8 **, 0xF0), D_006B8438);
            func_0010EFE0(BOSS_FIELD(u8 **, 0x210), D_006B8438);
            func_0010EFE0(BOSS_FIELD(u8 **, 0x214), D_006B8438);
        } else {
            func_0010EFE0(BOSS_FIELD(u8 **, 0xF0), D_006B8380);
            func_0010EFE0(BOSS_FIELD(u8 **, 0x210), D_006B8380);
            func_0010EFE0(BOSS_FIELD(u8 **, 0x214), D_006B8380);
        }
        created = _Znwj(0x5C0);
        boss_Dinamite_construct(created);
        BOSS_FIELD(s128 *, 0x220) = (s128) (M2C_FIELD(created, s128 *, 0x10));
        M2C_FIELD(created, _Bool *, 0x1E0) = (_Bool) D_006A3240;
        BOSS_FIELD(s128 *, 0x230) = (s128) (M2C_FIELD(created, s128 *, 0x20));
        func_00104470(PART(0x10), 1);
        goto update;

    case 2:
        *(Key *)scratch = *(Key *)(PART(0x220));
        entry = entities_find_0020B130((Key *)scratch);
        if (entry != 0) {
            func_0010F56C((s32)(scratch + 0x20), BOSS_FIELD(void **, 0xF0), &D_006B93D0);
            s128 pos = M2C_FIELD(scratch, s128 *, 0x50);
            M2C_FIELD(entry, s32 *, 0x154) = 0;
            M2C_FIELD(entry, s128 *, 0xF0) = pos;
            M2C_FIELD(entry, s128 *, 0x140) = pos;
        }
        clock = PART(0x10);
        if (func_001044B8(clock, 1) > 1.5f) {
            func_00104470(clock, 1);
        }
        goto update;

    case 3:
        *(Key *)scratch = *(Key *)(PART(0x220));
        if (entities_find_0020B130((Key *)scratch) != 0) {
            func_00448D58(self);
            func_0010CD14(PART(0x1240));
        }
        func_00104470(PART(0x10), 1);
        BOSS_FIELD(s32 *, 0x84) = 0;
        BOSS_FIELD(_Bool *, 0x88) = 1U;
        goto update;

    case 4:
        remaining = (BOSS_FIELD(s32 *, 0x2164)) - 1;
        BOSS_FIELD(s32 *, 0x2164) = remaining;
        if (remaining > 0) {
            func_00104434(PART(0x10), 1);
            goto update;
        }
        D_006A3240 = 0;
        s32 current = BOSS_FIELD(s32 *, 0x68);
        next = BOSS_FIELD(s32 *, 0x2160);
        controller = PART(0x10);
        if (next == current) {
            func_001043E8(controller, 3, 1);
        } else {
            func_001043E8(controller, next, 1);
            goto update;
        }
        break;
    }
}
