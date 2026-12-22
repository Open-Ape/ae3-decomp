/* matching device: -fforce-addr for the address registers of the local clip record. */
/* Chooses the clip that follows the current one. The flags in the clip's option text select a backward or
   forward search for a named clip, a return to the start of the loop, or the next clip. */
#include "common.h"

struct Info {
    u32 flags;
    const char *onStart, *onEnd, *next;
    s32 count;
    f32 time, offset, rate, weight;
};

struct Clip {
    char name[32];
    char options[32];
};

struct SharedClip {
    const char *name, *options;
};

struct Slot {
    Clip *current, *next;
    SharedClip *sharedCurrent, *sharedNext;
    Info *info;
    u8 pad14[0x30];
    u8 shared;

    const char *Options(Clip *clip, SharedClip *common) const { return shared ? common->options : clip->options; }
};

extern "C" {
s32 func_00274AA0(const char *, const char *);
s32 func_0023DEC0(const char *, Info *);
}

extern "C" s32 func_002785B8(Slot *slot)
{
    Info *source = slot->info;
    u32 flags = source->flags;
    if (flags & 0x80) {
        Clip *clip = slot->current;
        SharedClip *shared = slot->sharedCurrent;
        Info info = *slot->info;
        for (;;) {
            const char *options = slot->Options(clip, shared);
            s32 found = func_00274AA0(slot->info->next, options);
            if (found || (info.flags & 2)) {
                slot->next = found ? clip : slot->current;
                slot->sharedNext = found ? shared : slot->sharedCurrent;
                return 0;
            }
            clip--;
            shared--;
            func_0023DEC0(slot->Options(clip, shared), &info);
        }
    }
    if (flags & 0x40) {
        Clip *clip = slot->current;
        SharedClip *shared = slot->sharedCurrent;
        Info info = *slot->info;
        for (;;) {
            const char *options = slot->Options(clip, shared);
            s32 found = func_00274AA0(slot->info->next, options);
            if (found || (info.flags & 4)) {
                slot->next = found ? clip : slot->current;
                slot->sharedNext = found ? shared : slot->sharedCurrent;
                return found && (info.flags & 4);
            }
            clip++;
            shared++;
            func_0023DEC0(slot->Options(clip, shared), &info);
        }
    }
    if (flags & 4) {
        Clip *clip = slot->current;
        SharedClip *shared = slot->sharedCurrent;
        Info info = *slot->info;
        while (!(info.flags & 2)) {
            clip--;
            shared--;
            func_0023DEC0(slot->Options(clip, shared), &info);
        }
        slot->next = clip;
        slot->sharedNext = shared;
        return 1;
    }
    slot->next = slot->current + 1;
    slot->sharedNext = slot->sharedCurrent + 1;
    return 1;
}
