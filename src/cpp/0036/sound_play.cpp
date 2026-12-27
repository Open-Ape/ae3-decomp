#include "common.h"

struct Name { u128 a, b; };

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct String {
    char *p;
    Rep *rep() const { return (Rep *)p - 1; }
    bool empty() const { return rep()->length == 0; }
} __attribute__((aligned(16)));

extern "C" {
void string_constructWithCString(String *s, const char *str, Alloc *a);
void string_Rep_M_dispose(Rep *r, Alloc *a);
void allocator_destruct_Char(Alloc *a);
void allocator_destruct_base_Char(String *s);
s32 soundFilter_isAllMuted(const Name &n);
s32 soundFilter_wasJustPlayed(Name n);
s32 SHandle_none(void);
s32 soundFilter_remember(Name n);
s32 sound_isPlayerVoiceName(const String &s);
s32 sound_playPlayerVoice(const Name &n);
s32 SoundEffectManager_play(s32 a, Name n);
extern s32 D_00697D4C;
}

static inline void destroy(String *s, Alloc *a)
{
    string_Rep_M_dispose(s->rep(), a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

/* Starts a sound effect by its name, without a place in the world, and returns its handle; voices of the player get
 * the right character. */
extern "C" s32 sound_play(const Name &n)
{
    if (soundFilter_isAllMuted(n) || soundFilter_wasJustPlayed(n)) {
        return SHandle_none();
    }
    soundFilter_remember(n);
    String s;
    Alloc a;
    string_constructWithCString(&s, (const char *)&n, &a);
    if (s.empty()) {
        destroy(&s, &a);
        return 0;
    }
    s32 r;
    if (sound_isPlayerVoiceName(s)) {
        r = sound_playPlayerVoice(n);
    } else {
        r = SoundEffectManager_play(D_00697D4C, n);
    }
    destroy(&s, &a);
    return r;
}
