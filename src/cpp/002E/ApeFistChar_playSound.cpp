#include "common.h"

struct Name { u128 lo, hi; };

struct Arena {
    u8 pad0[0x40];
    s32 character;
};

struct Actor {
    u8 pad0[0x2C0];
    Arena *arena;
    u8 pad2C4[0x2D2C - 0x2C4];
    s32 voice;
};

extern "C" {
extern const char D_00701A10[], D_00701A18[], D_00701A20[], D_00701A28[], D_00701A38[], D_00701A50[];
extern const char D_00701A68[], D_00701A78[], D_00701A88[], D_00701A98[], D_00701AA8[], D_00701AB8[];
extern const char D_00701AC8[], D_00701AE0[], D_00701AF8[], D_00701B08[], D_00701B20[], D_00701B38[];
extern const char D_00701B50[], D_00701B68[], D_00701B80[], D_00701B90[], D_00701BA8[], D_00701BB8[];
extern const char D_00701BD0[], D_00701BE8[];
void Octaword_fromText(Name *, const char *);
s32 sound_play(const Name &);
s32 sound_playUnfiltered(const Name &);
}

struct Cue : Name {
    Cue() {}
    Cue(const char *text) { Octaword_fromText(this, text); }
};

/* Plays one of 18 sounds of a fighter (cries, blocks, hits, attacks, landing on the ground of the arena), returns its
 * handle and remembers the number for the replay. */
extern "C" s32 ApeFistChar_playSound(Actor *self, s32 voice)
{
    s32 result = 0;
    Cue cue;
    switch (voice) {
    case 1:
        result = sound_play(Cue(D_00701A10));
        break;
    case 2:
        Octaword_fromText(&cue, D_00701A18);
        result = sound_play(cue);
        break;
    case 3:
        Octaword_fromText(&cue, D_00701A20);
        result = sound_play(cue);
        break;
    case 4:
    case 5:
        Octaword_fromText(&cue, D_00701A28);
        result = sound_playUnfiltered(cue);
        break;
    case 6:
        sound_play(Cue(D_00701A38));
        Octaword_fromText(&cue, D_00701A50);
        result = sound_playUnfiltered(cue);
        break;
    case 7:
        Octaword_fromText(&cue, D_00701A68);
        result = sound_playUnfiltered(cue);
        break;
    case 8:
        Octaword_fromText(&cue, D_00701A78);
        result = sound_playUnfiltered(cue);
        break;
    case 9:
        Octaword_fromText(&cue, D_00701A88);
        result = sound_playUnfiltered(cue);
        break;
    case 10:
        Octaword_fromText(&cue, D_00701A98);
        result = sound_playUnfiltered(cue);
        break;
    case 11:
        Octaword_fromText(&cue, D_00701AA8);
        result = sound_playUnfiltered(cue);
        break;
    case 12:
        Octaword_fromText(&cue, D_00701AB8);
        result = sound_playUnfiltered(cue);
        break;
    case 13:
        Octaword_fromText(&cue, D_00701AC8);
        result = sound_playUnfiltered(cue);
        break;
    case 14:
        Octaword_fromText(&cue, D_00701AE0);
        result = sound_playUnfiltered(cue);
        break;
    case 15:
        Octaword_fromText(&cue, D_00701AF8);
        result = sound_playUnfiltered(cue);
        break;
    case 16: {
        Cue cues[] = {D_00701B08, D_00701B20, D_00701B38, D_00701B50, D_00701B68};
        result = sound_play(cues[self->arena->character]);
        break;
    }
    case 17: {
        Cue cues[] = {D_00701B80, D_00701B90, D_00701BA8, D_00701BB8, D_00701BD0};
        result = sound_play(cues[self->arena->character]);
        break;
    }
    case 18:
        Octaword_fromText(&cue, D_00701BE8);
        result = sound_playUnfiltered(cue);
        break;
    }
    self->voice = voice;
    return result;
}
