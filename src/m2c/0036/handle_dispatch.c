#include "common.h"

void SoundEffect_setPitch(s32, s32);
void BgmTask_start(s32);
void BgmTask_resume(s32);
void BgmTask_pause(s32);
void BgmTask_setPan(s32, s32);
void BgmTask_setNoteShift(s32, s32);
void BgmTask_setPitch(s32, s32);
void BgmTask_setTempo(s32, s32);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);

/* Changes the pitch of a running sound effect; 4096 is the normal pitch. */
void sound_setPitch(s32 handle, s32 argument)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        SoundEffect_setPitch(SHandle_h2p(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

/* Starts a loaded piece of background music; it begins with the next update of its task. */
void bgm_play(s32 handle)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        BgmTask_start(SHandle_h2p(handle));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

/* Holds a playing piece of background music so that it can go on from the same place later. */
void bgm_pause(s32 handle)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        BgmTask_pause(SHandle_h2p(handle));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

/* Lets a paused piece of background music go on. */
void bgm_resume(s32 handle)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        BgmTask_resume(SHandle_h2p(handle));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

/* Moves a piece of background music to the left or right, 64 is the middle; nothing in the game uses it. */
void bgm_setPan(s32 handle, s32 argument)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        BgmTask_setPan(SHandle_h2p(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

/* Shifts all notes of a piece of background music up or down by semitones, 0 is normal; nothing in the game uses it. */
void bgm_setNoteShift(s32 handle, s32 argument)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        BgmTask_setNoteShift(SHandle_h2p(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

/* Changes the pitch of a whole piece of background music, probably 4096 for normal; nothing in the game uses it. */
void bgm_setPitch(s32 handle, s32 argument)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        BgmTask_setPitch(SHandle_h2p(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

/* Sets the speed of a piece of background music in beats per minute; nothing in the game uses it. */
void bgm_setTempo(s32 handle, s32 argument)
{
    if ((SHandle_isAlive(handle) & 0xFF) != 0) {
        BgmTask_setTempo(SHandle_h2p(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
