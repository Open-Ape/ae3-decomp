#include "common.h"

/* Layout inferred from the vibration pulses, repeat timer and frame updates. */
struct WarningMeter {
    s32 group;
    f32 frameEnd, load, alpha;
    s32 pad10[3];
    f32 frame;
    bool shown;
    s32 elapsed, pulses;
};

struct Name { s128 lo, hi; };
struct Mode { virtual s32 kind(); };
struct Owner {
    virtual void slot0();
    virtual void slot1();
    virtual Mode *find(s128);
};

extern "C" {
extern f32 D_00635484;
extern u8 D_006354F6;
extern s128 D_006F6F60;
extern const Name D_006F7120, D_006F7140;
Owner *func_00221644();
void *func_00498A38(s32);
void func_0038D0A8(void *, s32, f32, f32, f32, f32);
s32 func_00362178(const Name &);
}

extern "C" void func_002B1258(WarningMeter *self)
{
    bool hidden = false;
    Owner *owner = func_00221644();
    if (owner)
        hidden = owner->find(D_006F6F60)->kind() == 15;
    if (self->shown) {
        if (hidden) {
            self->pulses = 0;
        } else if (self->load >= 0.75f) {
            if (self->elapsed >= (s32)D_00635484 / 2) {
                self->elapsed = 0;
                if (!D_006354F6) {
                    Name cue = D_006F7120;
                    func_00362178(cue);
                    self->pulses = 1;
                }
            }
        } else if (self->load >= 0.5f) {
            if (self->elapsed >= (s32)D_00635484) {
                self->elapsed = 0;
                if (!D_006354F6) {
                    Name cue = D_006F7140;
                    func_00362178(cue);
                    self->pulses = 1;
                }
            }
        }
        if (self->pulses > 0) {
            func_0038D0A8(func_00498A38(0), 1, 0.46875f, 0.234375f, 0.125f, 0.5f);
            self->pulses--;
        }
        self->elapsed++;
        if (self->alpha >= 1.0f - 0.08f)
            self->alpha = 1.0f;
        else
            self->alpha += 0.08f;
    } else {
        self->pulses = 0;
        if (self->alpha <= 0.08f)
            self->alpha = 0.0f;
        else
            self->alpha -= 0.08f;
    }
    if (self->frame >= self->frameEnd - 1.0f)
        self->frame = 0.0f;
    else
        self->frame += 1.0f;
}
