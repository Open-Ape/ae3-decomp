#include "common.h"

s32 D_0072C61C, D_0072C614;
u8 *D_0072C618;

void sh_assertValid(s32);
u8 *sh_getPointer(s32);
s32 vab_getSeProgram(s32, s32);
s32 vab_getTones(s32);
void slot_on_se(s32);
void Sg2Slot_releaseEffectNote(s32, s32, s32);

void Sg2Midi_effectNote(void)
{
    u8 *player;
    s32 *channel;
    u8 *base;

    sh_assertValid(D_0072C61C);
    player = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    if (D_0072C618[2]) {
        base = player + (ch & 15) * 0x70;
        channel = (s32 *)(base + 0x2B4);
        channel[0] = D_0072C614;
        channel[7] = D_0072C618[1];
        channel[6] = D_0072C618[2];
        channel[16] = D_0072C618[3];
        channel[26] = vab_getSeProgram(*(s32 *)player, D_0072C618[3]);
        channel[27] = vab_getTones(*(volatile s32 *)(base + 0x31C));
        slot_on_se(0);
    } else {
        Sg2Slot_releaseEffectNote(*(s32 *)player, D_0072C618[3], D_0072C618[1]);
    }
}

void Sg2Midi_startNote(int);
void Sg2Midi_startPortamentoNote(int);
void Sg2Slot_releaseNote(int, int, int);

void Sg2Midi_noteOn(void)
{
    sh_assertValid(D_0072C61C);
    u8 *player = sh_getPointer(D_0072C61C);
    int status = D_0072C618[0];
    int ch = status & 15;
    u8 *base = player + ch * 0x70;
    s32 *channel = (s32 *)(base + 0x2B4);
    if (D_0072C618[2]) {
        int active = *(s32 *)(base + 0x2EC);
        channel[0] = D_0072C614;
        channel[7] = D_0072C618[1];
        channel[6] = D_0072C618[2];
        channel[16] = -1;
        if (!active)
            Sg2Midi_startNote(ch);
        else
            Sg2Midi_startPortamentoNote(ch);
    } else {
        sh_assertValid(D_0072C61C);
        player = sh_getPointer(D_0072C61C);
        int byte = D_0072C618[0];
        Sg2Slot_releaseNote(((s32 *)player)[1], byte & 15, D_0072C618[1]);
    }
}
