#include "common.h"

typedef unsigned int size_t;

struct Name {
    char s[32];
} __attribute__((aligned(16)));

struct Range {
    bool on;
    f32 lo;
    f32 hi;
    s32 off;
    Range() {
        on = true;
        lo = 20.0f;
        hi = 500.0f;
        off = 0;
    }
};

struct Owner {
    s32 list[3];
    s32 pad[3];
    s32 bank;
};

struct Self {
    Owner *owner;
};

struct Elem {
    Name name;
    u8 pad20[0x40];
    f32 hi;
    f32 lo;
    s32 off;
    s32 bank;
    s32 pad70;
    s32 request;
};

struct Desc {
    s32 a, b, c;
    bool positional;
    u128 position;
    bool x20;
    s32 volume;
    Name name;
    Range *range;
    bool force;
    f32 pitch;
    u8 loop;
    u8 pad60[0x20];
};

struct Obj;

extern "C" {
extern Self *D_00697D4C;
extern s32 D_00697F90;
extern const char D_00713AF8[], D_00713B38[], D_00713B68[], D_00713BA0[];
void *_Znwj(size_t);
s32 soundFilter_isForced(const Name *n) throw();
s32 soundEffect_isNameRejected(const Name *n) throw();
s32 soundFilter_isDemoMuted(const Name *n) throw();
s32 soundFilter_isBlockedAtStart(const Name *n) throw();
s32 soundFilter_isDemoSound(const Name *n) throw();
bool soundFilter_isLaserSound(const Name *n) throw();
s32 SoundEffectManager_play(Self *self, const Name &k) throw();
Name mgsVoices_getName(const Name &n) throw();
Elem *SoundEffectManager_findRow(Self *self, const Name *n) throw();
s32 sound_getVolumeAt(Range *r, u128 pos) throw();
s32 SoundResource_getVabId(s32 a) throw();
Desc SoundEffectParams_construct(s32 a, s32 b, s32 c, Name n) throw();
void SoundEffect_construct(Obj *o, const Desc &d) throw();
s32 SHandle_create(Obj *o) throw();
s32 SHandle_isAlive(s32 h) throw();
s32 SHandle_h2p(s32 h) throw();
void vector_pushBack_SoundHandle(Owner *list, const s32 &h) throw();
void ScrollConsole_print(s32 a, const char *fmt, ...) throw();
void SoundEffectManager_playVibration(Self *self, Name n, s32 c) throw();
}

/* Starts a sound effect at a point of the stage, as loud as its distance allows, and returns its handle; too far away
 * usually means no sound. */
extern "C" s32 SoundEffectManager_playAt(Self *self, Name name, u128 pos, Range *range, bool x20, bool force, f32 pitch) {
    s32 loop = soundFilter_isForced(&name);
    if (!loop) {
        if (soundEffect_isNameRejected(&name))
            return 0;
        if (soundFilter_isDemoMuted(&name))
            return 0;
        if (soundFilter_isBlockedAtStart(&name))
            return 0;
    }
    if (soundFilter_isDemoSound(&name))
        return SoundEffectManager_play(D_00697D4C, name);
    Name alt = mgsVoices_getName(name);
    Elem *e;
    if (SoundEffectManager_findRow(self, &alt))
        e = SoundEffectManager_findRow(self, &alt);
    else
        e = SoundEffectManager_findRow(self, &name);
    Range own;
    if (!range && e) {
        range = &own;
        own.lo = e->lo;
        own.off = e->off;
        own.hi = e->hi;
    }
    s32 volume = sound_getVolumeAt(range, pos);
    if (!force && volume <= 0) {
        bool drop = false;
        if (loop) {
            ScrollConsole_print(SHandle_h2p(D_00697F90), D_00713AF8, &name);
        } else {
            drop = true;
            ScrollConsole_print(SHandle_h2p(D_00697F90), D_00713BA0, &name);
        }
        if (drop)
            return 0;
    }
    if (volume <= 0 && soundFilter_isLaserSound(&name))
        return 0;
    if (e) {
        Desc d = SoundEffectParams_construct(SoundResource_getVabId(self->owner->bank), e->bank, e->request, e->name);
        d.range = range;
        d.x20 = x20;
        d.volume = volume;
        d.loop = loop;
        if (d.loop && d.volume < 2)
            d.volume = 1;
        d.position = pos;
        d.positional = true;
        d.pitch = pitch;
        d.force = force;
        Obj *o = (Obj *)_Znwj(0xD0);
        SoundEffect_construct(o, d);
        s32 h = SHandle_create(o);
        if ((u8)SHandle_isAlive(h))
            vector_pushBack_SoundHandle(self->owner, h);
        ScrollConsole_print(SHandle_h2p(D_00697F90), D_00713B38, e, e->bank, e->request, volume);
        SoundEffectManager_playVibration(self, e->name, volume);
        return h;
    }
    ScrollConsole_print(SHandle_h2p(D_00697F90), D_00713B68, &name);
    return 0;
}
