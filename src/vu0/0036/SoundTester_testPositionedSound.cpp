// SoundTester_testPositionedSound: sound test, positional playback. Pressing the button plays the selected effect at the target (or at
// the player), then a debug box at that point grows to size 20 with the effect's name and distance next to it.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

struct Name { s128 a, b; };
struct Sound { Name name; s32 kind; };
struct Actor { u8 pad00[0x30]; s128 pos; };
struct Range;

extern "C" {
Actor *getPlayer(void) throw();
Actor *rcCar_getCar(void) throw();
s32 sound_playAt(const Name *, s128, s32, s32, s32, Range *, s32, f32) throw();
u8 *soundTest_getPlayAtFlag(void) throw();
Range *sound_getDefaultRange(void) throw();
f32 sound_getListenerDistance(Range *, s128) throw();
s32 sound_getVolumeAt(Range *, s128) throw();
s32 sound_playUnfilteredAt(Name, s128, Range *, f32) throw();
void debugDisplay_beginForced(void) throw();
void debugDisplay_endForced(void) throw();
void drawDebugSphere(s128, s128, f32) throw();
void drawDebugTextAt(s128, const char *, ...) throw();
}

extern u32 D_006496FC;            // buttons pressed this frame
extern Sound D_00697FA0;          // the selected effect
extern u8 D_006981EC;             // a point is being shown
extern f32 D_006981F0;            // box size
extern f32 D_006981F4;            // distance to the listener
extern const char D_00715350[];   // "[%s]:dis[%f]"
// Function-local static: guard and value.
extern s8 D_00744D90;
extern s128 D_00744DA0;

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: the two half packs are asm ppacw so they keep the retail order. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" void SoundTester_testPositionedSound(void)
{
    if (!D_00744D90) {
        D_00744DA0 = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
        *(volatile s8 *)&D_00744D90 = 1;
    }
    if (!getPlayer()) {
        D_006981EC = 0;
        /* matching device: empty barrier that keeps this store before the load of 1.0f. */
        __asm__ volatile("");
        D_006981F4 = 1.0f;
        *(v4sf *)&D_00744DA0 = vz;
        D_006981F0 = 0.0f;
    }
    if (*soundTest_getPlayAtFlag()) {
        Actor *actor = getPlayer();
        if (actor && (D_006496FC & 0x400)) {
            s128 pos = actor->pos;
            Actor *target = rcCar_getCar();
            if (target) pos = target->pos;
            f32 volume = sound_getVolumeAt(sound_getDefaultRange(), pos);
            volume *= 1.0f / 128.0f;
            if (D_00697FA0.kind == 0) {
                sound_playAt(&D_00697FA0.name, pos, 0x40, 0x40, 0, sound_getDefaultRange(), 0, volume);
            } else if (D_00697FA0.kind == 1) {
                sound_playUnfilteredAt(D_00697FA0.name, pos, sound_getDefaultRange(), volume);
            }
            D_006981F4 = sound_getListenerDistance(sound_getDefaultRange(), pos);
            D_00744DA0 = pos;
            D_006981EC = 1;
            D_006981F0 = 0.0f;
        }
    }
    if (*soundTest_getPlayAtFlag() && D_006981EC) {
        D_006981F0 += (20.0f - D_006981F0) * 0.3333333f;
        debugDisplay_beginForced();
        drawDebugSphere(D_00744DA0, Vec4(0.0f, 1.0f, 0.0f, 1.0f), D_006981F0);
        drawDebugTextAt(D_00744DA0, D_00715350, &D_00697FA0.name, D_006981F4);
        debugDisplay_endForced();
    }
}
