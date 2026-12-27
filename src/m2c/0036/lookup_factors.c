#include "quadword_pair.h"

void *getGameValues(void);
void Octaword_fromText(void *, const void *);
f32 SoundConfig_getNumber(s32, const u8 *);
s32 Variables_getNumber(void *, const QuadwordPair *);
extern s32 D_006981A8;
extern const u8 D_00714DA0[];
extern const u8 D_00714DB8[];
extern const u8 D_00714DD0[];
extern const u8 D_00714DE8[];
extern const u8 D_00714E00[];
extern const u8 D_00714E10[];
extern const u8 D_00714E28[];
extern const u8 D_00714E40[];
extern const u8 D_00714E58[];
extern const u8 D_00714E70[];
extern const u8 D_00714E88[];

static inline __attribute__((always_inline)) f32 lookup_factor(const void *name)
{
    void *table = getGameValues();
    QuadwordPair key;
    union { s32 word; f32 value; } factor;

    Octaword_fromText(&key, name);
    factor.word = Variables_getNumber(table, &key);
    return factor.value;
}

/* Returns the volume for the sound of films and of streams of kind A, which follow the music option. */
f32 SoundConfig_scaleDemoStreamA(f32 value)
{
    value *= lookup_factor(D_00714DA0);
    value *= SoundConfig_getNumber(D_006981A8, D_00714DB8);
    return value;
}

/* Returns the volume for streams of film scenes of kind B, which follow the music option. */
f32 SoundConfig_scaleDemoStreamB(f32 value)
{
    value *= SoundConfig_getNumber(D_006981A8, D_00714DD0);
    value *= lookup_factor(D_00714DA0);
    return value;
}

/* Returns the volume for streams of film scenes of kind C, which follow the option for sound effects. */
f32 SoundConfig_scaleDemoStreamC(f32 value)
{
    value *= SoundConfig_getNumber(D_006981A8, D_00714DE8);
    value *= lookup_factor(D_00714E00);
    return value;
}

/* Returns the volume for streams of kind D and for those of boss fights, which follow the option for sound effects. */
f32 SoundConfig_scaleDemoStreamD(f32 value)
{
    value *= SoundConfig_getNumber(D_006981A8, D_00714E10);
    value *= lookup_factor(D_00714E00);
    return value;
}

/* Returns the volume for the voices of phone calls. */
f32 SoundConfig_scalePhoneStream(f32 value)
{
    value *= lookup_factor(D_00714E00);
    value *= SoundConfig_getNumber(D_006981A8, D_00714E28);
    return value;
}

/* Returns the volume for the streams that explain something new. */
f32 SoundConfig_scaleNewFeatureStream(f32 value)
{
    value *= SoundConfig_getNumber(D_006981A8, D_00714E40);
    value *= lookup_factor(D_00714E00);
    return value;
}

/* Returns the volume for the voices of the minigame Mesal Gear Solid. */
f32 SoundConfig_scaleMgsVoiceStream(f32 value)
{
    value *= SoundConfig_getNumber(D_006981A8, D_00714E58);
    value *= lookup_factor(D_00714E00);
    return value;
}

/* Returns the volume for the streamed music of the minigame Mesal Gear Solid. */
f32 SoundConfig_scaleMgsMusicStream(s32 context, f32 value)
{
    value *= SoundConfig_getNumber(D_006981A8, D_00714E70);
    value *= lookup_factor(D_00714DA0);
    return value;
}

/* Returns the volume for other streamed music; not used. */
f32 SoundConfig_scaleCommonMusicStream(f32 value)
{
    value *= SoundConfig_getNumber(D_006981A8, D_00714E88);
    value *= lookup_factor(D_00714DA0);
    return value;
}
