#include "common.h"

typedef struct {
    u8 pad[0x1C];
    s32 remaining, index;
    f32 volume, interval, timer;
} SoundState;
typedef struct { const char *name; s32 field4; } SoundEntry;
typedef struct { u128 a, b; } Name;

extern f32 D_00635488;
extern SoundEntry D_00697240[];
extern s32 D_006975AC;
int func_00350970(void);
void func_0035AB88(Name *, const char *);
s32 func_00362178(const Name *);
s32 func_00362730(s32, s32);

void func_00349A38(SoundState *state)
{
    /* matching device: keep the Name temporary at offset 0x20 in the frame. */
    Name names[2];
    if (D_006975AC > 0)
        D_006975AC--;
    if (state->remaining > 0) {
        state->timer -= D_00635488;
        if (state->timer <= 0.0f) {
            Name *name = &names[1];
#ifdef VERSION_SCPS_15096
            func_0035AB88(name, D_00697240[func_00350970() * 49 + state->index].name);
#else
            func_0035AB88(name, D_00697240[func_00350970() * 50 + state->index].name);
#endif
            func_00362730(func_00362178(name), (s32)(state->volume * 127.0f));
            state->remaining--;
            state->volume *= 0.5f;
            state->timer = state->interval;
        }
    }
}
