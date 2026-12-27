#include "common.h"

extern s32 D_007131B0;
extern "C" s32 player_getCharacter__00350D00(...) __asm__("player_getCharacter");
extern "C" void playerFile_make(s32, void *, s32, s32, s32);

extern "C" s32 playerFile_makePlayer(s32 arg0, s32 arg1, s32 arg2) {
  s32 new_var;
  arg1 = arg1;
 do { } while (0);
  new_var = player_getCharacter__00350D00();
  playerFile_make(arg0, &D_007131B0, new_var, arg1, arg2);
  return arg0;
}
