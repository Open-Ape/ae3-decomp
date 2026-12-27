#include "common.h"

extern s32 currentPlayer;
extern "C" s32 Player_construct(s32, s32, s128, s128);
extern "C" s32 playerDebug_setPlayer(s32);
extern "C" s32 player_setCharacter__003508DC(s32) __asm__("player_setCharacter");
extern "C" s32 player_setCostume__003508DC(s32) __asm__("player_setCostume");
extern "C" s32 _Znwj(s32);

extern "C" s32 Player_create(s32 arg0, s32 arg1, s32 arg2, s128 arg3, s128 arg4) {
    s32 temp_2;

    currentPlayer = arg0;
    player_setCharacter__003508DC(arg1);
    player_setCostume__003508DC(arg2);
    temp_2 = _Znwj(0x50);
    Player_construct(temp_2, arg0 + 0x10, arg3, arg4);
    playerDebug_setPlayer(temp_2);
    return temp_2;
}
