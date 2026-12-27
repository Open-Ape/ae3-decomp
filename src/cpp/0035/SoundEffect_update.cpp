#include "common.h"
#include "name_compare.h"

typedef float v4sf __attribute__((vector_size(16)));

static inline s32 Eq128(const u128 &a, u128 b)
{
    return sameName(a, b);
}

struct Name {
    u128 a, b;
    bool IsZero() const { return Eq128(a, 0) && Eq128(b, 0); }
    bool IsValid() const { return !IsZero(); }
};

struct Obj {
    v4sf q30pad[3];
    v4sf q30;
};

struct Snd {
    s32 i0, i4, i8;
    u8 bC;
    u128 q10;
    u8 b20;
    s32 i24;
    Name n30;
    s32 pad50;
    u8 b54;
    s32 pad58;
    u8 b5C;
    s32 i60, i64, i68, i6C;
    u8 b70;
    s32 i74;
    u8 b78, b79;
    s32 i7C;
    u8 b80;
    s32 i84, i88;
    s32 pad8C, i90, pad94, pad98, pad9C;
    Name nA0;
    s32 iC0;
    u8 bC4;
};

extern "C" {
extern s32 D_00647A60;
s32 sh_isValid(s32) throw();
s32 DIntr() throw();
s32 sdpr2_stop(s32, s32) throw();
s32 EIntr() throw();
Obj *entities_find(const Name *) throw();
void SoundEffect_setPosition(Snd *, v4sf) throw();
s32 sound_getDirectionAngle(u128) throw();
s32 sdpr2_play(s32, s32, s32, s32, s32, s32, s32) throw();
s32 sdpr2_stopModule(s32, s32) throw();
s32 soundFilter_isLaserSound(Name) throw();
s32 soundFilter_takeSoundStop(Name) throw();
s32 soundFilter_takeActorStop(Name) throw();
void SoundEffect_setVolume(Snd *, s32) throw();
void SoundEffect_stop(Snd *, s32) throw();
void SoundEffect_setFinished(Snd *) throw();
s32 SoundEffect_isPlaying(Snd *) throw();
void SoundEffect_updateVolumeAndAngle(Snd *) throw();
}


/* Moves one sound effect on by a frame: follows its object, goes silent out of range, comes back in range, and ends. */
extern "C" void SoundEffect_update(Snd *p)
{
    p->i60++;
    p->i74++;
    if (p->bC == 0) {
        sh_isValid(p->i68);
    }
    if (p->i88 == 0 && p->i60 >= 60) {
        p->i88 = 1;
    }
    if (p->bC == 1) {
        s32 s1 = p->i88;
        if (s1 == 1) {
            s32 intr = DIntr();
            if (p->b78) {
                sdpr2_stop(p->i6C, p->b79);
            } else if (!p->b80 && p->i7C <= 0 && !p->b5C) {
                p->b80 = s1;
                p->i84 = 0;
                sdpr2_stop(p->i6C, 0);
            }
            if (intr) {
                EIntr();
            }
        }
        if (p->nA0.IsValid() && D_00647A60 == p->iC0) {
            Obj *o = entities_find(&p->nA0);
            if (o) {
                SoundEffect_setPosition(p, o->q30);
            }
        }
    }
    if (p->b80) {
        if (p->i7C > 0 || p->b5C) {
            s32 n = p->i24;
            if (p->b5C && n < 2) {
                n = 1;
            }
            p->i6C = sdpr2_play(1, p->i0, p->i4, p->i8, n, sound_getDirectionAngle(p->q10), 0x40);
            if (p->i6C == -1) {
                sdpr2_stopModule(1, 0);
            } else {
                p->b80 = 0;
            }
        }
        if (p->i7C <= 0 && soundFilter_isLaserSound(p->n30)) {
            goto stop;
        }
    }
    if (p->bC == 0) {
        SoundEffect_setVolume(p, p->i64);
        if (!sh_isValid(p->i68)) {
            goto stop;
        }
        if (p->b20 && p->i74 >= 2) {
            SoundEffect_stop(p, 1);
        }
        if (p->bC4) {
            SoundEffect_stop(p, 1);
            goto stop;
        }
    } else {
        if (p->b20 && p->i74 >= 2) {
            goto release;
        }
        if (!SoundEffect_isPlaying(p)) {
            goto stop;
        }
        SoundEffect_updateVolumeAndAngle(p);
        if (p->bC4) {
        release:
            sdpr2_stop(p->i6C, p->b79);
            goto stop;
        }
    }
    if (!soundFilter_takeSoundStop(p->n30)) {
        if (!soundFilter_takeActorStop(p->nA0)) {
            return;
        }
    }
    SoundEffect_stop(p, 1);
    return;
stop:
    SoundEffect_setFinished(p);
}
